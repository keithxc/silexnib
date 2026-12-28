/*
 * ilp1.h — Single-header pure C99 codec & CRDT merger for the open Silex ILP1 (*.ilp)
 *          and optional trailing LAYR vector layer chunk format.
 *
 * License: CC0 1.0 Universal (Public Domain) — free to copy, embed, modify, and use
 *          in any open-source or commercial application with zero restrictions.
 * Format:  https://github.com/keithxc/silexnib/blob/main/spec/FORMAT.md
 *
 * Usage (stb single-header style):
 *   In ONE .c/.cpp file:      #define ILP1_IMPLEMENTATION
 *                             #include "ilp1.h"
 *   In all other files:       #include "ilp1.h"
 *
 * Optional macros before #include:
 *   ILP1_STATIC | ILP1_MALLOC(sz) | ILP1_CALLOC(n,sz) | ILP1_FREE(ptr)
 */

#ifndef ILP1_H
#define ILP1_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifdef ILP1_STATIC
#define ILP1_API static
#else
#define ILP1_API extern
#endif

#define ILP1_VERSION                   1u
#define ILP1_HEADER_SIZE               40u
#define ILP1_STROKE_HEADER_SIZE        56u
#define ILP1_POINT_SIZE                12u
#define ILP1_TEXT_BLOCK_HEADER_SIZE    48u
#define ILP1_TOMBSTONE_SIZE            24u

#define ILP1_LAYR_VERSION              1u
#define ILP1_LAYR_HEADER_SIZE          20u
#define ILP1_LAYR_RECORD_FIXED_SIZE    56u
#define ILP1_LAYR_BINDING_SIZE         20u

#define ILP1_MAX_STROKES               500000u
#define ILP1_MAX_POINTS                500000u
#define ILP1_MAX_TOTAL_POINTS          2000000u
#define ILP1_MAX_TEXT_BLOCKS           100000u
#define ILP1_MAX_TEXT_BYTES            (4u * 1024u * 1024u)
#define ILP1_MAX_TOTAL_TEXT_BYTES      (16u * 1024u * 1024u)
#define ILP1_MAX_TOMBSTONES            500000u
#define ILP1_MAX_LAYERS                512u
#define ILP1_MAX_LAYER_TOMBSTONES      4096u
#define ILP1_MAX_LAYER_NAME_BYTES      256u
#define ILP1_MAX_LAYER_ORDER_KEY_BYTES 256u
#define ILP1_MIN_PAGE_PT               32.0f
#define ILP1_MAX_PAGE_PT               8192.0f
#define ILP1_MAX_COORD_ABS             100000.0f

#define ILP1_STROKE_FLAG_HIGHLIGHTER   1u
#define ILP1_STROKE_BRUSH_SHIFT        1u
#define ILP1_STROKE_BRUSH_MASK         0x0Eu

#define ILP1_LAYER_FLAG_VISIBLE        1u
#define ILP1_LAYER_FLAG_LOCKED         2u
#define ILP1_LAYER_BLEND_SHIFT         4u
#define ILP1_LAYER_BLEND_MASK          0xF0u

typedef enum ilp1_paper_style {
    ILP1_PAPER_GRID = 0, ILP1_PAPER_RULED = 1, ILP1_PAPER_DOTTED = 2, ILP1_PAPER_BLANK = 3
} ilp1_paper_style;

typedef enum ilp1_brush_kind {
    ILP1_BRUSH_FOUNTAIN  = 0,
    ILP1_BRUSH_BALLPOINT = 1,
    ILP1_BRUSH_BRUSH     = 2,
    ILP1_BRUSH_PENCIL    = 3
} ilp1_brush_kind;

typedef enum ilp1_blend_mode {
    ILP1_BLEND_NORMAL   = 0,
    ILP1_BLEND_MULTIPLY = 1
} ilp1_blend_mode;

typedef enum ilp1_status {
    ILP1_OK = 0,
    ILP1_ERR_INVALID_ARG = -1,
    ILP1_ERR_TRUNCATED = -2,
    ILP1_ERR_BAD_MAGIC = -3,
    ILP1_ERR_UNSUPPORTED_VERSION = -4,
    ILP1_ERR_LIMIT_EXCEEDED = -5,
    ILP1_ERR_NOMEM = -6,
    ILP1_ERR_OVERFLOW = -7,
    ILP1_ERR_BUFFER_TOO_SMALL = -8,
    ILP1_ERR_INVALID_DATA = -9
} ilp1_status;

typedef struct ilp1_point { float x, y, pressure; } ilp1_point;

typedef struct ilp1_stroke {
    uint64_t    id_high, id_low, created_hlc_ms;
    uint32_t    argb_color;
    float       base_width_pt;
    uint32_t    flags;                 /* bit 0: highlighter; bits 1..3: ilp1_brush_kind */
    float       offset_x, offset_y;
    uint64_t    offset_updated_hlc_ms;
    ilp1_point *points;
    uint32_t    point_count;
    uint64_t    layer_id_high;         /* (0, 0) = implicit default bottom layer */
    uint64_t    layer_id_low;
} ilp1_stroke;

typedef struct ilp1_text_block {
    uint64_t id_high, id_low, updated_hlc_ms;
    float    x, y, width, font_size_pt;
    uint32_t argb_color;
    char    *text;                     /* UTF-8 bytes (NUL-terminated when decoded/merged) */
    uint32_t text_len;                 /* exact UTF-8 byte length excluding trailing NUL */
} ilp1_text_block;

typedef struct ilp1_tombstone {
    uint64_t target_id_high, target_id_low, deleted_hlc_ms;
} ilp1_tombstone;

typedef struct ilp1_layer {
    uint64_t id_high, id_low;          /* (0, 0) = implicit default bottom layer */
    float    opacity;                  /* 0.0 .. 1.0 */
    bool     visible;
    bool     locked;
    uint32_t blend_mode;               /* ilp1_blend_mode: 0 = Normal, 1 = Multiply */
    uint64_t created_hlc_ms;
    uint64_t props_updated_hlc_ms;     /* LWW timestamp for name/opacity/visible/locked/blend */
    uint64_t order_updated_hlc_ms;     /* LWW timestamp for order_key */
    char    *name;                     /* UTF-8 bytes (NUL-terminated when decoded/merged) */
    uint32_t name_len;                 /* exact UTF-8 byte length excluding trailing NUL */
    char    *order_key;                /* UTF-8 lexicographic bottom -> top sort key */
    uint32_t order_key_len;            /* exact byte length excluding trailing NUL */
} ilp1_layer;

typedef struct ilp1_page {
    float            page_width_pt, page_height_pt;
    uint32_t         paper_style, bg_argb;
    ilp1_stroke     *strokes;
    uint32_t         stroke_count;
    ilp1_text_block *text_blocks;
    uint32_t         text_block_count;
    ilp1_tombstone  *tombstones;
    uint32_t         tombstone_count;
    ilp1_layer      *layers;           /* bottom -> top; empty == implicit single Layer 1 (0,0) */
    uint32_t         layer_count;
    ilp1_tombstone  *layer_tombstones; /* CRDT tombstones for deleted layers */
    uint32_t         layer_tombstone_count;
} ilp1_page;

ILP1_API void        ilp1_page_init(ilp1_page *page);
ILP1_API void        ilp1_layer_init(ilp1_layer *layer);
ILP1_API bool        ilp1_page_has_non_default_layers(const ilp1_page *page);
ILP1_API void        ilp1_page_free(ilp1_page *page);
ILP1_API void        ilp1_free(void *ptr);
ILP1_API ilp1_status ilp1_decode(const uint8_t *data, size_t len, ilp1_page *out_page);
ILP1_API ilp1_status ilp1_encoded_size(const ilp1_page *page, size_t *out_size);
ILP1_API ilp1_status ilp1_encode_to(const ilp1_page *page, uint8_t *buf, size_t buf_cap, size_t *out_written);
ILP1_API ilp1_status ilp1_encode(const ilp1_page *page, uint8_t **out_buf, size_t *out_len);
/* Deterministic lossless CRDT merge (metadata from `a`; safe when `out_merged` aliases `a` or `b`). */
ILP1_API ilp1_status ilp1_merge(const ilp1_page *a, const ilp1_page *b, ilp1_page *out_merged);

#ifdef __cplusplus
}
#endif
#endif /* ILP1_H */

#ifdef ILP1_IMPLEMENTATION

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef ILP1_MALLOC
#define ILP1_MALLOC(sz)    malloc(sz)
#endif
#ifndef ILP1_CALLOC
#define ILP1_CALLOC(n, sz) calloc((n), (sz))
#endif
#ifndef ILP1_FREE
#define ILP1_FREE(ptr)     free(ptr)
#endif

static bool ilp1__add_sz(size_t a, size_t b, size_t *out) {
    if (b > ((size_t)-1) - a) return false;
    *out = a + b;
    return true;
}

static bool ilp1__mul_sz(size_t a, size_t b, size_t *out) {
    if (a != 0 && b > ((size_t)-1) / a) return false;
    *out = a * b;
    return true;
}

