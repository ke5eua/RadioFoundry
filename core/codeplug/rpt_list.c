// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// The repeater list (see rpt_list.h, docs/spec/repeater-list.md): read in place, a few octets a step. Nothing of the
// list is kept in RAM but its header.
#include <string.h>
#include "codeplug/rpt_list.h"
#include "storage/storage.h"
#include "aprs/aprs_fmt.h"	// aprs_distance_m, aprs_bearing_deg
#include "board.h"

#if CONFIG_REPEATER_LIST

#define HEAD		64u
#define REC		24u
#define BANDS		180u
#define SPLIT_NONE	(-0x8000)
#define FREQ_UNIT	125u
#define SPLIT_UNIT	1250
#define F_EXACT		0x01u
#define F_OFF_AIR	0x02u
#define TONE_SHIFT	2u
#define F_DCS_INV	0x10u
#define F_CC		0x20u
#define F_EXT		0x40u	// single-mode access parameters
#define CHUNK		4u	// records read at once by a pass over the whole list (on the caller's stack)

// The file's tone tables (docs/spec/repeater-list.md 2): CTCSS in Hz x 10, DCS codes as written (octal digits)
static const uint16_t ctcss[51] = {
	670, 693, 719, 744, 770, 797, 825, 854, 885, 915, 948, 974, 1000, 1035, 1072, 1109, 1148, 1188, 1230, 1273,
	1318, 1365, 1413, 1462, 1500, 1514, 1567, 1598, 1622, 1655, 1679, 1713, 1738, 1773, 1799, 1835, 1862, 1899,
	1928, 1966, 1995, 2035, 2065, 2107, 2181, 2257, 2291, 2336, 2418, 2503, 2541,
};
static const uint16_t dcs[104] = {
	023, 025, 026, 031, 032, 036, 043, 047, 051, 053, 054, 065, 071, 072, 073, 074, 0114, 0115, 0116, 0122, 0125,
	0131, 0132, 0134, 0143, 0145, 0152, 0155, 0156, 0162, 0165, 0172, 0174, 0205, 0212, 0223, 0225, 0226, 0243,
	0244, 0245, 0246, 0251, 0252, 0255, 0261, 0263, 0265, 0266, 0271, 0274, 0306, 0311, 0315, 0325, 0331, 0332,
	0343, 0346, 0351, 0356, 0364, 0365, 0371, 0411, 0412, 0413, 0423, 0431, 0432, 0445, 0446, 0452, 0454, 0455,
	0462, 0464, 0465, 0466, 0503, 0506, 0516, 0523, 0526, 0532, 0546, 0565, 0606, 0612, 0624, 0627, 0631, 0632,
	0654, 0662, 0664, 0703, 0712, 0723, 0731, 0732, 0734, 0743, 0754,
};
static const char alphabet[41] = " -./0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";

static struct {
	bool checked, valid;
	const uint8_t *mem;	// rpt_list_use_mem
	uint32_t mem_len;
	uint16_t count, names;
	uint32_t built, off_band, off_recs, off_calls, off_names, off_pool, size;
	char source[17];
} ls;

static uint32_t le(const uint8_t *b, unsigned n)
{
	uint32_t v = 0;
	while (n-- > 0u)
		v = (v << 8) | b[n];
	return v;
}

static int32_t s24(const uint8_t *b)
{
	uint32_t v = le(b, 3);
	return (v & 0x800000u) ? (int32_t)(v | 0xFF000000u) : (int32_t)v;
}

// A board reserves the directory explicitly; a shortened flash map cannot expose it.
uint32_t rpt_list_base(void)
{
	if (board.flash == NULL || board.flash->size == 0 || board.flash->map == NULL)
		return 0;
	const hal_flash_map_t *m = board.flash->map;
	uint32_t end = m->openfw_end < board.flash->size ? m->openfw_end : board.flash->size;
	uint32_t addr = m->repeater_addr;
	if (!addr || addr < m->openfw_flash || addr > end || end - addr != RPT_LIST_SIZE)
		return 0;
	return addr;
}