static uint32_t ilp1__u32(const uint8_t *p) {
    return ((uint32_t)p[0]) | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}
static uint64_t ilp1__u64(const uint8_t *p) {
    return ((uint64_t)ilp1__u32(p)) | ((uint64_t)ilp1__u32(p + 4) << 32);
}
static float ilp1__f32(const uint8_t *p) {
    uint32_t bits = ilp1__u32(p);
    float f = 0.0f;
    memcpy(&f, &bits, sizeof(f));
    return f;
}
static void ilp1__put_u32(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)(v & 0xFFu);         p[1] = (uint8_t)((v >> 8) & 0xFFu);
    p[2] = (uint8_t)((v >> 16) & 0xFFu); p[3] = (uint8_t)((v >> 24) & 0xFFu);
}
static void ilp1__put_u64(uint8_t *p, uint64_t v) {
    ilp1__put_u32(p, (uint32_t)(v & 0xFFFFFFFFull));
    ilp1__put_u32(p + 4, (uint32_t)((v >> 32) & 0xFFFFFFFFull));
}
static void ilp1__put_f32(uint8_t *p, float f) {
    uint32_t bits = 0;
    memcpy(&bits, &f, sizeof(bits));
    ilp1__put_u32(p, bits);
}
static float ilp1__clampf(float v, float lo, float hi) {
    return (v < lo) ? lo : ((v > hi) ? hi : v);
}
static float ilp1__norm_opacity(float op) {
    return isfinite(op) ? ilp1__clampf(op, 0.0f, 1.0f) : 1.0f;
}
static uint32_t ilp1__norm_blend(uint32_t bm) {
    return (bm == (uint32_t)ILP1_BLEND_MULTIPLY) ? (uint32_t)ILP1_BLEND_MULTIPLY : (uint32_t)ILP1_BLEND_NORMAL;
}
static int ilp1__cmp_f32(float a, float b) {
    return (a < b) ? -1 : ((a > b) ? 1 : 0);
}
static int ilp1__cmp_u64(uint64_t a, uint64_t b) { return (a < b) ? -1 : ((a > b) ? 1 : 0); }
static int ilp1__cmp_id(uint64_t a_hi, uint64_t a_lo, uint64_t b_hi, uint64_t b_lo) {
    int c = ilp1__cmp_u64(a_hi, b_hi);
    return (c != 0) ? c : ilp1__cmp_u64(a_lo, b_lo);
}
static int ilp1__cmp_bytes(const char *a, uint32_t a_len, const char *b, uint32_t b_len) {
    uint32_t min_len = (a_len < b_len) ? a_len : b_len;
    if (min_len > 0u) {
        int c = memcmp(a, b, (size_t)min_len);
        if (c != 0) return c;
    }
    return (a_len < b_len) ? -1 : ((a_len > b_len) ? 1 : 0);
}
static char *ilp1__dup_bytes(const char *src, uint32_t len) {
    char *out = (char *)ILP1_MALLOC((size_t)len + 1u);
    if (!out) return NULL;
    if (len > 0u && src) memcpy(out, src, (size_t)len);
    out[len] = '\0';
    return out;
}

static int ilp1__stroke_rival_wins(const ilp1_stroke *cur, const ilp1_stroke *cand) {
    int c;
    uint32_t k;
    if (cand->offset_updated_hlc_ms != cur->offset_updated_hlc_ms) {
        return cand->offset_updated_hlc_ms > cur->offset_updated_hlc_ms;
    }
    if ((c = ilp1__cmp_f32(cand->offset_x, cur->offset_x)) != 0) return c > 0;
    if ((c = ilp1__cmp_f32(cand->offset_y, cur->offset_y)) != 0) return c > 0;
    if ((c = ilp1__cmp_f32(cand->base_width_pt, cur->base_width_pt)) != 0) return c > 0;
    if (cand->argb_color != cur->argb_color) return cand->argb_color > cur->argb_color;
    if (cand->point_count != cur->point_count) return cand->point_count > cur->point_count;
    if ((c = ilp1__cmp_id(cand->layer_id_high, cand->layer_id_low, cur->layer_id_high, cur->layer_id_low)) != 0) {
        return c > 0;
    }
    if (cand->flags != cur->flags) return cand->flags > cur->flags;
    if (cand->created_hlc_ms != cur->created_hlc_ms) return cand->created_hlc_ms > cur->created_hlc_ms;
    if (cand->points && cur->points) {
        for (k = 0; k < cand->point_count; ++k) {
            if ((c = ilp1__cmp_f32(cand->points[k].x, cur->points[k].x)) != 0) return c > 0;
            if ((c = ilp1__cmp_f32(cand->points[k].y, cur->points[k].y)) != 0) return c > 0;
            if ((c = ilp1__cmp_f32(cand->points[k].pressure, cur->points[k].pressure)) != 0) return c > 0;
        }
    }
    return 0;
}

static int ilp1__text_rival_wins(const ilp1_text_block *cur, const ilp1_text_block *cand) {
    int c;
    if (cand->updated_hlc_ms != cur->updated_hlc_ms) {
        return cand->updated_hlc_ms > cur->updated_hlc_ms;
    }
    if (cand->text_len != cur->text_len) return cand->text_len > cur->text_len;
    if (cand->text_len > 0 && cand->text && cur->text) {
        c = memcmp(cand->text, cur->text, (size_t)cand->text_len);
        if (c != 0) return c > 0;
    }
    if (cand->argb_color != cur->argb_color) return cand->argb_color > cur->argb_color;
    if ((c = ilp1__cmp_f32(cand->x, cur->x)) != 0) return c > 0;
    if ((c = ilp1__cmp_f32(cand->y, cur->y)) != 0) return c > 0;
    if ((c = ilp1__cmp_f32(cand->width, cur->width)) != 0) return c > 0;
    return ilp1__cmp_f32(cand->font_size_pt, cur->font_size_pt) > 0;
}

static int ilp1__cmp_layer_order(const ilp1_layer *a, const ilp1_layer *b) {
    int c = ilp1__cmp_bytes(a->order_key, a->order_key_len, b->order_key, b->order_key_len);
    if (c != 0) return c;
    c = ilp1__cmp_u64(a->created_hlc_ms, b->created_hlc_ms);
    if (c != 0) return c;
    return ilp1__cmp_id(a->id_high, a->id_low, b->id_high, b->id_low);
}

static int ilp1__cmp_layer_val(const void *pa, const void *pb) {
    return ilp1__cmp_layer_order((const ilp1_layer *)pa, (const ilp1_layer *)pb);
}

static int ilp1__cmp_layer_ptr(const void *pa, const void *pb) {
    const ilp1_layer *a = *(const ilp1_layer *const *)pa;
    const ilp1_layer *b = *(const ilp1_layer *const *)pb;
    return ilp1__cmp_layer_order(a, b);
}

static int ilp1__layer_props_rival_wins(const ilp1_layer *cur, const ilp1_layer *cand) {
    int c;
    float cop, bop;
    uint32_t cbm, bbm;
    if (cand->props_updated_hlc_ms != cur->props_updated_hlc_ms) {
        return cand->props_updated_hlc_ms > cur->props_updated_hlc_ms;
    }
    if ((c = ilp1__cmp_bytes(cand->name, cand->name_len, cur->name, cur->name_len)) != 0) return c > 0;
    cop = ilp1__norm_opacity(cand->opacity);
    bop = ilp1__norm_opacity(cur->opacity);
    if ((c = ilp1__cmp_f32(cop, bop)) != 0) return c > 0;
    if ((int)cand->visible != (int)cur->visible) return (int)cand->visible > (int)cur->visible;
    if ((int)cand->locked != (int)cur->locked) return (int)cand->locked > (int)cur->locked;
    cbm = ilp1__norm_blend(cand->blend_mode);
    bbm = ilp1__norm_blend(cur->blend_mode);
    return cbm > bbm;
}

static int ilp1__layer_order_rival_wins(const ilp1_layer *cur, const ilp1_layer *cand) {
    if (cand->order_updated_hlc_ms != cur->order_updated_hlc_ms) {
        return cand->order_updated_hlc_ms > cur->order_updated_hlc_ms;
    }
    return ilp1__cmp_bytes(cand->order_key, cand->order_key_len, cur->order_key, cur->order_key_len) > 0;
}

ILP1_API void ilp1_page_init(ilp1_page *page) {
    if (!page) return;
    memset(page, 0, sizeof(*page));
    page->page_width_pt = 420.0f;
    page->page_height_pt = 595.0f;
    page->paper_style = (uint32_t)ILP1_PAPER_GRID;
    page->bg_argb = 0xFFFAF8F3u;
}

ILP1_API void ilp1_layer_init(ilp1_layer *layer) {
    if (!layer) return;
    memset(layer, 0, sizeof(*layer));
    layer->opacity = 1.0f;
    layer->visible = true;
    layer->locked = false;
    layer->blend_mode = (uint32_t)ILP1_BLEND_NORMAL;
}

ILP1_API bool ilp1_page_has_non_default_layers(const ilp1_page *page) {
    uint32_t i;
    if (!page) return false;
    if (page->layer_tombstone_count > 0u) return true;
    if (page->layer_count > 1u) return true;
    if (page->layer_count == 1u && page->layers) {
        const ilp1_layer *l = &page->layers[0];
        float op = isfinite(l->opacity) ? l->opacity : 1.0f;
        bool is_def_name = (l->name_len == 0u) ||
                           (l->name_len == 7u && l->name && memcmp(l->name, "Layer 1", 7u) == 0);
        if (l->id_high != 0ull || l->id_low != 0ull || !l->visible || l->locked ||
            ilp1__norm_blend(l->blend_mode) != (uint32_t)ILP1_BLEND_NORMAL ||
            fabsf(op - 1.0f) > 0.001f || !is_def_name) {
            return true;
        }
    }
    if (page->strokes) {
        for (i = 0; i < page->stroke_count; ++i) {
            if (page->strokes[i].layer_id_high != 0ull || page->strokes[i].layer_id_low != 0ull) {
                return true;
            }
        }
    }
    return false;
}

ILP1_API void ilp1_page_free(ilp1_page *page) {
    uint32_t i;
    if (!page) return;
    if (page->strokes) {
        for (i = 0; i < page->stroke_count; ++i) ILP1_FREE(page->strokes[i].points);
        ILP1_FREE(page->strokes);
    }
    if (page->text_blocks) {
        for (i = 0; i < page->text_block_count; ++i) ILP1_FREE(page->text_blocks[i].text);
        ILP1_FREE(page->text_blocks);
    }
    ILP1_FREE(page->tombstones);
    if (page->layers) {
        for (i = 0; i < page->layer_count; ++i) {
            ILP1_FREE(page->layers[i].name);
            ILP1_FREE(page->layers[i].order_key);
        }
        ILP1_FREE(page->layers);
    }
    ILP1_FREE(page->layer_tombstones);
    page->strokes = NULL;          page->stroke_count = 0;
    page->text_blocks = NULL;      page->text_block_count = 0;
    page->tombstones = NULL;       page->tombstone_count = 0;
    page->layers = NULL;           page->layer_count = 0;
    page->layer_tombstones = NULL; page->layer_tombstone_count = 0;
}

ILP1_API void ilp1_free(void *ptr) { ILP1_FREE(ptr); }