static bool rd(uint32_t off, void *buf, uint32_t len)
{
	if (ls.mem != NULL) {
		if (off > ls.mem_len || len > ls.mem_len - off)
			return false;
		memcpy(buf, ls.mem + off, len);
		return true;
	}
	uint32_t b = rpt_list_base();
	if (!b || off > RPT_LIST_SIZE || len > RPT_LIST_SIZE - off) return false;
	storage_lock();
	bool ok = board.flash->read(b + off, buf, len);
	storage_unlock();
	return ok;
}

static uint32_t crc32(uint32_t crc, const uint8_t *p, uint32_t n)
{
	crc = ~crc;
	while (n-- > 0u) {
		crc ^= *p++;
		for (int k = 0; k < 8; k++)
			crc = (crc >> 1) ^ (0xEDB88320u & (0u - (crc & 1u)));
	}
	return ~crc;
}

bool rpt_list_init(void)
{
	uint8_t h[HEAD];
	const uint8_t *mem = ls.mem;
	uint32_t mem_len = ls.mem_len;
	memset(&ls, 0, sizeof ls);
	ls.mem = mem;
	ls.mem_len = mem_len;
	ls.checked = true;
	uint32_t room = ls.mem != NULL ? ls.mem_len : RPT_LIST_SIZE;
	if (!rd(0, h, HEAD) || memcmp(h, "RLst", 4) != 0 || h[4] != 1u || h[5] != HEAD)
		return false;
	uint32_t count = le(&h[8], 4), size = le(&h[40], 4), crc = le(&h[44], 4);
	ls.off_band = le(&h[16], 4);
	ls.off_recs = le(&h[20], 4);
	ls.off_calls = le(&h[24], 4);
	ls.off_names = le(&h[28], 4);
	ls.off_pool = le(&h[32], 4);
	ls.names = (uint16_t)le(&h[36], 2);
	if (count > 0xFFFFu || size > room || size < HEAD ||
	    ls.off_band < HEAD || ls.off_band > ls.off_recs || ls.off_recs > ls.off_calls ||
	    ls.off_calls > ls.off_names || ls.off_names > ls.off_pool || ls.off_pool > size ||
	    ((ls.off_band | ls.off_recs | ls.off_calls | ls.off_names | ls.off_pool) & 3u) ||
	    2u * (BANDS + 1u) > ls.off_recs - ls.off_band || REC * count > ls.off_calls - ls.off_recs ||
	    2u * count > ls.off_names - ls.off_calls || 3u * ls.names > ls.off_pool - ls.off_names)
		return false;
	uint32_t c = 0;
	uint8_t buf[64];
	for (uint32_t at = HEAD; at < size; at += sizeof buf) {
		uint32_t n = size - at < sizeof buf ? size - at : (uint32_t)sizeof buf;
		if (!rd(at, buf, n))
			return false;
		c = crc32(c, buf, n);
	}
	if (c != crc)
		return false;
	ls.count = (uint16_t)count;
	ls.size = size;
	ls.built = le(&h[12], 4);
	for (unsigned i = 0; i < 16u; i++)
		ls.source[i] = (h[48 + i] >= 0x20u && h[48 + i] < 0x7Fu) ? (char)h[48 + i] : '\0';
	ls.source[16] = '\0';
	ls.valid = true;
	return true;
}

void rpt_list_use_mem(const uint8_t *data, uint32_t len)
{
	ls.mem = data;
	ls.mem_len = data != NULL ? len : 0;
	(void)rpt_list_init();
}

static bool ready(void)
{
	if (!ls.checked)
		(void)rpt_list_init();
	return ls.valid;
}

uint16_t rpt_list_count(void)
{
	return ready() ? ls.count : 0;
}

uint32_t rpt_list_built(void)
{
	return ready() ? ls.built : 0;
}

const char *rpt_list_source(void)
{
	return ready() ? ls.source : "";
}