ILP1_API ilp1_status ilp1_decode(const uint8_t *data, size_t len, ilp1_page *out_page) {
    ilp1_page tmp;
    ilp1_status err = ILP1_OK;
    size_t pos = ILP1_HEADER_SIZE, need = 0;
    uint32_t style, s_cnt, t_cnt, m_cnt, i, k;

    if (!data || !out_page) return ILP1_ERR_INVALID_ARG;
    if (len < ILP1_HEADER_SIZE) return ILP1_ERR_TRUNCATED;
    if (data[0] != 'I' || data[1] != 'L' || data[2] != 'P' || data[3] != '1') return ILP1_ERR_BAD_MAGIC;
    if (ilp1__u32(data + 4) != ILP1_VERSION) return ILP1_ERR_UNSUPPORTED_VERSION;

    memset(&tmp, 0, sizeof(tmp));
    tmp.page_width_pt  = ilp1__f32(data + 8);
    tmp.page_height_pt = ilp1__f32(data + 12);
    if (!isfinite(tmp.page_width_pt) || !isfinite(tmp.page_height_pt) ||
        tmp.page_width_pt < ILP1_MIN_PAGE_PT || tmp.page_width_pt > ILP1_MAX_PAGE_PT ||
        tmp.page_height_pt < ILP1_MIN_PAGE_PT || tmp.page_height_pt > ILP1_MAX_PAGE_PT) {
        return ILP1_ERR_INVALID_DATA;
    }
    style              = ilp1__u32(data + 16);
    tmp.paper_style    = (style > (uint32_t)ILP1_PAPER_BLANK) ? (uint32_t)ILP1_PAPER_BLANK : style;
    tmp.bg_argb        = ilp1__u32(data + 20);
    s_cnt = ilp1__u32(data + 24);
    t_cnt = ilp1__u32(data + 28);
    m_cnt = ilp1__u32(data + 32);
    if (s_cnt > ILP1_MAX_STROKES || t_cnt > ILP1_MAX_TEXT_BLOCKS || m_cnt > ILP1_MAX_TOMBSTONES) {
        return ILP1_ERR_LIMIT_EXCEEDED;
    }

    if (s_cnt > 0) {
        uint64_t total_points = 0;
        if (!ilp1__mul_sz((size_t)s_cnt, ILP1_STROKE_HEADER_SIZE, &need) || need > len - pos) {
            err = ILP1_ERR_TRUNCATED; goto fail;
        }
        tmp.strokes = (ilp1_stroke *)ILP1_CALLOC((size_t)s_cnt, sizeof(ilp1_stroke));
        if (!tmp.strokes) { err = ILP1_ERR_NOMEM; goto fail; }
        tmp.stroke_count = s_cnt;
        for (i = 0; i < s_cnt; ++i) {
            ilp1_stroke *s = &tmp.strokes[i];
            uint32_t p_cnt;
            if (len - pos < ILP1_STROKE_HEADER_SIZE) { err = ILP1_ERR_TRUNCATED; goto fail; }
            s->id_high = ilp1__u64(data + pos);
            s->id_low = ilp1__u64(data + pos + 8);
            s->created_hlc_ms = ilp1__u64(data + pos + 16);
            s->argb_color = ilp1__u32(data + pos + 24);
            s->base_width_pt = ilp1__f32(data + pos + 28);
            s->flags = ilp1__u32(data + pos + 32);
            s->offset_x = ilp1__f32(data + pos + 36);
            s->offset_y = ilp1__f32(data + pos + 40);
            s->offset_updated_hlc_ms = ilp1__u64(data + pos + 44);
            p_cnt = ilp1__u32(data + pos + 52);
            pos += ILP1_STROKE_HEADER_SIZE;
            if (!isfinite(s->base_width_pt) || !isfinite(s->offset_x) || !isfinite(s->offset_y) ||
                fabsf(s->offset_x) > ILP1_MAX_COORD_ABS || fabsf(s->offset_y) > ILP1_MAX_COORD_ABS) {
                err = ILP1_ERR_INVALID_DATA; goto fail;
            }
            s->base_width_pt = ilp1__clampf(s->base_width_pt, 0.1f, 200.0f);
            if (p_cnt > ILP1_MAX_POINTS || (uint64_t)p_cnt > (uint64_t)ILP1_MAX_TOTAL_POINTS - total_points) {
                err = ILP1_ERR_LIMIT_EXCEEDED; goto fail;
            }
            total_points += (uint64_t)p_cnt;
            if (!ilp1__mul_sz((size_t)p_cnt, ILP1_POINT_SIZE, &need) || need > len - pos) {
                err = ILP1_ERR_TRUNCATED; goto fail;
            }
            if (p_cnt > 0) {
                s->points = (ilp1_point *)ILP1_MALLOC((size_t)p_cnt * sizeof(ilp1_point));
                if (!s->points) { err = ILP1_ERR_NOMEM; goto fail; }
                s->point_count = p_cnt;
                for (k = 0; k < p_cnt; ++k, pos += ILP1_POINT_SIZE) {
                    float px = ilp1__f32(data + pos);
                    float py = ilp1__f32(data + pos + 4);
                    float pr = ilp1__f32(data + pos + 8);
                    if (!isfinite(px) || !isfinite(py) || !isfinite(pr) ||
                        fabsf(px) > ILP1_MAX_COORD_ABS || fabsf(py) > ILP1_MAX_COORD_ABS) {
                        err = ILP1_ERR_INVALID_DATA; goto fail;
                    }
                    s->points[k].x = px;
                    s->points[k].y = py;
                    s->points[k].pressure = ilp1__clampf(pr, 0.0f, 2.0f);
                }
            }
        }
    }

    if (t_cnt > 0) {
        uint64_t total_text_bytes = 0;
        if (!ilp1__mul_sz((size_t)t_cnt, ILP1_TEXT_BLOCK_HEADER_SIZE, &need) || need > len - pos) {
            err = ILP1_ERR_TRUNCATED; goto fail;
        }
        tmp.text_blocks = (ilp1_text_block *)ILP1_CALLOC((size_t)t_cnt, sizeof(ilp1_text_block));
        if (!tmp.text_blocks) { err = ILP1_ERR_NOMEM; goto fail; }
        tmp.text_block_count = t_cnt;
        for (i = 0; i < t_cnt; ++i) {
            ilp1_text_block *tb = &tmp.text_blocks[i];
            uint32_t ulen;
            if (len - pos < ILP1_TEXT_BLOCK_HEADER_SIZE) { err = ILP1_ERR_TRUNCATED; goto fail; }
            tb->id_high = ilp1__u64(data + pos);
            tb->id_low = ilp1__u64(data + pos + 8);
            tb->updated_hlc_ms = ilp1__u64(data + pos + 16);
            tb->x = ilp1__f32(data + pos + 24);
            tb->y = ilp1__f32(data + pos + 28);
            tb->width = ilp1__f32(data + pos + 32);
            tb->font_size_pt = ilp1__f32(data + pos + 36);
            tb->argb_color = ilp1__u32(data + pos + 40);
            ulen = ilp1__u32(data + pos + 44);
            pos += ILP1_TEXT_BLOCK_HEADER_SIZE;
            if (!isfinite(tb->x) || !isfinite(tb->y) || !isfinite(tb->width) || !isfinite(tb->font_size_pt) ||
                fabsf(tb->x) > ILP1_MAX_COORD_ABS || fabsf(tb->y) > ILP1_MAX_COORD_ABS) {
                err = ILP1_ERR_INVALID_DATA; goto fail;
            }
            tb->width = ilp1__clampf(tb->width, 16.0f, 16384.0f);
            tb->font_size_pt = ilp1__clampf(tb->font_size_pt, 4.0f, 512.0f);
            if (ulen > ILP1_MAX_TEXT_BYTES || (uint64_t)ulen > (uint64_t)ILP1_MAX_TOTAL_TEXT_BYTES - total_text_bytes) {
                err = ILP1_ERR_LIMIT_EXCEEDED; goto fail;
            }
            total_text_bytes += (uint64_t)ulen;
            if ((size_t)ulen > len - pos) { err = ILP1_ERR_TRUNCATED; goto fail; }
            tb->text = (char *)ILP1_MALLOC((size_t)ulen + 1u);
            if (!tb->text) { err = ILP1_ERR_NOMEM; goto fail; }
            if (ulen > 0) { memcpy(tb->text, data + pos, (size_t)ulen); pos += (size_t)ulen; }
            tb->text[ulen] = '\0';
            tb->text_len = ulen;
        }
    }

    if (m_cnt > 0) {
        if (!ilp1__mul_sz((size_t)m_cnt, ILP1_TOMBSTONE_SIZE, &need) || need > len - pos) {
            err = ILP1_ERR_TRUNCATED; goto fail;
        }
        tmp.tombstones = (ilp1_tombstone *)ILP1_MALLOC((size_t)m_cnt * sizeof(ilp1_tombstone));
        if (!tmp.tombstones) { err = ILP1_ERR_NOMEM; goto fail; }
        tmp.tombstone_count = m_cnt;
        for (i = 0; i < m_cnt; ++i, pos += ILP1_TOMBSTONE_SIZE) {
            tmp.tombstones[i].target_id_high = ilp1__u64(data + pos);
            tmp.tombstones[i].target_id_low  = ilp1__u64(data + pos + 8);
            tmp.tombstones[i].deleted_hlc_ms = ilp1__u64(data + pos + 16);
        }
    }

    /* Optional trailing "LAYR" vector layer chunk (zero-overhead backward compatible) */
    if (pos < len) {
        size_t rem = len - pos;
        size_t tag_len = (rem < 4u) ? rem : 4u;
        if (memcmp(data + pos, "LAYR", tag_len) == 0) {
            uint32_t lver, l_cnt, lt_cnt, bind_cnt;
            size_t min_need = 0, part = 0;
            if (rem < ILP1_LAYR_HEADER_SIZE) { err = ILP1_ERR_TRUNCATED; goto fail; }
            lver     = ilp1__u32(data + pos + 4u);
            l_cnt    = ilp1__u32(data + pos + 8u);
            lt_cnt   = ilp1__u32(data + pos + 12u);
            bind_cnt = ilp1__u32(data + pos + 16u);
            pos += ILP1_LAYR_HEADER_SIZE;
            if (lver != ILP1_LAYR_VERSION) { err = ILP1_ERR_UNSUPPORTED_VERSION; goto fail; }
            if (l_cnt > ILP1_MAX_LAYERS || lt_cnt > ILP1_MAX_LAYER_TOMBSTONES || bind_cnt > tmp.stroke_count) {
                err = ILP1_ERR_LIMIT_EXCEEDED; goto fail;
            }
            if (!ilp1__mul_sz((size_t)l_cnt, ILP1_LAYR_RECORD_FIXED_SIZE, &min_need) ||
                !ilp1__mul_sz((size_t)lt_cnt, ILP1_TOMBSTONE_SIZE, &part) ||
                !ilp1__add_sz(min_need, part, &min_need) ||
                !ilp1__mul_sz((size_t)bind_cnt, ILP1_LAYR_BINDING_SIZE, &part) ||
                !ilp1__add_sz(min_need, part, &min_need) ||
                min_need > len - pos) {
                err = ILP1_ERR_TRUNCATED; goto fail;
            }

            if (l_cnt > 0u) {
                tmp.layers = (ilp1_layer *)ILP1_CALLOC((size_t)l_cnt, sizeof(ilp1_layer));
                if (!tmp.layers) { err = ILP1_ERR_NOMEM; goto fail; }
                tmp.layer_count = l_cnt;
                for (i = 0; i < l_cnt; ++i) {
                    ilp1_layer *l = &tmp.layers[i];
                    uint32_t lflags, name_len, order_len;
                    if (len - pos < 52u) { err = ILP1_ERR_TRUNCATED; goto fail; }
                    l->id_high              = ilp1__u64(data + pos);
                    l->id_low               = ilp1__u64(data + pos + 8u);
                    l->opacity              = ilp1__f32(data + pos + 16u);
                    lflags                  = ilp1__u32(data + pos + 20u);
                    l->created_hlc_ms       = ilp1__u64(data + pos + 24u);
                    l->props_updated_hlc_ms = ilp1__u64(data + pos + 32u);
                    l->order_updated_hlc_ms = ilp1__u64(data + pos + 40u);
                    name_len                = ilp1__u32(data + pos + 48u);
                    pos += 52u;
                    if (name_len > ILP1_MAX_LAYER_NAME_BYTES) { err = ILP1_ERR_LIMIT_EXCEEDED; goto fail; }
                    if ((size_t)name_len > len - pos) { err = ILP1_ERR_TRUNCATED; goto fail; }
                    l->name = ilp1__dup_bytes((const char *)(data + pos), name_len);
                    if (!l->name) { err = ILP1_ERR_NOMEM; goto fail; }
                    l->name_len = name_len;
                    pos += (size_t)name_len;
                    if (len - pos < 4u) { err = ILP1_ERR_TRUNCATED; goto fail; }
                    order_len = ilp1__u32(data + pos);
                    pos += 4u;
                    if (order_len > ILP1_MAX_LAYER_ORDER_KEY_BYTES) { err = ILP1_ERR_LIMIT_EXCEEDED; goto fail; }
                    if ((size_t)order_len > len - pos) { err = ILP1_ERR_TRUNCATED; goto fail; }
                    l->order_key = ilp1__dup_bytes((const char *)(data + pos), order_len);
                    if (!l->order_key) { err = ILP1_ERR_NOMEM; goto fail; }
                    l->order_key_len = order_len;
                    pos += (size_t)order_len;
                    l->opacity    = ilp1__norm_opacity(l->opacity);
                    l->visible    = (lflags & ILP1_LAYER_FLAG_VISIBLE) != 0u;
                    l->locked     = (lflags & ILP1_LAYER_FLAG_LOCKED) != 0u;
                    l->blend_mode = ilp1__norm_blend((lflags >> ILP1_LAYER_BLEND_SHIFT) & 0xFu);
                }
            }

            if (lt_cnt > 0u) {
                if (!ilp1__mul_sz((size_t)lt_cnt, ILP1_TOMBSTONE_SIZE, &need) || need > len - pos) {
                    err = ILP1_ERR_TRUNCATED; goto fail;
                }
                tmp.layer_tombstones = (ilp1_tombstone *)ILP1_MALLOC((size_t)lt_cnt * sizeof(ilp1_tombstone));
                if (!tmp.layer_tombstones) { err = ILP1_ERR_NOMEM; goto fail; }
                tmp.layer_tombstone_count = lt_cnt;
                for (i = 0; i < lt_cnt; ++i, pos += ILP1_TOMBSTONE_SIZE) {
                    tmp.layer_tombstones[i].target_id_high = ilp1__u64(data + pos);
                    tmp.layer_tombstones[i].target_id_low  = ilp1__u64(data + pos + 8u);
                    tmp.layer_tombstones[i].deleted_hlc_ms = ilp1__u64(data + pos + 16u);
                }
            }

            if (bind_cnt > 0u) {
                if (!ilp1__mul_sz((size_t)bind_cnt, ILP1_LAYR_BINDING_SIZE, &need) || need > len - pos) {
                    err = ILP1_ERR_TRUNCATED; goto fail;
                }
                for (i = 0; i < bind_cnt; ++i, pos += ILP1_LAYR_BINDING_SIZE) {
                    uint32_t s_idx = ilp1__u32(data + pos);
                    uint64_t l_hi  = ilp1__u64(data + pos + 4u);
                    uint64_t l_lo  = ilp1__u64(data + pos + 12u);
                    if (s_idx >= tmp.stroke_count) { err = ILP1_ERR_INVALID_DATA; goto fail; }
                    tmp.strokes[s_idx].layer_id_high = l_hi;
                    tmp.strokes[s_idx].layer_id_low  = l_lo;
                }
            }

            if (tmp.layer_count > 1u) {
                qsort(tmp.layers, (size_t)tmp.layer_count, sizeof(ilp1_layer), ilp1__cmp_layer_val);
            }
        }
    }

    *out_page = tmp;
    return ILP1_OK;
fail:
    ilp1_page_free(&tmp);
    return err;
}

ILP1_API ilp1_status ilp1_encoded_size(const ilp1_page *page, size_t *out_size) {
    size_t total = ILP1_HEADER_SIZE, part = 0;
    uint32_t i;
    if (!page || !out_size) return ILP1_ERR_INVALID_ARG;
    if ((page->stroke_count && !page->strokes) || (page->text_block_count && !page->text_blocks) ||
        (page->tombstone_count && !page->tombstones) || (page->layer_count && !page->layers) ||
        (page->layer_tombstone_count && !page->layer_tombstones)) {
        return ILP1_ERR_INVALID_ARG;
    }
    if (page->layer_count > ILP1_MAX_LAYERS || page->layer_tombstone_count > ILP1_MAX_LAYER_TOMBSTONES) {
        return ILP1_ERR_LIMIT_EXCEEDED;
    }

    for (i = 0; i < page->stroke_count; ++i) {
        const ilp1_stroke *s = &page->strokes[i];
        if (s->point_count && !s->points) return ILP1_ERR_INVALID_ARG;
        if (!ilp1__add_sz(total, ILP1_STROKE_HEADER_SIZE, &total) ||
            !ilp1__mul_sz((size_t)s->point_count, ILP1_POINT_SIZE, &part) ||
            !ilp1__add_sz(total, part, &total)) return ILP1_ERR_OVERFLOW;
    }
    for (i = 0; i < page->text_block_count; ++i) {
        const ilp1_text_block *tb = &page->text_blocks[i];
        if (tb->text_len && !tb->text) return ILP1_ERR_INVALID_ARG;
        if (!ilp1__add_sz(total, ILP1_TEXT_BLOCK_HEADER_SIZE, &total) ||
            !ilp1__add_sz(total, (size_t)tb->text_len, &total)) return ILP1_ERR_OVERFLOW;
    }
    if (!ilp1__mul_sz((size_t)page->tombstone_count, ILP1_TOMBSTONE_SIZE, &part) ||
        !ilp1__add_sz(total, part, &total)) return ILP1_ERR_OVERFLOW;

    for (i = 0; i < page->layer_count; ++i) {
        const ilp1_layer *l = &page->layers[i];
        if ((l->name_len && !l->name) || (l->order_key_len && !l->order_key)) return ILP1_ERR_INVALID_ARG;
        if (l->name_len > ILP1_MAX_LAYER_NAME_BYTES || l->order_key_len > ILP1_MAX_LAYER_ORDER_KEY_BYTES) {
            return ILP1_ERR_LIMIT_EXCEEDED;
        }
    }

    if (ilp1_page_has_non_default_layers(page)) {
        uint32_t bind_cnt = 0;
        if (!ilp1__add_sz(total, ILP1_LAYR_HEADER_SIZE, &total)) return ILP1_ERR_OVERFLOW;
        if (page->layer_count == 0u) {
            /* Implicit default Layer 1: "Layer 1" (7B) + "000000" (6B) */
            if (!ilp1__add_sz(total, ILP1_LAYR_RECORD_FIXED_SIZE + 7u + 6u, &total)) return ILP1_ERR_OVERFLOW;
        } else {
            for (i = 0; i < page->layer_count; ++i) {
                const ilp1_layer *l = &page->layers[i];
                if (!ilp1__add_sz(total, ILP1_LAYR_RECORD_FIXED_SIZE, &total) ||
                    !ilp1__add_sz(total, (size_t)l->name_len, &total) ||
                    !ilp1__add_sz(total, (size_t)l->order_key_len, &total)) {
                    return ILP1_ERR_OVERFLOW;
                }
            }
        }
        if (!ilp1__mul_sz((size_t)page->layer_tombstone_count, ILP1_TOMBSTONE_SIZE, &part) ||
            !ilp1__add_sz(total, part, &total)) return ILP1_ERR_OVERFLOW;
        for (i = 0; i < page->stroke_count; ++i) {
            if (page->strokes[i].layer_id_high != 0ull || page->strokes[i].layer_id_low != 0ull) {
                bind_cnt++;
            }
        }
        if (!ilp1__mul_sz((size_t)bind_cnt, ILP1_LAYR_BINDING_SIZE, &part) ||
            !ilp1__add_sz(total, part, &total)) return ILP1_ERR_OVERFLOW;
    }

    *out_size = total;
    return ILP1_OK;
}