// Degrees x 10^7 of the file's 24-bit units: latitude 90 / 2^23, longitude 180 / 2^23
static int32_t lat_e7_of(int32_t raw)
{
	return (int32_t)(((int64_t)raw * 900000000) / 8388608);
}

static int32_t lon_e7_of(int32_t raw)
{
	return (int32_t)(((int64_t)raw * 1800000000) / 8388608);
}

static int32_t lon_raw_of(int64_t e7)
{
	int64_t r = e7 * 8388608 / 1800000000;
	return r > 0x7FFFFF ? 0x7FFFFF : r < -0x7FFFFF ? -0x7FFFFF : (int32_t)r;
}

static void call_text(const uint8_t *b, char out[RPT_LIST_CALL + 1])
{
	uint64_t v = 0;
	for (unsigned i = 0; i < 6u; i++)
		v = (v << 8) | b[i];
	for (int i = RPT_LIST_CALL - 1; i >= 0; i--) {
		out[i] = alphabet[v % 40u];
		v /= 40u;
	}
	out[RPT_LIST_CALL] = '\0';
	for (int i = RPT_LIST_CALL - 1; i >= 0 && out[i] == ' '; i--)
		out[i] = '\0';
}

static bool name_of(uint16_t n, char *out, size_t len)
{
	uint8_t o[3], l;
	out[0] = '\0';
	if (n >= ls.names || !rd(ls.off_names + 3u * n, o, 3) || !rd(ls.off_pool + le(o, 3), &l, 1))
		return false;
	if (l > RPT_LIST_NAME_MAX)
		l = RPT_LIST_NAME_MAX;
	if ((size_t)l >= len)
		l = (uint8_t)(len - 1u);
	if (!rd(ls.off_pool + le(o, 3) + 1u, out, l))
		return false;
	out[l] = '\0';
	return true;
}

// Use exact integer frequencies; an unlisted input remains a receive-only GMRS entry.
bool rpt_list_is_gmrs(uint32_t rx_hz, uint32_t tx_hz, uint8_t modes)
{
	return modes == RPT_FM && rx_hz >= 462550000u && rx_hz <= 462725000u &&
	       (rx_hz - 462550000u) % 25000u == 0 && (tx_hz == 0 || tx_hz == rx_hz + 5000000u);
}

static bool service_matches(const uint8_t *r, rpt_service_t service)
{
	if (service == RPT_SERVICE_ALL)
		return true;
	uint32_t rx = le(r + 6, 3) * FREQ_UNIT;
	int16_t split = (int16_t)le(r + 9, 2);
	uint32_t tx = split == SPLIT_NONE ? 0 : (uint32_t)((int32_t)rx + split * SPLIT_UNIT);
	bool gmrs = rpt_list_is_gmrs(rx, tx, r[17]);
	return service == RPT_SERVICE_GMRS ? gmrs : !gmrs;
}