ILP1_API ilp1_status ilp1_encode_to(const ilp1_page *page, uint8_t *buf, size_t buf_cap, size_t *out_written) {
    size_t need = 0, pos = ILP1_HEADER_SIZE;
    uint32_t i, k;
    ilp1_status st = ilp1_encoded_size(page, &need);
    if (st != ILP1_OK) return st;
    if (!buf) return ILP1_ERR_INVALID_ARG;
    if (buf_cap < need) return ILP1_ERR_BUFFER_TOO_SMALL;

    buf[0] = 'I'; buf[1] = 'L'; buf[2] = 'P'; buf[3] = '1';
    ilp1__put_u32(buf + 4,  ILP1_VERSION);
    ilp1__put_f32(buf + 8,  page->page_width_pt);
    ilp1__put_f32(buf + 12, page->page_height_pt);
    ilp1__put_u32(buf + 16, page->paper_style);
    ilp1__put_u32(buf + 20, page->bg_argb);
    ilp1__put_u32(buf + 24, page->stroke_count);
    ilp1__put_u32(buf + 28, page->text_block_count);
    ilp1__put_u32(buf + 32, page->tombstone_count);
    ilp1__put_u32(buf + 36, 0u);

    for (i = 0; i < page->stroke_count; ++i) {
        const ilp1_stroke *s = &page->strokes[i];
        ilp1__put_u64(buf + pos, s->id_high);             ilp1__put_u64(buf + pos + 8, s->id_low);
        ilp1__put_u64(buf + pos + 16, s->created_hlc_ms); ilp1__put_u32(buf + pos + 24, s->argb_color);
        ilp1__put_f32(buf + pos + 28, s->base_width_pt);  ilp1__put_u32(buf + pos + 32, s->flags);
        ilp1__put_f32(buf + pos + 36, s->offset_x);       ilp1__put_f32(buf + pos + 40, s->offset_y);
        ilp1__put_u64(buf + pos + 44, s->offset_updated_hlc_ms);
        ilp1__put_u32(buf + pos + 52, s->point_count);
        pos += ILP1_STROKE_HEADER_SIZE;
        for (k = 0; k < s->point_count; ++k, pos += ILP1_POINT_SIZE) {
            ilp1__put_f32(buf + pos, s->points[k].x);
            ilp1__put_f32(buf + pos + 4, s->points[k].y);
            ilp1__put_f32(buf + pos + 8, s->points[k].pressure);
        }
    }
    for (i = 0; i < page->text_block_count; ++i) {
        const ilp1_text_block *tb = &page->text_blocks[i];
        ilp1__put_u64(buf + pos, tb->id_high);            ilp1__put_u64(buf + pos + 8, tb->id_low);
        ilp1__put_u64(buf + pos + 16, tb->updated_hlc_ms);
        ilp1__put_f32(buf + pos + 24, tb->x);             ilp1__put_f32(buf + pos + 28, tb->y);
        ilp1__put_f32(buf + pos + 32, tb->width);         ilp1__put_f32(buf + pos + 36, tb->font_size_pt);
        ilp1__put_u32(buf + pos + 40, tb->argb_color);    ilp1__put_u32(buf + pos + 44, tb->text_len);
        pos += ILP1_TEXT_BLOCK_HEADER_SIZE;
        if (tb->text_len > 0) { memcpy(buf + pos, tb->text, (size_t)tb->text_len); pos += (size_t)tb->text_len; }
    }
    for (i = 0; i < page->tombstone_count; ++i, pos += ILP1_TOMBSTONE_SIZE) {
        ilp1__put_u64(buf + pos, page->tombstones[i].target_id_high);
        ilp1__put_u64(buf + pos + 8, page->tombstones[i].target_id_low);
        ilp1__put_u64(buf + pos + 16, page->tombstones[i].deleted_hlc_ms);
    }

    if (ilp1_page_has_non_default_layers(page)) {
        const ilp1_layer *sorted[ILP1_MAX_LAYERS];
        ilp1_layer def_layer;
        char def_name[8] = "Layer 1";
        char def_order[7] = "000000";
        uint32_t eff_cnt = 0, bind_cnt = 0;

        if (page->layer_count == 0u) {
            ilp1_layer_init(&def_layer);
            def_layer.name = def_name;
            def_layer.name_len = 7u;
            def_layer.order_key = def_order;
            def_layer.order_key_len = 6u;
            sorted[0] = &def_layer;
            eff_cnt = 1u;
        } else {
            eff_cnt = page->layer_count;
            for (i = 0; i < eff_cnt; ++i) sorted[i] = &page->layers[i];
            if (eff_cnt > 1u) {
                qsort(sorted, (size_t)eff_cnt, sizeof(const ilp1_layer *), ilp1__cmp_layer_ptr);
            }
        }

        for (i = 0; i < page->stroke_count; ++i) {
            if (page->strokes[i].layer_id_high != 0ull || page->strokes[i].layer_id_low != 0ull) {
                bind_cnt++;
            }
        }

        buf[pos] = 'L'; buf[pos + 1u] = 'A'; buf[pos + 2u] = 'Y'; buf[pos + 3u] = 'R';
        ilp1__put_u32(buf + pos + 4u,  ILP1_LAYR_VERSION);
        ilp1__put_u32(buf + pos + 8u,  eff_cnt);
        ilp1__put_u32(buf + pos + 12u, page->layer_tombstone_count);
        ilp1__put_u32(buf + pos + 16u, bind_cnt);
        pos += ILP1_LAYR_HEADER_SIZE;

        for (i = 0; i < eff_cnt; ++i) {
            const ilp1_layer *l = sorted[i];
            float op = ilp1__norm_opacity(l->opacity);
            uint32_t lflags = (l->visible ? ILP1_LAYER_FLAG_VISIBLE : 0u) |
                              (l->locked ? ILP1_LAYER_FLAG_LOCKED : 0u) |
                              ((ilp1__norm_blend(l->blend_mode) & 0xFu) << ILP1_LAYER_BLEND_SHIFT);
            ilp1__put_u64(buf + pos,       l->id_high);
            ilp1__put_u64(buf + pos + 8u,  l->id_low);
            ilp1__put_f32(buf + pos + 16u, op);
            ilp1__put_u32(buf + pos + 20u, lflags);
            ilp1__put_u64(buf + pos + 24u, l->created_hlc_ms);
            ilp1__put_u64(buf + pos + 32u, l->props_updated_hlc_ms);
            ilp1__put_u64(buf + pos + 40u, l->order_updated_hlc_ms);
            ilp1__put_u32(buf + pos + 48u, l->name_len);
            pos += 52u;
            if (l->name_len > 0u) {
                memcpy(buf + pos, l->name, (size_t)l->name_len);
                pos += (size_t)l->name_len;
            }
            ilp1__put_u32(buf + pos, l->order_key_len);
            pos += 4u;
            if (l->order_key_len > 0u) {
                memcpy(buf + pos, l->order_key, (size_t)l->order_key_len);
                pos += (size_t)l->order_key_len;
            }
        }

        for (i = 0; i < page->layer_tombstone_count; ++i, pos += ILP1_TOMBSTONE_SIZE) {
            ilp1__put_u64(buf + pos,       page->layer_tombstones[i].target_id_high);
            ilp1__put_u64(buf + pos + 8u,  page->layer_tombstones[i].target_id_low);
            ilp1__put_u64(buf + pos + 16u, page->layer_tombstones[i].deleted_hlc_ms);
        }

        for (i = 0; i < page->stroke_count; ++i) {
            const ilp1_stroke *s = &page->strokes[i];
            if (s->layer_id_high != 0ull || s->layer_id_low != 0ull) {
                ilp1__put_u32(buf + pos,       i);
                ilp1__put_u64(buf + pos + 4u,  s->layer_id_high);
                ilp1__put_u64(buf + pos + 12u, s->layer_id_low);
                pos += ILP1_LAYR_BINDING_SIZE;
            }
        }
    }

    if (out_written) *out_written = pos;
    return ILP1_OK;
}

ILP1_API ilp1_status ilp1_encode(const ilp1_page *page, uint8_t **out_buf, size_t *out_len) {
    size_t need = 0;
    uint8_t *buf;
    ilp1_status st;
    if (!out_buf || !out_len) return ILP1_ERR_INVALID_ARG;
    *out_buf = NULL; *out_len = 0;
    st = ilp1_encoded_size(page, &need);
    if (st != ILP1_OK) return st;
    buf = (uint8_t *)ILP1_MALLOC(need);
    if (!buf) return ILP1_ERR_NOMEM;
    st = ilp1_encode_to(page, buf, need, out_len);
    if (st != ILP1_OK) { ILP1_FREE(buf); *out_len = 0; return st; }
    *out_buf = buf;
    return ILP1_OK;
}

typedef struct ilp1__sref { const ilp1_stroke *s; uint32_t ord; } ilp1__sref;
typedef struct ilp1__tref { const ilp1_text_block *t; uint32_t ord; } ilp1__tref;
typedef struct ilp1__lref { const ilp1_layer *l; uint32_t ord; } ilp1__lref;

static int ilp1__cmp_tomb(const void *pa, const void *pb) {
    const ilp1_tombstone *a = (const ilp1_tombstone *)pa, *b = (const ilp1_tombstone *)pb;
    int c = ilp1__cmp_id(a->target_id_high, a->target_id_low, b->target_id_high, b->target_id_low);
    return c ? c : ilp1__cmp_u64(a->deleted_hlc_ms, b->deleted_hlc_ms);
}
static int ilp1__cmp_sref(const void *pa, const void *pb) {
    const ilp1__sref *a = (const ilp1__sref *)pa, *b = (const ilp1__sref *)pb;
    int c = ilp1__cmp_id(a->s->id_high, a->s->id_low, b->s->id_high, b->s->id_low);
    return c ? c : ((a->ord < b->ord) ? -1 : ((a->ord > b->ord) ? 1 : 0));
}
static int ilp1__cmp_sfinal(const void *pa, const void *pb) {
    const ilp1_stroke *a = (const ilp1_stroke *)pa, *b = (const ilp1_stroke *)pb;
    int c = ilp1__cmp_u64(a->created_hlc_ms, b->created_hlc_ms);
    return c ? c : ilp1__cmp_id(a->id_high, a->id_low, b->id_high, b->id_low);
}
static int ilp1__cmp_tref(const void *pa, const void *pb) {
    const ilp1__tref *a = (const ilp1__tref *)pa, *b = (const ilp1__tref *)pb;
    int c = ilp1__cmp_id(a->t->id_high, a->t->id_low, b->t->id_high, b->t->id_low);
    return c ? c : ((a->ord < b->ord) ? -1 : ((a->ord > b->ord) ? 1 : 0));
}
static int ilp1__cmp_lref(const void *pa, const void *pb) {
    const ilp1__lref *a = (const ilp1__lref *)pa, *b = (const ilp1__lref *)pb;
    int c = ilp1__cmp_id(a->l->id_high, a->l->id_low, b->l->id_high, b->l->id_low);
    return c ? c : ((a->ord < b->ord) ? -1 : ((a->ord > b->ord) ? 1 : 0));
}
static const ilp1_tombstone *ilp1__find_tomb(const ilp1_tombstone *tm, uint32_t n, uint64_t hi, uint64_t lo) {
    uint32_t lo_i = 0, hi_i = n;
    while (lo_i < hi_i) {
        uint32_t mid = lo_i + (hi_i - lo_i) / 2u;
        int c = ilp1__cmp_id(tm[mid].target_id_high, tm[mid].target_id_low, hi, lo);
        if (c == 0) return &tm[mid];
        if (c < 0) lo_i = mid + 1u; else hi_i = mid;
    }
    return NULL;
}

static bool ilp1__has_layer_id(const ilp1_layer *layers, uint32_t count, uint64_t hi, uint64_t lo) {
    uint32_t i;
    for (i = 0; i < count; ++i) {
        if (layers[i].id_high == hi && layers[i].id_low == lo) return true;
    }
    return false;
}

ILP1_API ilp1_status ilp1_merge(const ilp1_page *a, const ilp1_page *b, ilp1_page *out_merged) {
    ilp1_page res;
    ilp1_status err = ILP1_OK;
    ilp1__sref *srefs = NULL;
    ilp1__tref *trefs = NULL;
    ilp1__lref *lrefs = NULL;
    size_t n_tm, n_st, n_tb;
    uint32_t i;

    if (!a || !b || !out_merged) return ILP1_ERR_INVALID_ARG;
    if ((a->stroke_count && !a->strokes) || (b->stroke_count && !b->strokes) ||
        (a->text_block_count && !a->text_blocks) || (b->text_block_count && !b->text_blocks) ||
        (a->tombstone_count && !a->tombstones) || (b->tombstone_count && !b->tombstones) ||
        (a->layer_count && !a->layers) || (b->layer_count && !b->layers) ||
        (a->layer_tombstone_count && !a->layer_tombstones) ||
        (b->layer_tombstone_count && !b->layer_tombstones)) {
        return ILP1_ERR_INVALID_ARG;
    }

    memset(&res, 0, sizeof(res));
    res.page_width_pt = a->page_width_pt; res.page_height_pt = a->page_height_pt;
    res.paper_style = a->paper_style;     res.bg_argb = a->bg_argb;

    n_tm = (size_t)a->tombstone_count + (size_t)b->tombstone_count;
    n_st = (size_t)a->stroke_count + (size_t)b->stroke_count;
    n_tb = (size_t)a->text_block_count + (size_t)b->text_block_count;
    if (n_tm > ILP1_MAX_TOMBSTONES || n_st > ILP1_MAX_STROKES || n_tb > ILP1_MAX_TEXT_BLOCKS ||
        a->layer_count > ILP1_MAX_LAYERS || b->layer_count > ILP1_MAX_LAYERS ||
        a->layer_tombstone_count > ILP1_MAX_LAYER_TOMBSTONES ||
        b->layer_tombstone_count > ILP1_MAX_LAYER_TOMBSTONES) {
        return ILP1_ERR_LIMIT_EXCEEDED;
    }

    if (n_tm > 0) {
        uint32_t out_n = 0;
        res.tombstones = (ilp1_tombstone *)ILP1_MALLOC(n_tm * sizeof(ilp1_tombstone));
        if (!res.tombstones) { err = ILP1_ERR_NOMEM; goto fail; }
        if (a->tombstone_count) memcpy(res.tombstones, a->tombstones, (size_t)a->tombstone_count * sizeof(ilp1_tombstone));
        if (b->tombstone_count) memcpy(res.tombstones + a->tombstone_count, b->tombstones, (size_t)b->tombstone_count * sizeof(ilp1_tombstone));
        qsort(res.tombstones, n_tm, sizeof(ilp1_tombstone), ilp1__cmp_tomb);
        for (i = 0; i < (uint32_t)n_tm; ++i) {
            if (out_n && res.tombstones[out_n - 1u].target_id_high == res.tombstones[i].target_id_high &&
                res.tombstones[out_n - 1u].target_id_low == res.tombstones[i].target_id_low) {
                if (res.tombstones[i].deleted_hlc_ms > res.tombstones[out_n - 1u].deleted_hlc_ms)
                    res.tombstones[out_n - 1u].deleted_hlc_ms = res.tombstones[i].deleted_hlc_ms;
            } else {
                res.tombstones[out_n++] = res.tombstones[i];
            }
        }
        res.tombstone_count = out_n;
    }

    if (n_st > 0) {
        uint32_t rn = 0, out_n = 0;
        const ilp1_page *srcs[2] = {a, b};
        int si;
        srefs = (ilp1__sref *)ILP1_MALLOC(n_st * sizeof(ilp1__sref));
        if (!srefs) { err = ILP1_ERR_NOMEM; goto fail; }
        for (si = 0; si < 2; ++si) {
            for (i = 0; i < srcs[si]->stroke_count; ++i) {
                const ilp1_stroke *s = &srcs[si]->strokes[i];
                if (s->point_count && !s->points) { err = ILP1_ERR_INVALID_ARG; goto fail; }
                if (!ilp1__find_tomb(res.tombstones, res.tombstone_count, s->id_high, s->id_low)) {
                    srefs[rn].s = s; srefs[rn].ord = rn; rn++;
                }
            }
        }
        if (rn > 0) {
            qsort(srefs, (size_t)rn, sizeof(ilp1__sref), ilp1__cmp_sref);
            res.strokes = (ilp1_stroke *)ILP1_CALLOC((size_t)rn, sizeof(ilp1_stroke));
            if (!res.strokes) { err = ILP1_ERR_NOMEM; goto fail; }
            for (i = 0; i < rn; ) {
                ilp1_stroke cur = *srefs[i].s;
                const ilp1_point *pts = cur.points;
                uint32_t j = i + 1u;
                while (j < rn && srefs[j].s->id_high == cur.id_high && srefs[j].s->id_low == cur.id_low) {
                    if (ilp1__stroke_rival_wins(&cur, srefs[j].s)) {
                        cur = *srefs[j].s;
                        pts = srefs[j].s->points;
                    }
                    j++;
                }
                cur.points = NULL;
                if (cur.point_count > 0) {
                    cur.points = (ilp1_point *)ILP1_MALLOC((size_t)cur.point_count * sizeof(ilp1_point));
                    if (!cur.points) { res.stroke_count = out_n; err = ILP1_ERR_NOMEM; goto fail; }
                    memcpy(cur.points, pts, (size_t)cur.point_count * sizeof(ilp1_point));
                }
                res.strokes[out_n++] = cur;
                i = j;
            }
            res.stroke_count = out_n;
            qsort(res.strokes, (size_t)out_n, sizeof(ilp1_stroke), ilp1__cmp_sfinal);
        }
        ILP1_FREE(srefs); srefs = NULL;
    }

    if (n_tb > 0) {
        uint32_t rn = 0, out_n = 0;
        const ilp1_page *srcs[2] = {a, b};
        int si;
        trefs = (ilp1__tref *)ILP1_MALLOC(n_tb * sizeof(ilp1__tref));
        if (!trefs) { err = ILP1_ERR_NOMEM; goto fail; }
        for (si = 0; si < 2; ++si) {
            for (i = 0; i < srcs[si]->text_block_count; ++i) {
                const ilp1_text_block *tb = &srcs[si]->text_blocks[i];
                const ilp1_tombstone *tm;
                if (tb->text_len && !tb->text) { err = ILP1_ERR_INVALID_ARG; goto fail; }
                tm = ilp1__find_tomb(res.tombstones, res.tombstone_count, tb->id_high, tb->id_low);
                if (!tm || tm->deleted_hlc_ms < tb->updated_hlc_ms) {
                    trefs[rn].t = tb; trefs[rn].ord = rn; rn++;
                }
            }
        }
        if (rn > 0) {
            qsort(trefs, (size_t)rn, sizeof(ilp1__tref), ilp1__cmp_tref);
            res.text_blocks = (ilp1_text_block *)ILP1_CALLOC((size_t)rn, sizeof(ilp1_text_block));
            if (!res.text_blocks) { err = ILP1_ERR_NOMEM; goto fail; }
            for (i = 0; i < rn; ) {
                const ilp1_text_block *best = trefs[i].t;
                uint32_t j = i + 1u;
                ilp1_text_block copy;
                while (j < rn && trefs[j].t->id_high == best->id_high && trefs[j].t->id_low == best->id_low) {
                    if (ilp1__text_rival_wins(best, trefs[j].t)) best = trefs[j].t;
                    j++;
                }
                copy = *best;
                copy.text = (char *)ILP1_MALLOC((size_t)best->text_len + 1u);
                if (!copy.text) { res.text_block_count = out_n; err = ILP1_ERR_NOMEM; goto fail; }
                if (best->text_len > 0) memcpy(copy.text, best->text, (size_t)best->text_len);
                copy.text[best->text_len] = '\0';
                res.text_blocks[out_n++] = copy;
                i = j;
            }
            res.text_block_count = out_n;
        }
        ILP1_FREE(trefs); trefs = NULL;
    }

    /* Merge LAYR vector layers & layer tombstones (zero-overhead when both sides are default single-layer) */
    if (ilp1_page_has_non_default_layers(a) || ilp1_page_has_non_default_layers(b)) {
        size_t n_ltm = (size_t)a->layer_tombstone_count + (size_t)b->layer_tombstone_count;
        size_t n_lyr = (size_t)(a->layer_count > 0u ? a->layer_count : 1u) +
                       (size_t)(b->layer_count > 0u ? b->layer_count : 1u);
        ilp1_layer def_layer;
        char def_name[8] = "Layer 1";
        char def_order[7] = "000000";
        const ilp1_page *srcs[2] = {a, b};
        uint32_t rn = 0, out_n = 0, cap = 0;
        int si;

        ilp1_layer_init(&def_layer);
        def_layer.name = def_name;
        def_layer.name_len = 7u;
        def_layer.order_key = def_order;
        def_layer.order_key_len = 6u;

        if (n_ltm > 0u) {
            uint32_t lt_out = 0;
            res.layer_tombstones = (ilp1_tombstone *)ILP1_MALLOC(n_ltm * sizeof(ilp1_tombstone));
            if (!res.layer_tombstones) { err = ILP1_ERR_NOMEM; goto fail; }
            if (a->layer_tombstone_count) {
                memcpy(res.layer_tombstones, a->layer_tombstones,
                       (size_t)a->layer_tombstone_count * sizeof(ilp1_tombstone));
            }
            if (b->layer_tombstone_count) {
                memcpy(res.layer_tombstones + a->layer_tombstone_count, b->layer_tombstones,
                       (size_t)b->layer_tombstone_count * sizeof(ilp1_tombstone));
            }
            qsort(res.layer_tombstones, n_ltm, sizeof(ilp1_tombstone), ilp1__cmp_tomb);
            for (i = 0; i < (uint32_t)n_ltm; ++i) {
                if (lt_out &&
                    res.layer_tombstones[lt_out - 1u].target_id_high == res.layer_tombstones[i].target_id_high &&
                    res.layer_tombstones[lt_out - 1u].target_id_low == res.layer_tombstones[i].target_id_low) {
                    if (res.layer_tombstones[i].deleted_hlc_ms > res.layer_tombstones[lt_out - 1u].deleted_hlc_ms) {
                        res.layer_tombstones[lt_out - 1u].deleted_hlc_ms = res.layer_tombstones[i].deleted_hlc_ms;
                    }
                } else {
                    res.layer_tombstones[lt_out++] = res.layer_tombstones[i];
                }
            }
            if (lt_out > ILP1_MAX_LAYER_TOMBSTONES) { err = ILP1_ERR_LIMIT_EXCEEDED; goto fail; }
            res.layer_tombstone_count = lt_out;
        }

        lrefs = (ilp1__lref *)ILP1_MALLOC(n_lyr * sizeof(ilp1__lref));
        if (!lrefs) { err = ILP1_ERR_NOMEM; goto fail; }
        for (si = 0; si < 2; ++si) {
            uint32_t cnt = srcs[si]->layer_count;
            if (cnt == 0u) {
                const ilp1_tombstone *tm = ilp1__find_tomb(res.layer_tombstones, res.layer_tombstone_count, 0ull, 0ull);
                if (!tm || tm->deleted_hlc_ms == 0ull) {
                    lrefs[rn].l = &def_layer;
                    lrefs[rn].ord = rn;
                    rn++;
                }
            } else {
                for (i = 0; i < cnt; ++i) {
                    const ilp1_layer *l = &srcs[si]->layers[i];
                    const ilp1_tombstone *tm;
                    if ((l->name_len && !l->name) || (l->order_key_len && !l->order_key)) {
                        err = ILP1_ERR_INVALID_ARG; goto fail;
                    }
                    if (l->name_len > ILP1_MAX_LAYER_NAME_BYTES || l->order_key_len > ILP1_MAX_LAYER_ORDER_KEY_BYTES) {
                        err = ILP1_ERR_LIMIT_EXCEEDED; goto fail;
                    }
                    tm = ilp1__find_tomb(res.layer_tombstones, res.layer_tombstone_count, l->id_high, l->id_low);
                    if (tm && tm->deleted_hlc_ms >= l->created_hlc_ms &&
                        !(l->id_high == 0ull && l->id_low == 0ull && tm->deleted_hlc_ms == 0ull)) {
                        continue;
                    }
                    lrefs[rn].l = l;
                    lrefs[rn].ord = rn;
                    rn++;
                }
            }
        }

        if (rn > 1u) {
            qsort(lrefs, (size_t)rn, sizeof(ilp1__lref), ilp1__cmp_lref);
        }

        /* Compute safe allocation capacity <= ILP1_MAX_LAYERS (no realloc needed) */
        {
            uint32_t distinct_l = 0;
            uint32_t stroke_headroom = (res.stroke_count < ILP1_MAX_LAYERS) ? res.stroke_count : ILP1_MAX_LAYERS;
            for (i = 0; i < rn; ) {
                uint32_t j = i + 1u;
                while (j < rn && lrefs[j].l->id_high == lrefs[i].l->id_high &&
                       lrefs[j].l->id_low == lrefs[i].l->id_low) {
                    j++;
                }
                distinct_l++;
                i = j;
            }
            if (distinct_l > ILP1_MAX_LAYERS) { err = ILP1_ERR_LIMIT_EXCEEDED; goto fail; }
            cap = distinct_l + stroke_headroom + 1u;
            if (cap > ILP1_MAX_LAYERS) cap = ILP1_MAX_LAYERS;
            res.layers = (ilp1_layer *)ILP1_CALLOC((size_t)cap, sizeof(ilp1_layer));
            if (!res.layers) { err = ILP1_ERR_NOMEM; goto fail; }
        }

        for (i = 0; i < rn; ) {
            uint32_t j = i + 1u, k;
            uint64_t max_created = lrefs[i].l->created_hlc_ms;
            const ilp1_layer *props_win = NULL;
            const ilp1_layer *order_win = NULL;
            ilp1_layer *dst;
            while (j < rn && lrefs[j].l->id_high == lrefs[i].l->id_high &&
                   lrefs[j].l->id_low == lrefs[i].l->id_low) {
                if (lrefs[j].l->created_hlc_ms > max_created) max_created = lrefs[j].l->created_hlc_ms;
                j++;
            }
            for (k = i; k < j; ++k) {
                const ilp1_layer *cand = lrefs[k].l;
                if (cand->created_hlc_ms != max_created) continue;
                if (!props_win || ilp1__layer_props_rival_wins(props_win, cand)) props_win = cand;
                if (!order_win || ilp1__layer_order_rival_wins(order_win, cand)) order_win = cand;
            }
            dst = &res.layers[out_n];
            ilp1_layer_init(dst);
            dst->id_high              = props_win->id_high;
            dst->id_low               = props_win->id_low;
            dst->created_hlc_ms       = max_created;
            dst->opacity              = ilp1__norm_opacity(props_win->opacity);
            dst->visible              = props_win->visible;
            dst->locked               = props_win->locked;
            dst->blend_mode           = ilp1__norm_blend(props_win->blend_mode);
            dst->props_updated_hlc_ms = props_win->props_updated_hlc_ms;
            dst->order_updated_hlc_ms = order_win->order_updated_hlc_ms;
            dst->name                 = ilp1__dup_bytes(props_win->name, props_win->name_len);
            dst->name_len             = props_win->name_len;
            dst->order_key            = ilp1__dup_bytes(order_win->order_key, order_win->order_key_len);
            dst->order_key_len        = order_win->order_key_len;
            out_n++;
            res.layer_count = out_n;
            if (!dst->name || !dst->order_key) { err = ILP1_ERR_NOMEM; goto fail; }
            i = j;
        }

        ILP1_FREE(lrefs); lrefs = NULL;

        /* Rescue any layer still referenced by a surviving stroke (deterministic order) */
        for (i = 0; i < res.stroke_count; ++i) {
            uint64_t lhi = res.strokes[i].layer_id_high;
            uint64_t llo = res.strokes[i].layer_id_low;
            if (!ilp1__has_layer_id(res.layers, out_n, lhi, llo)) {
                ilp1_layer *dst;
                char nbuf[32], obuf[16];
                if (out_n >= cap) { err = ILP1_ERR_LIMIT_EXCEEDED; goto fail; }
                dst = &res.layers[out_n];
                ilp1_layer_init(dst);
                dst->id_high = lhi;
                dst->id_low  = llo;
                if (lhi == 0ull && llo == 0ull) {
                    dst->name          = ilp1__dup_bytes("Layer 1", 7u);
                    dst->name_len      = 7u;
                    dst->order_key     = ilp1__dup_bytes("000000", 6u);
                    dst->order_key_len = 6u;
                } else {
                    int nlen = snprintf(nbuf, sizeof(nbuf), "Layer %u", (unsigned)(out_n + 1u));
                    int olen = snprintf(obuf, sizeof(obuf), "%06u", (unsigned)(out_n * 100u));
                    dst->name          = ilp1__dup_bytes(nbuf, (uint32_t)(nlen > 0 ? nlen : 0));
                    dst->name_len      = (uint32_t)(nlen > 0 ? nlen : 0);
                    dst->order_key     = ilp1__dup_bytes(obuf, (uint32_t)(olen > 0 ? olen : 0));
                    dst->order_key_len = (uint32_t)(olen > 0 ? olen : 0);
                }
                out_n++;
                res.layer_count = out_n;
                if (!dst->name || !dst->order_key) { err = ILP1_ERR_NOMEM; goto fail; }
            }
        }

        if (out_n == 0u) {
            ilp1_layer *dst = &res.layers[0];
            ilp1_layer_init(dst);
            dst->name          = ilp1__dup_bytes("Layer 1", 7u);
            dst->name_len      = 7u;
            dst->order_key     = ilp1__dup_bytes("000000", 6u);
            dst->order_key_len = 6u;
            out_n = 1u;
            res.layer_count = 1u;
            if (!dst->name || !dst->order_key) { err = ILP1_ERR_NOMEM; goto fail; }
        }

        if (out_n > 1u) {
            qsort(res.layers, (size_t)out_n, sizeof(ilp1_layer), ilp1__cmp_layer_val);
        }
    }

    if (out_merged == a || out_merged == b) ilp1_page_free(out_merged);
    *out_merged = res;
    return ILP1_OK;
fail:
    ILP1_FREE(srefs);
    ILP1_FREE(trefs);
    ILP1_FREE(lrefs);
    ilp1_page_free(&res);
    return err;
}

#endif /* ILP1_IMPLEMENTATION */