static void decode(uint16_t i, const uint8_t *r, rpt_t *out)
{
	memset(out, 0, sizeof *out);
	out->index = i;
	out->lat_e7 = lat_e7_of(s24(r));
	out->lon_e7 = lon_e7_of(s24(r + 3));
	out->rx_hz = le(r + 6, 3) * FREQ_UNIT;
	int16_t split = (int16_t)le(r + 9, 2);
	out->tx_hz = split == SPLIT_NONE ? 0 : (uint32_t)((int32_t)out->rx_hz + split * SPLIT_UNIT);
	call_text(r + 11, out->call);
	out->modes = r[17];
	uint8_t flags = r[21], tone = r[18], kind = (uint8_t)((flags >> TONE_SHIFT) & 3u);
	out->tone.type = TONE_NONE;
	if (tone != 0 && kind == 3u && tone <= 104u) {
		out->tone.type = (flags & F_DCS_INV) ? TONE_DCS_INV : TONE_DCS;
		out->tone.value = dcs[tone - 1u];
	} else if (tone != 0 && (kind == 1u || kind == 2u) && tone <= 51u) {
		out->tone.type = TONE_CTCSS;
		out->tone.value = ctcss[tone - 1u];
		out->tsql = kind == 2u;
	}
	uint16_t code = (uint16_t)le(r + 19, 2);
	out->cc = (flags & F_CC) ? (int8_t)(code & 0x0Fu) : -1;
	out->nac = (uint16_t)(code >> 4);
	out->timeslot = 2;
	out->tx_code = 1;
	out->rate9600 = true;
	if ((flags & F_EXT) != 0u) {
		if (out->modes == RPT_DMR)
			out->timeslot = (code & 0x10u) ? 2 : 1;
		else if (out->modes == RPT_NXDN) {
			out->rx_code = code & 63u;
			out->tx_code = (code >> 6) & 63u;
			out->rate9600 = (code & 0x1000u) != 0u;
		} else if (out->modes == RPT_YSF) {
			out->rx_code = code & 127u;
			out->tx_code = (code >> 7) & 127u;
			out->ysf_vw = (code & 0x4000u) != 0u;
		}
	} else if (out->modes == RPT_YSF) {
		out->tx_code = 0;
	}
	out->exact = (flags & F_EXACT) != 0;
	out->off_air = (flags & F_OFF_AIR) != 0;
	(void)name_of((uint16_t)le(r + 22, 2), out->name, sizeof out->name);
}

bool rpt_list_get(uint16_t i, rpt_t *out)
{
	uint8_t r[REC];
	if (!ready() || i >= ls.count || !rd(ls.off_recs + REC * i, r, REC))
		return false;
	decode(i, r, out);
	return true;
}

static bool lon_raw_at(uint16_t i, int32_t *raw)
{
	uint8_t b[3];
	if (!rd(ls.off_recs + REC * i + 3u, b, 3))
		return false;
	*raw = s24(b);
	return true;
}

static uint16_t band_start(unsigned b)
{
	uint8_t v[2];
	return rd(ls.off_band + 2u * b, v, 2) ? (uint16_t)le(v, 2) : ls.count;
}

// Insert h into hits (n of max, nearest first)
static uint16_t keep_nearest(rpt_hit_t *hits, uint16_t n, uint16_t max, const rpt_hit_t *h)
{
	uint16_t at = n;
	while (at > 0 && hits[at - 1u].m > h->m)
		at--;
	if (at >= max)
		return n;
	if (n < max)
		n++;
	for (uint16_t j = (uint16_t)(n - 1u); j > at; j--)
		hits[j] = hits[j - 1u];
	hits[at] = *h;
	return n;
}

// The band of a latitude (degrees x 10^7): floor(degrees) + 90, held to 0..179
static int band_of(int64_t e7)
{
	int64_t d = e7 >= 0 ? e7 / 10000000 : -((-e7 + 9999999) / 10000000);
	d += 90;
	return d < 0 ? 0 : d > (int64_t)BANDS - 1 ? (int)BANDS - 1 : (int)d;
}

// cos(x) for |x| <= pi/2, good to 1e-3: enough to size a search window that is checked exactly afterwards
static float cos_small(float x)
{
	float x2 = x * x;
	return 1.0f - x2 / 2.0f + x2 * x2 / 24.0f - x2 * x2 * x2 / 720.0f;
}

uint16_t rpt_list_near(int32_t lat_e7, int32_t lon_e7, uint16_t km, uint8_t mask, rpt_service_t service, rpt_hit_t *hits, uint16_t max)
{
	if (!ready() || max == 0 || ls.count == 0)
		return 0;
	// The window, a little wider than km: 1 degree of latitude is 111.2 km
	int64_t dlat = (int64_t)km * 10000000 * 102 / (1112 * 10);
	int64_t lo_lat = lat_e7 - dlat, hi_lat = lat_e7 + dlat;
	int64_t far = (lat_e7 < 0 ? -lat_e7 : lat_e7) + dlat;
	float c = far >= 900000000 ? 0.0f : cos_small((float)far * (3.14159265f / 1800000000.0f));
	int64_t dlon = c < 0.01f ? 1800000000 : (int64_t)((float)dlat / c);
	int lo_b = band_of(lo_lat), hi_b = band_of(hi_lat);
	// One or two longitude windows (across 180 degrees), in the file's units
	int32_t wa[2], wb[2];
	unsigned windows = 1;
	if (dlon >= 1800000000) {
		wa[0] = -0x7FFFFF;
		wb[0] = 0x7FFFFF;
	} else {
		int64_t a = lon_e7 - dlon, b = lon_e7 + dlon;
		if (a < -1800000000) {
			wa[0] = lon_raw_of(a + 3600000000LL); wb[0] = 0x7FFFFF;
			wa[1] = -0x7FFFFF; wb[1] = lon_raw_of(b);
			windows = 2;
		} else if (b > 1800000000) {
			wa[0] = lon_raw_of(a); wb[0] = 0x7FFFFF;
			wa[1] = -0x7FFFFF; wb[1] = lon_raw_of(b - 3600000000LL);
			windows = 2;
		} else {
			wa[0] = lon_raw_of(a);
			wb[0] = lon_raw_of(b);
		}
	}
	uint32_t limit = (uint32_t)km * 1000u;
	uint16_t n = 0;
	for (int band = lo_b; band <= hi_b; band++) {
		uint16_t first = band_start((unsigned)band), last = band_start((unsigned)band + 1u);
		if (last > ls.count)
			last = ls.count;
		for (unsigned w = 0; w < windows; w++) {
			// The first record of the band at or east of the window's west edge
			uint16_t lo = first, hi = last;
			while (lo < hi) {
				uint16_t mid = (uint16_t)(lo + (hi - lo) / 2u);
				int32_t v;
				if (!lon_raw_at(mid, &v))
					return n;
				if (v < wa[w])
					lo = (uint16_t)(mid + 1u);
				else
					hi = mid;
			}
			for (uint16_t i = lo; i < last; i++) {
				uint8_t r[REC];
				if (!rd(ls.off_recs + REC * i, r, REC) || s24(r + 3) > wb[w])
					break;
				if ((mask != 0 && (r[17] & mask) == 0) || !service_matches(r, service))
					continue;
				int32_t la = lat_e7_of(s24(r)), lo2 = lon_e7_of(s24(r + 3));
				rpt_hit_t h = { i, aprs_distance_m(lat_e7, lon_e7, la, lo2), 0 };
				if (h.m > limit)
					continue;
				h.bearing = aprs_bearing_deg(lat_e7, lon_e7, la, lo2);
				n = keep_nearest(hits, n, max, &h);
			}
		}
	}
	return n;
}

static char up(char c)
{
	return (c >= 'a' && c <= 'z') ? (char)(c - 'a' + 'A') : c;
}

// Whether name holds text (upper case already), case ignored
static bool holds(const char *name, const char *text, size_t tl)
{
	for (size_t i = 0; name[i] != '\0'; i++) {
		size_t k = 0;
		while (k < tl && name[i + k] != '\0' && up(name[i + k]) == text[k])
			k++;
		if (k == tl)
			return true;
	}
	return false;
}

static bool listed(const rpt_hit_t *hits, uint16_t n, uint16_t index)
{
	for (uint16_t k = 0; k < n; k++) {
		if (hits[k].index == index)
			return true;
	}
	return false;
}

// The 6-octet call sign of record i
static bool call_at(uint16_t i, uint8_t out[6])
{
	return rd(ls.off_recs + REC * i + 11u, out, 6);
}

static bool index_at(uint16_t k, uint16_t *i)
{
	uint8_t b[2];
	if (!rd(ls.off_calls + 2u * k, b, 2))
		return false;
	*i = (uint16_t)le(b, 2);
	return *i < ls.count;
}

// A call sign text packed as the file packs it, padded with pad (space: the lowest, 'Z': the highest)
static void call_pack(const char *text, size_t tl, char pad, uint8_t out[6])
{
	uint64_t v = 0;
	for (unsigned i = 0; i < RPT_LIST_CALL; i++) {
		char ch = i < tl ? text[i] : pad;
		const char *p = memchr(alphabet, ch, 40);
		v = v * 40u + (p != NULL ? (uint64_t)(p - alphabet) : 0u);
	}
	for (int i = 5; i >= 0; i--) {
		out[i] = (uint8_t)v;
		v >>= 8;
	}
}

uint16_t rpt_list_find(const char *text, uint8_t mask, rpt_service_t service, bool have_pos, int32_t lat_e7, int32_t lon_e7, rpt_hit_t *hits,
		       uint16_t max)
{
	char t[RPT_LIST_NAME_MAX + 1];
	size_t tl = 0;
	for (; text[tl] != '\0' && tl < RPT_LIST_NAME_MAX; tl++)
		t[tl] = up(text[tl]);
	t[tl] = '\0';
	while (tl > 0 && t[tl - 1u] == ' ')
		t[--tl] = '\0';
	if (!ready() || max == 0 || tl == 0)
		return 0;
	uint16_t n = 0;
	// Call signs that start with it: the index's range from the text padded low to the text padded high
	if (tl <= RPT_LIST_CALL) {
		uint8_t lo_key[6], hi_key[6], c[6];
		call_pack(t, tl, ' ', lo_key);
		call_pack(t, tl, 'Z', hi_key);
		uint16_t lo = 0, hi = ls.count, i;
		while (lo < hi) {
			uint16_t mid = (uint16_t)(lo + (hi - lo) / 2u);
			if (!index_at(mid, &i) || !call_at(i, c))
				return 0;
			if (memcmp(c, lo_key, 6) < 0)
				lo = (uint16_t)(mid + 1u);
			else
				hi = mid;
		}
		for (uint16_t k = lo; k < ls.count && n < max; k++) {
			if (!index_at(k, &i) || !call_at(i, c) || memcmp(c, hi_key, 6) > 0)
				break;
			uint8_t rec[REC];
			if (!rd(ls.off_recs + REC * i, rec, REC) || (mask != 0 && (rec[17] & mask) == 0) ||
			    !service_matches(rec, service))
				continue;
			hits[n++] = (rpt_hit_t){ i, UINT32_MAX, 0 };
		}
	}
	// Names that hold it: a pass over the records, a name read once for a run of records that share it
	uint16_t last_name = 0xFFFFu;
	bool last_match = false;
	for (uint16_t at = 0; at < ls.count && n < max; at = (uint16_t)(at + CHUNK)) {
		uint8_t r[REC * CHUNK];
		uint16_t left = (uint16_t)(ls.count - at), k = left < CHUNK ? left : (uint16_t)CHUNK;
		if (!rd(ls.off_recs + REC * at, r, REC * k))
			break;
		for (uint16_t j = 0; j < k && n < max; j++) {
			const uint8_t *p = r + REC * j;
			uint16_t nm = (uint16_t)le(p + 22, 2);
			if (nm != last_name) {
				char name[RPT_LIST_NAME_MAX + 1];
				last_name = nm;
				last_match = name_of(nm, name, sizeof name) && holds(name, t, tl);
			}
			if (last_match && (mask == 0 || (p[17] & mask) != 0) && service_matches(p, service) && !listed(hits, n, (uint16_t)(at + j)))
				hits[n++] = (rpt_hit_t){ (uint16_t)(at + j), UINT32_MAX, 0 };
		}
	}
	if (have_pos) {
		for (uint16_t k = 0; k < n; k++) {
			uint8_t r[6];
			if (rd(ls.off_recs + REC * hits[k].index, r, 6)) {
				int32_t la = lat_e7_of(s24(r)), lo2 = lon_e7_of(s24(r + 3));
				hits[k].m = aprs_distance_m(lat_e7, lon_e7, la, lo2);
				hits[k].bearing = aprs_bearing_deg(lat_e7, lon_e7, la, lo2);
			}
		}
	}
	return n;
}

#endif
