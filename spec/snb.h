/*
 * snb.h — Single-header pure C99 manifest parser, serializer, validator & CRDT merger
 *         for the open Silex Notebook (*.snb/notebook.json) format.
 *
 * License: CC0 1.0 Universal (Public Domain) — free to copy, embed, modify, and use
 *          in any open-source or commercial application with zero restrictions.
 * Format:  https://github.com/keithxc/silexnib/blob/main/spec/FORMAT.md
 *
 * Usage (stb single-header style):
 *   In ONE .c/.cpp file:      #define SNB_IMPLEMENTATION
 *                             #include "snb.h"
 *   In all other files:       #include "snb.h"
 */

#ifndef SNB_H
#define SNB_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifdef SNB_STATIC
#define SNB_API static
#else
#define SNB_API extern
#endif

#define SNB_VERSION       1u
#define SNB_MAX_PAGES     16384u
#define SNB_MAX_DELETED   65536u
#define SNB_MAX_JSON_SIZE (16u * 1024u * 1024u)

typedef enum snb_status {
    SNB_OK = 0,
    SNB_ERR_INVALID_ARG = -1,
    SNB_ERR_PARSE = -2,
    SNB_ERR_UNSUPPORTED_VERSION = -3,
    SNB_ERR_UNSAFE_PATH = -4,
    SNB_ERR_LIMIT_EXCEEDED = -5,
    SNB_ERR_NOMEM = -6
} snb_status;

typedef struct snb_page_ref {
    char    *id;
    char    *file;
    char    *order_key;
    uint64_t created_hlc_ms;
    uint64_t order_updated_hlc_ms;
} snb_page_ref;

typedef struct snb_deleted_page {
    char    *id;
    uint64_t deleted_hlc_ms;
} snb_deleted_page;

typedef enum snb_paper_preset {
    SNB_PRESET_A5          = 0, /* 420 x 595 pt (148 x 210 mm, physical planner default) */
    SNB_PRESET_B5          = 1, /* 499 x 709 pt (176 x 250 mm) */
    SNB_PRESET_A4          = 2, /* 595 x 842 pt (210 x 297 mm) */
    SNB_PRESET_IPAD_3X4    = 3, /* 768 x 1024 pt (3:4 full-screen) */
    SNB_PRESET_SQUARE_1X1  = 4, /* 768 x 768 pt (1:1 Gallery square canvas) */
    SNB_PRESET_CANVAS_4X3  = 5, /* 1024 x 768 pt (4:3 Gallery landscape canvas) */
    SNB_PRESET_CANVAS_16X9 = 6  /* 1280 x 720 pt (16:9 Gallery widescreen canvas) */
} snb_paper_preset;

typedef struct snb_manifest {
    uint32_t          version;
    char             *id;
    char             *title;
    char             *cover_color;
    char             *default_preset;      /* "A5", "B5", "A4", "iPad3x4", "Square1x1", "Canvas4x3", "Canvas16x9" */
    bool              default_landscape;
    char             *default_paper_style; /* "grid", "ruled", "dotted", "blank" */
    uint32_t          default_bg_argb;
    uint64_t          updated_hlc_ms;
    snb_page_ref     *pages;
    uint32_t          page_count;
    snb_deleted_page *deleted_pages;
    uint32_t          deleted_count;
} snb_manifest;

SNB_API const char      *snb_preset_name(snb_paper_preset preset);
SNB_API snb_paper_preset snb_parse_preset(const char *name);
SNB_API bool             snb_preset_dimensions_pt(snb_paper_preset preset, bool landscape,
                                                  float *out_width_pt, float *out_height_pt);
SNB_API bool       snb_is_safe_page_rel_file(const char *rel_file);
SNB_API void       snb_manifest_init(snb_manifest *m);
SNB_API void       snb_manifest_free(snb_manifest *m);
SNB_API void       snb_free(void *ptr);
SNB_API snb_status snb_manifest_parse_json(const char *json, size_t len, snb_manifest *out);
SNB_API snb_status snb_manifest_to_json(const snb_manifest *m, char **out_json, size_t *out_len);
SNB_API snb_status snb_manifest_merge(const snb_manifest *a, const snb_manifest *b, snb_manifest *out_merged);

#ifdef __cplusplus
}
#endif
#endif /* SNB_H */

#ifdef SNB_IMPLEMENTATION

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef SNB_MALLOC
#define SNB_MALLOC(sz)    malloc(sz)
#endif
#ifndef SNB_CALLOC
#define SNB_CALLOC(n, sz) calloc((n), (sz))
#endif
#ifndef SNB_REALLOC
#define SNB_REALLOC(p, s) realloc((p), (s))
#endif
#ifndef SNB_FREE
#define SNB_FREE(ptr)     free(ptr)
#endif

static char *snb__strdup_n(const char *s, size_t n) {
    char *out = (char *)SNB_MALLOC(n + 1u);
    if (!out) return NULL;
    if (n > 0 && s) memcpy(out, s, n);
    out[n] = '\0';
    return out;
}

static char *snb__strdup(const char *s) {
    return snb__strdup_n(s ? s : "", s ? strlen(s) : 0u);
}

static int snb__stricmp_ascii(const char *a, const char *b) {
    while (*a && *b) {
        int ca = tolower((unsigned char)*a++);
        int cb = tolower((unsigned char)*b++);
        if (ca != cb) return ca - cb;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

SNB_API const char *snb_preset_name(snb_paper_preset preset) {
    switch (preset) {
        case SNB_PRESET_A5:          return "A5";
        case SNB_PRESET_B5:          return "B5";
        case SNB_PRESET_A4:          return "A4";
        case SNB_PRESET_IPAD_3X4:    return "iPad3x4";
        case SNB_PRESET_SQUARE_1X1:  return "Square1x1";
        case SNB_PRESET_CANVAS_4X3:  return "Canvas4x3";
        case SNB_PRESET_CANVAS_16X9: return "Canvas16x9";
    }
    return "A5";
}

SNB_API snb_paper_preset snb_parse_preset(const char *name) {
    if (!name) return SNB_PRESET_A5;
    if (snb__stricmp_ascii(name, "b5") == 0) return SNB_PRESET_B5;
    if (snb__stricmp_ascii(name, "a4") == 0) return SNB_PRESET_A4;
    if (snb__stricmp_ascii(name, "ipad3x4") == 0 || snb__stricmp_ascii(name, "ipad") == 0) return SNB_PRESET_IPAD_3X4;
    if (snb__stricmp_ascii(name, "square1x1") == 0 || strcmp(name, "1:1") == 0 ||
        snb__stricmp_ascii(name, "square") == 0) return SNB_PRESET_SQUARE_1X1;
    if (snb__stricmp_ascii(name, "canvas4x3") == 0 || strcmp(name, "4:3") == 0) return SNB_PRESET_CANVAS_4X3;
    if (snb__stricmp_ascii(name, "canvas16x9") == 0 || strcmp(name, "16:9") == 0) return SNB_PRESET_CANVAS_16X9;
    return SNB_PRESET_A5;
}

SNB_API bool snb_preset_dimensions_pt(snb_paper_preset preset, bool landscape,
                                      float *out_width_pt, float *out_height_pt) {
    float w = 420.0f, h = 595.0f;
    bool ok = true;
    switch (preset) {
        case SNB_PRESET_A5:          w = 420.0f; h = 595.0f; break;
        case SNB_PRESET_B5:          w = 499.0f; h = 709.0f; break;
        case SNB_PRESET_A4:          w = 595.0f; h = 842.0f; break;
        case SNB_PRESET_IPAD_3X4:    w = 768.0f; h = 1024.0f; break;
        case SNB_PRESET_SQUARE_1X1:
            if (out_width_pt)  *out_width_pt  = 768.0f;
            if (out_height_pt) *out_height_pt = 768.0f;
            return true;
        case SNB_PRESET_CANVAS_4X3:
            /* Landscape by default (1024x768); setting landscape=true rotates to 768x1024 */
            if (out_width_pt)  *out_width_pt  = landscape ? 768.0f : 1024.0f;
            if (out_height_pt) *out_height_pt = landscape ? 1024.0f : 768.0f;
            return true;
        case SNB_PRESET_CANVAS_16X9:
            /* Widescreen by default (1280x720); setting landscape=true rotates to 720x1280 */
            if (out_width_pt)  *out_width_pt  = landscape ? 720.0f : 1280.0f;
            if (out_height_pt) *out_height_pt = landscape ? 1280.0f : 720.0f;
            return true;
        default:
            ok = false;
            break;
    }
    if (out_width_pt)  *out_width_pt  = landscape ? h : w;
    if (out_height_pt) *out_height_pt = landscape ? w : h;
    return ok;
}

SNB_API bool snb_is_safe_page_rel_file(const char *rel_file) {
    size_t len, i;
    const char *name;
    if (!rel_file) return false;
    len = strlen(rel_file);
    if (len <= 10u || strncmp(rel_file, "pages/", 6u) != 0) return false;
    name = rel_file + 6u;
    if (name[0] == '\0' || strcmp(name, ".") == 0 || strcmp(name, "..") == 0) return false;
    if (strstr(name, "..") != NULL) return false;
    for (i = 0; name[i] != '\0'; ++i) {
        unsigned char c = (unsigned char)name[i];
        if (c == '/' || c == '\\' || c < 0x20u || c == 0x7Fu) return false;
    }
    return snb__stricmp_ascii(rel_file + len - 4u, ".ilp") == 0;
}

SNB_API void snb_manifest_init(snb_manifest *m) {
    if (!m) return;
    memset(m, 0, sizeof(*m));
    m->version = SNB_VERSION;
    m->id = snb__strdup("");
    m->title = snb__strdup("Notebook");
    m->cover_color = snb__strdup("#8C6F52");
    m->default_preset = snb__strdup("A5");
    m->default_landscape = false;
    m->default_paper_style = snb__strdup("grid");
    m->default_bg_argb = 0xFFFAF8F3u;
}

SNB_API void snb_manifest_free(snb_manifest *m) {
    uint32_t i;
    if (!m) return;
    SNB_FREE(m->id);
    SNB_FREE(m->title);
    SNB_FREE(m->cover_color);
    SNB_FREE(m->default_preset);
    SNB_FREE(m->default_paper_style);
    if (m->pages) {
        for (i = 0; i < m->page_count; ++i) {
            SNB_FREE(m->pages[i].id);
            SNB_FREE(m->pages[i].file);
            SNB_FREE(m->pages[i].order_key);
        }
        SNB_FREE(m->pages);
    }
    if (m->deleted_pages) {
        for (i = 0; i < m->deleted_count; ++i) SNB_FREE(m->deleted_pages[i].id);
        SNB_FREE(m->deleted_pages);
    }
    memset(m, 0, sizeof(*m));
}

SNB_API void snb_free(void *ptr) { SNB_FREE(ptr); }

/* --- Minimal strict UTF-8 JSON parser tailored for notebook.json --- */
typedef struct snb__jp {
    const char *src;
    size_t      len;
    size_t      pos;
    int         depth;
} snb__jp;

static void snb__skip_ws(snb__jp *p) {
    while (p->pos < p->len) {
        char c = p->src[p->pos];
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n') p->pos++;
        else break;
    }
}

static bool snb__consume(snb__jp *p, char ch) {
    snb__skip_ws(p);
    if (p->pos < p->len && p->src[p->pos] == ch) { p->pos++; return true; }
    return false;
}

static int snb__hex_val(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return 10 + (c - 'a');
    if (c >= 'A' && c <= 'F') return 10 + (c - 'A');
    return -1;
}

static bool snb__append_utf8(char **buf, size_t *len, size_t *cap, uint32_t cp) {
    uint8_t tmp[4];
    size_t n = 0;
    if (cp <= 0x7Fu) { tmp[0] = (uint8_t)cp; n = 1; }
    else if (cp <= 0x7FFu) { tmp[0] = (uint8_t)(0xC0u | (cp >> 6)); tmp[1] = (uint8_t)(0x80u | (cp & 0x3Fu)); n = 2; }
    else if (cp <= 0xFFFFu) {
        tmp[0] = (uint8_t)(0xE0u | (cp >> 12));
        tmp[1] = (uint8_t)(0x80u | ((cp >> 6) & 0x3Fu));
        tmp[2] = (uint8_t)(0x80u | (cp & 0x3Fu));
        n = 3;
    } else if (cp <= 0x10FFFFu) {
        tmp[0] = (uint8_t)(0xF0u | (cp >> 18));
        tmp[1] = (uint8_t)(0x80u | ((cp >> 12) & 0x3Fu));
        tmp[2] = (uint8_t)(0x80u | ((cp >> 6) & 0x3Fu));
        tmp[3] = (uint8_t)(0x80u | (cp & 0x3Fu));
        n = 4;
    } else return false;
    if (*len + n + 1u > *cap) {
        size_t next = (*cap == 0u) ? 64u : (*cap * 2u);
        char *nb;
        while (next < *len + n + 1u) next *= 2u;
        nb = (char *)SNB_REALLOC(*buf, next);
        if (!nb) return false;
        *buf = nb;
        *cap = next;
    }
    memcpy(*buf + *len, tmp, n);
    *len += n;
    (*buf)[*len] = '\0';
    return true;
}

static bool snb__parse_hex4(snb__jp *p, uint32_t *out) {
    uint32_t v = 0;
    int i;
    if (p->pos + 4u > p->len) return false;
    for (i = 0; i < 4; ++i) {
        int d = snb__hex_val(p->src[p->pos + (size_t)i]);
        if (d < 0) return false;
        v = (v << 4) | (uint32_t)d;
    }
    p->pos += 4u;
    *out = v;
    return true;
}

static char *snb__parse_string(snb__jp *p) {
    char *buf = NULL;
    size_t len = 0, cap = 0;
    snb__skip_ws(p);
    if (p->pos >= p->len || p->src[p->pos] != '"') return NULL;
    p->pos++;
    buf = snb__strdup("");
    if (!buf) return NULL;
    cap = 1u;
    while (p->pos < p->len) {
        unsigned char c = (unsigned char)p->src[p->pos++];
        if (c == '"') return buf;
        if (c < 0x20u) { SNB_FREE(buf); return NULL; }
        if (c == '\\') {
            char esc;
            if (p->pos >= p->len) { SNB_FREE(buf); return NULL; }
            esc = p->src[p->pos++];
            switch (esc) {
                case '"': case '\\': case '/':
                    if (!snb__append_utf8(&buf, &len, &cap, (uint32_t)(unsigned char)esc)) { SNB_FREE(buf); return NULL; }
                    break;
                case 'b': if (!snb__append_utf8(&buf, &len, &cap, '\b')) { SNB_FREE(buf); return NULL; } break;
                case 'f': if (!snb__append_utf8(&buf, &len, &cap, '\f')) { SNB_FREE(buf); return NULL; } break;
                case 'n': if (!snb__append_utf8(&buf, &len, &cap, '\n')) { SNB_FREE(buf); return NULL; } break;
                case 'r': if (!snb__append_utf8(&buf, &len, &cap, '\r')) { SNB_FREE(buf); return NULL; } break;
                case 't': if (!snb__append_utf8(&buf, &len, &cap, '\t')) { SNB_FREE(buf); return NULL; } break;
                case 'u': {
                    uint32_t hi = 0;
                    if (!snb__parse_hex4(p, &hi)) { SNB_FREE(buf); return NULL; }
                    if (hi >= 0xD800u && hi <= 0xDBFFu) {
                        uint32_t lo = 0;
                        if (p->pos + 6u > p->len || p->src[p->pos] != '\\' || p->src[p->pos + 1u] != 'u') {
                            SNB_FREE(buf); return NULL;
                        }
                        p->pos += 2u;
                        if (!snb__parse_hex4(p, &lo) || lo < 0xDC00u || lo > 0xDFFFu) { SNB_FREE(buf); return NULL; }
                        hi = 0x10000u + (((hi - 0xD800u) << 10) | (lo - 0xDC00u));
                    } else if (hi >= 0xDC00u && hi <= 0xDFFFu) {
                        SNB_FREE(buf); return NULL;
                    }
                    if (!snb__append_utf8(&buf, &len, &cap, hi)) { SNB_FREE(buf); return NULL; }
                    break;
                }
                default: SNB_FREE(buf); return NULL;
            }
        } else {
            if (len + 2u > cap) {
                size_t next = (cap < 32u) ? 64u : (cap * 2u);
                char *nb = (char *)SNB_REALLOC(buf, next);
                if (!nb) { SNB_FREE(buf); return NULL; }
                buf = nb; cap = next;
            }
            buf[len++] = (char)c;
            buf[len] = '\0';
        }
    }
    SNB_FREE(buf);
    return NULL;
}

static bool snb__parse_u64(snb__jp *p, uint64_t *out) {
    uint64_t v = 0;
    size_t start;
    snb__skip_ws(p);
    start = p->pos;
    while (p->pos < p->len && isdigit((unsigned char)p->src[p->pos])) {
        uint64_t d = (uint64_t)(p->src[p->pos] - '0');
        if (v > (UINT64_MAX - d) / 10ull) return false;
        v = v * 10ull + d;
        p->pos++;
    }
    if (p->pos == start) return false;
    *out = v;
    return true;
}

static bool snb__parse_bool(snb__jp *p, bool *out) {
    snb__skip_ws(p);
    if (p->pos + 4u <= p->len && strncmp(p->src + p->pos, "true", 4u) == 0) { p->pos += 4u; *out = true; return true; }
    if (p->pos + 5u <= p->len && strncmp(p->src + p->pos, "false", 5u) == 0) { p->pos += 5u; *out = false; return true; }
    return false;
}

static bool snb__skip_value(snb__jp *p) {
    snb__skip_ws(p);
    if (p->pos >= p->len || p->depth > 32) return false;
    switch (p->src[p->pos]) {
        case '"': { char *s = snb__parse_string(p); if (!s) return false; SNB_FREE(s); return true; }
        case '{': {
            p->pos++; p->depth++;
            if (snb__consume(p, '}')) { p->depth--; return true; }
            for (;;) {
                char *k = snb__parse_string(p);
                if (!k) return false;
                SNB_FREE(k);
                if (!snb__consume(p, ':') || !snb__skip_value(p)) return false;
                if (snb__consume(p, '}')) { p->depth--; return true; }
                if (!snb__consume(p, ',')) return false;
            }
        }
        case '[': {
            p->pos++; p->depth++;
            if (snb__consume(p, ']')) { p->depth--; return true; }
            for (;;) {
                if (!snb__skip_value(p)) return false;
                if (snb__consume(p, ']')) { p->depth--; return true; }
                if (!snb__consume(p, ',')) return false;
            }
        }
        case 't': if (p->pos + 4u <= p->len && strncmp(p->src + p->pos, "true", 4u) == 0) { p->pos += 4u; return true; } return false;
        case 'f': if (p->pos + 5u <= p->len && strncmp(p->src + p->pos, "false", 5u) == 0) { p->pos += 5u; return true; } return false;
        case 'n': if (p->pos + 4u <= p->len && strncmp(p->src + p->pos, "null", 4u) == 0) { p->pos += 4u; return true; } return false;
        default: {
            size_t start = p->pos;
            if (p->src[p->pos] == '-') p->pos++;
            while (p->pos < p->len && (isdigit((unsigned char)p->src[p->pos]) || p->src[p->pos] == '.' ||
                                       p->src[p->pos] == 'e' || p->src[p->pos] == 'E' ||
                                       p->src[p->pos] == '+' || p->src[p->pos] == '-')) p->pos++;
            return p->pos > start;
        }
    }
}

static bool snb__parse_hex_argb(const char *s, uint32_t *out) {
    uint32_t v = 0;
    size_t i = 0;
    if (!s) return false;
    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) s += 2;
    else if (s[0] == '#') s += 1;
    if (s[0] == '\0') return false;
    for (; s[i] != '\0' && i < 8u; ++i) {
        int d = snb__hex_val(s[i]);
        if (d < 0) return false;
        v = (v << 4) | (uint32_t)d;
    }
    if (s[i] != '\0') return false;
    *out = v;
    return true;
}

static snb_status snb__parse_pages_array(snb__jp *p, snb_manifest *m) {
    uint32_t cap = 0;
    if (!snb__consume(p, '[')) return SNB_ERR_PARSE;
    if (snb__consume(p, ']')) return SNB_OK;
    for (;;) {
        snb_page_ref pr;
        memset(&pr, 0, sizeof(pr));
        if (m->page_count >= SNB_MAX_PAGES) return SNB_ERR_LIMIT_EXCEEDED;
        if (!snb__consume(p, '{')) return SNB_ERR_PARSE;
        if (!snb__consume(p, '}')) {
            for (;;) {
                char *k = snb__parse_string(p);
                if (!k) goto bad_page;
                if (!snb__consume(p, ':')) { SNB_FREE(k); goto bad_page; }
                if (strcmp(k, "id") == 0) { SNB_FREE(pr.id); pr.id = snb__parse_string(p); if (!pr.id) { SNB_FREE(k); goto bad_page; } }
                else if (strcmp(k, "file") == 0) { SNB_FREE(pr.file); pr.file = snb__parse_string(p); if (!pr.file) { SNB_FREE(k); goto bad_page; } }
                else if (strcmp(k, "orderKey") == 0) { SNB_FREE(pr.order_key); pr.order_key = snb__parse_string(p); if (!pr.order_key) { SNB_FREE(k); goto bad_page; } }
                else if (strcmp(k, "createdHlcMs") == 0) { if (!snb__parse_u64(p, &pr.created_hlc_ms)) { SNB_FREE(k); goto bad_page; } }
                else if (strcmp(k, "orderUpdatedHlcMs") == 0) { if (!snb__parse_u64(p, &pr.order_updated_hlc_ms)) { SNB_FREE(k); goto bad_page; } }
                else if (!snb__skip_value(p)) { SNB_FREE(k); goto bad_page; }
                SNB_FREE(k);
                if (snb__consume(p, '}')) break;
                if (!snb__consume(p, ',')) goto bad_page;
            }
        }
        if (!pr.id || pr.id[0] == '\0') goto bad_page;
        if (!pr.file || pr.file[0] == '\0') {
            size_t flen = strlen(pr.id) + 11u;
            SNB_FREE(pr.file);
            pr.file = (char *)SNB_MALLOC(flen);
            if (!pr.file) { SNB_FREE(pr.id); SNB_FREE(pr.order_key); return SNB_ERR_NOMEM; }
            snprintf(pr.file, flen, "pages/%s.ilp", pr.id);
        }
        if (!snb_is_safe_page_rel_file(pr.file)) {
            SNB_FREE(pr.id); SNB_FREE(pr.file); SNB_FREE(pr.order_key);
            return SNB_ERR_UNSAFE_PATH;
        }
        if (!pr.order_key) pr.order_key = snb__strdup("");
        if (!pr.order_key) { SNB_FREE(pr.id); SNB_FREE(pr.file); return SNB_ERR_NOMEM; }
        if (m->page_count == cap) {
            uint32_t next = (cap == 0u) ? 8u : (cap * 2u);
            snb_page_ref *arr = (snb_page_ref *)SNB_REALLOC(m->pages, (size_t)next * sizeof(snb_page_ref));
            if (!arr) { SNB_FREE(pr.id); SNB_FREE(pr.file); SNB_FREE(pr.order_key); return SNB_ERR_NOMEM; }
            m->pages = arr; cap = next;
        }
        m->pages[m->page_count++] = pr;
        if (snb__consume(p, ']')) return SNB_OK;
        if (!snb__consume(p, ',')) return SNB_ERR_PARSE;
        continue;
    bad_page:
        SNB_FREE(pr.id); SNB_FREE(pr.file); SNB_FREE(pr.order_key);
        return SNB_ERR_PARSE;
    }
}

static snb_status snb__parse_deleted_array(snb__jp *p, snb_manifest *m) {
    uint32_t cap = 0;
    if (!snb__consume(p, '[')) return SNB_ERR_PARSE;
    if (snb__consume(p, ']')) return SNB_OK;
    for (;;) {
        snb_deleted_page dp;
        memset(&dp, 0, sizeof(dp));
        if (m->deleted_count >= SNB_MAX_DELETED) return SNB_ERR_LIMIT_EXCEEDED;
        if (!snb__consume(p, '{')) return SNB_ERR_PARSE;
        if (!snb__consume(p, '}')) {
            for (;;) {
                char *k = snb__parse_string(p);
                if (!k) { SNB_FREE(dp.id); return SNB_ERR_PARSE; }
                if (!snb__consume(p, ':')) { SNB_FREE(k); SNB_FREE(dp.id); return SNB_ERR_PARSE; }
                if (strcmp(k, "id") == 0) { SNB_FREE(dp.id); dp.id = snb__parse_string(p); if (!dp.id) { SNB_FREE(k); return SNB_ERR_PARSE; } }
                else if (strcmp(k, "deletedHlcMs") == 0) { if (!snb__parse_u64(p, &dp.deleted_hlc_ms)) { SNB_FREE(k); SNB_FREE(dp.id); return SNB_ERR_PARSE; } }
                else if (!snb__skip_value(p)) { SNB_FREE(k); SNB_FREE(dp.id); return SNB_ERR_PARSE; }
                SNB_FREE(k);
                if (snb__consume(p, '}')) break;
                if (!snb__consume(p, ',')) { SNB_FREE(dp.id); return SNB_ERR_PARSE; }
            }
        }
        if (dp.id && dp.id[0] != '\0') {
            if (m->deleted_count == cap) {
                uint32_t next = (cap == 0u) ? 8u : (cap * 2u);
                snb_deleted_page *arr = (snb_deleted_page *)SNB_REALLOC(m->deleted_pages, (size_t)next * sizeof(snb_deleted_page));
                if (!arr) { SNB_FREE(dp.id); return SNB_ERR_NOMEM; }
                m->deleted_pages = arr; cap = next;
            }
            m->deleted_pages[m->deleted_count++] = dp;
        } else {
            SNB_FREE(dp.id);
        }
        if (snb__consume(p, ']')) return SNB_OK;
        if (!snb__consume(p, ',')) return SNB_ERR_PARSE;
    }
}

SNB_API snb_status snb_manifest_parse_json(const char *json, size_t len, snb_manifest *out) {
    snb__jp jp;
    snb_manifest tmp;
    snb_status st = SNB_OK;
    bool has_format = false;

    if (!json || !out) return SNB_ERR_INVALID_ARG;
    if (len == 0u || len > SNB_MAX_JSON_SIZE) return SNB_ERR_LIMIT_EXCEEDED;
    jp.src = json; jp.len = len; jp.pos = 0u; jp.depth = 0;
    snb_manifest_init(&tmp);

    if (!snb__consume(&jp, '{')) { st = SNB_ERR_PARSE; goto fail; }
    if (!snb__consume(&jp, '}')) {
        for (;;) {
            char *k = snb__parse_string(&jp);
            if (!k) { st = SNB_ERR_PARSE; goto fail; }
            if (!snb__consume(&jp, ':')) { SNB_FREE(k); st = SNB_ERR_PARSE; goto fail; }
            if (strcmp(k, "format") == 0) {
                char *v = snb__parse_string(&jp);
                if (!v || strcmp(v, "silex-notebook") != 0) { SNB_FREE(v); SNB_FREE(k); st = SNB_ERR_PARSE; goto fail; }
                has_format = true;
                SNB_FREE(v);
            } else if (strcmp(k, "version") == 0) {
                uint64_t ver = 0;
                if (!snb__parse_u64(&jp, &ver)) { SNB_FREE(k); st = SNB_ERR_PARSE; goto fail; }
                if (ver != SNB_VERSION) { SNB_FREE(k); st = SNB_ERR_UNSUPPORTED_VERSION; goto fail; }
                tmp.version = (uint32_t)ver;
            } else if (strcmp(k, "id") == 0) {
                char *v = snb__parse_string(&jp); if (!v) { SNB_FREE(k); st = SNB_ERR_PARSE; goto fail; }
                SNB_FREE(tmp.id); tmp.id = v;
            } else if (strcmp(k, "title") == 0) {
                char *v = snb__parse_string(&jp); if (!v) { SNB_FREE(k); st = SNB_ERR_PARSE; goto fail; }
                SNB_FREE(tmp.title); tmp.title = v;
            } else if (strcmp(k, "coverColor") == 0) {
                char *v = snb__parse_string(&jp); if (!v) { SNB_FREE(k); st = SNB_ERR_PARSE; goto fail; }
                SNB_FREE(tmp.cover_color); tmp.cover_color = v;
            } else if (strcmp(k, "defaultPreset") == 0) {
                char *v = snb__parse_string(&jp); if (!v) { SNB_FREE(k); st = SNB_ERR_PARSE; goto fail; }
                SNB_FREE(tmp.default_preset); tmp.default_preset = v;
            } else if (strcmp(k, "defaultLandscape") == 0) {
                if (!snb__parse_bool(&jp, &tmp.default_landscape)) { SNB_FREE(k); st = SNB_ERR_PARSE; goto fail; }
            } else if (strcmp(k, "defaultPaperStyle") == 0) {
                char *v = snb__parse_string(&jp); if (!v) { SNB_FREE(k); st = SNB_ERR_PARSE; goto fail; }
                SNB_FREE(tmp.default_paper_style); tmp.default_paper_style = v;
            } else if (strcmp(k, "defaultBgArgb") == 0) {
                snb__skip_ws(&jp);
                if (jp.pos < jp.len && jp.src[jp.pos] == '"') {
                    char *v = snb__parse_string(&jp);
                    uint32_t c = 0;
                    if (!v || !snb__parse_hex_argb(v, &c)) { SNB_FREE(v); SNB_FREE(k); st = SNB_ERR_PARSE; goto fail; }
                    tmp.default_bg_argb = c;
                    SNB_FREE(v);
                } else {
                    uint64_t n = 0;
                    if (!snb__parse_u64(&jp, &n) || n > 0xFFFFFFFFull) { SNB_FREE(k); st = SNB_ERR_PARSE; goto fail; }
                    tmp.default_bg_argb = (uint32_t)n;
                }
            } else if (strcmp(k, "updatedHlcMs") == 0) {
                if (!snb__parse_u64(&jp, &tmp.updated_hlc_ms)) { SNB_FREE(k); st = SNB_ERR_PARSE; goto fail; }
            } else if (strcmp(k, "pages") == 0) {
                st = snb__parse_pages_array(&jp, &tmp);
                if (st != SNB_OK) { SNB_FREE(k); goto fail; }
            } else if (strcmp(k, "deletedPages") == 0) {
                st = snb__parse_deleted_array(&jp, &tmp);
                if (st != SNB_OK) { SNB_FREE(k); goto fail; }
            } else if (!snb__skip_value(&jp)) {
                SNB_FREE(k); st = SNB_ERR_PARSE; goto fail;
            }
            SNB_FREE(k);
            if (snb__consume(&jp, '}')) break;
            if (!snb__consume(&jp, ',')) { st = SNB_ERR_PARSE; goto fail; }
        }
    }
    snb__skip_ws(&jp);
    if (jp.pos != jp.len || !has_format) { st = SNB_ERR_PARSE; goto fail; }
    *out = tmp;
    return SNB_OK;
fail:
    snb_manifest_free(&tmp);
    return st;
}

typedef struct snb__sbuf { char *data; size_t len, cap; } snb__sbuf;

static bool snb__sb_put(snb__sbuf *sb, const char *s, size_t n) {
    if (sb->len + n + 1u > sb->cap) {
        size_t next = (sb->cap == 0u) ? 256u : (sb->cap * 2u);
        char *nb;
        while (next < sb->len + n + 1u) next *= 2u;
        nb = (char *)SNB_REALLOC(sb->data, next);
        if (!nb) return false;
        sb->data = nb; sb->cap = next;
    }
    if (n > 0u) memcpy(sb->data + sb->len, s, n);
    sb->len += n;
    sb->data[sb->len] = '\0';
    return true;
}

static bool snb__sb_str(snb__sbuf *sb, const char *s) { return snb__sb_put(sb, s, strlen(s)); }

static bool snb__sb_json_str(snb__sbuf *sb, const char *s) {
    const unsigned char *p = (const unsigned char *)(s ? s : "");
    if (!snb__sb_put(sb, "\"", 1u)) return false;
    while (*p) {
        unsigned char c = *p++;
        if (c == '"') { if (!snb__sb_put(sb, "\\\"", 2u)) return false; }
        else if (c == '\\') { if (!snb__sb_put(sb, "\\\\", 2u)) return false; }
        else if (c == '\b') { if (!snb__sb_put(sb, "\\b", 2u)) return false; }
        else if (c == '\f') { if (!snb__sb_put(sb, "\\f", 2u)) return false; }
        else if (c == '\n') { if (!snb__sb_put(sb, "\\n", 2u)) return false; }
        else if (c == '\r') { if (!snb__sb_put(sb, "\\r", 2u)) return false; }
        else if (c == '\t') { if (!snb__sb_put(sb, "\\t", 2u)) return false; }
        else if (c < 0x20u) {
            char esc[8];
            snprintf(esc, sizeof(esc), "\\u%04x", (unsigned)c);
            if (!snb__sb_put(sb, esc, 6u)) return false;
        } else {
            char ch = (char)c;
            if (!snb__sb_put(sb, &ch, 1u)) return false;
        }
    }
    return snb__sb_put(sb, "\"", 1u);
}

SNB_API snb_status snb_manifest_to_json(const snb_manifest *m, char **out_json, size_t *out_len) {
    snb__sbuf sb;
    char num[256];
    uint32_t i;
    if (!m || !out_json || !out_len) return SNB_ERR_INVALID_ARG;
    *out_json = NULL; *out_len = 0u;
    memset(&sb, 0, sizeof(sb));

    if (!snb__sb_str(&sb, "{\n  \"format\": \"silex-notebook\",\n  \"version\": 1,\n  \"id\": ") ||
        !snb__sb_json_str(&sb, m->id) ||
        !snb__sb_str(&sb, ",\n  \"title\": ") || !snb__sb_json_str(&sb, m->title) ||
        !snb__sb_str(&sb, ",\n  \"coverColor\": ") || !snb__sb_json_str(&sb, m->cover_color ? m->cover_color : "#8C6F52") ||
        !snb__sb_str(&sb, ",\n  \"defaultPreset\": ") || !snb__sb_json_str(&sb, m->default_preset ? m->default_preset : "A5") ||
        !snb__sb_str(&sb, ",\n  \"defaultLandscape\": ") || !snb__sb_str(&sb, m->default_landscape ? "true" : "false") ||
        !snb__sb_str(&sb, ",\n  \"defaultPaperStyle\": ") || !snb__sb_json_str(&sb, m->default_paper_style ? m->default_paper_style : "grid")) {
        goto oom;
    }
    snprintf(num, sizeof(num), ",\n  \"defaultBgArgb\": \"0x%08X\",\n  \"updatedHlcMs\": %llu,\n  \"pages\": [",
             (unsigned)m->default_bg_argb, (unsigned long long)m->updated_hlc_ms);
    if (!snb__sb_str(&sb, num)) goto oom;

    for (i = 0; i < m->page_count; ++i) {
        const snb_page_ref *pr = &m->pages[i];
        if (!snb__sb_str(&sb, i == 0 ? "\n    {\n      \"id\": " : ",\n    {\n      \"id\": ") ||
            !snb__sb_json_str(&sb, pr->id) ||
            !snb__sb_str(&sb, ",\n      \"file\": ") || !snb__sb_json_str(&sb, pr->file) ||
            !snb__sb_str(&sb, ",\n      \"orderKey\": ") || !snb__sb_json_str(&sb, pr->order_key ? pr->order_key : "")) {
            goto oom;
        }
        snprintf(num, sizeof(num), ",\n      \"createdHlcMs\": %llu,\n      \"orderUpdatedHlcMs\": %llu\n    }",
                 (unsigned long long)pr->created_hlc_ms, (unsigned long long)pr->order_updated_hlc_ms);
        if (!snb__sb_str(&sb, num)) goto oom;
    }
    if (!snb__sb_str(&sb, m->page_count ? "\n  ],\n  \"deletedPages\": [" : "],\n  \"deletedPages\": [")) goto oom;
    for (i = 0; i < m->deleted_count; ++i) {
        const snb_deleted_page *dp = &m->deleted_pages[i];
        if (!snb__sb_str(&sb, i == 0 ? "\n    {\n      \"id\": " : ",\n    {\n      \"id\": ") ||
            !snb__sb_json_str(&sb, dp->id)) goto oom;
        snprintf(num, sizeof(num), ",\n      \"deletedHlcMs\": %llu\n    }", (unsigned long long)dp->deleted_hlc_ms);
        if (!snb__sb_str(&sb, num)) goto oom;
    }
    if (!snb__sb_str(&sb, m->deleted_count ? "\n  ]\n}\n" : "]\n}\n")) goto oom;
    *out_json = sb.data;
    *out_len = sb.len;
    return SNB_OK;
oom:
    SNB_FREE(sb.data);
    return SNB_ERR_NOMEM;
}

static int snb__cmp_del(const void *pa, const void *pb) {
    const snb_deleted_page *a = (const snb_deleted_page *)pa, *b = (const snb_deleted_page *)pb;
    int c = strcmp(a->id, b->id);
    if (c != 0) return c;
    return (a->deleted_hlc_ms < b->deleted_hlc_ms) ? -1 : ((a->deleted_hlc_ms > b->deleted_hlc_ms) ? 1 : 0);
}

static int snb__cmp_page_id(const void *pa, const void *pb) {
    const snb_page_ref *a = *(const snb_page_ref *const *)pa, *b = *(const snb_page_ref *const *)pb;
    return strcmp(a->id, b->id);
}

static int snb__cmp_page_order(const void *pa, const void *pb) {
    const snb_page_ref *a = (const snb_page_ref *)pa, *b = (const snb_page_ref *)pb;
    int c = strcmp(a->order_key, b->order_key);
    if (c != 0) return c;
    if (a->created_hlc_ms != b->created_hlc_ms) return (a->created_hlc_ms < b->created_hlc_ms) ? -1 : 1;
    return strcmp(a->id, b->id);
}

static const snb_deleted_page *snb__find_del(const snb_deleted_page *arr, uint32_t n, const char *id) {
    uint32_t lo = 0, hi = n;
    while (lo < hi) {
        uint32_t mid = lo + (hi - lo) / 2u;
        int c = strcmp(arr[mid].id, id);
        if (c == 0) return &arr[mid];
        if (c < 0) lo = mid + 1u; else hi = mid;
    }
    return NULL;
}

static bool snb__page_meta_wins(const snb_page_ref *cur, const snb_page_ref *cand) {
    int c;
    if (cand->order_updated_hlc_ms != cur->order_updated_hlc_ms) {
        return cand->order_updated_hlc_ms > cur->order_updated_hlc_ms;
    }
    c = strcmp(cand->order_key ? cand->order_key : "", cur->order_key ? cur->order_key : "");
    if (c != 0) return c > 0;
    if (cand->created_hlc_ms != cur->created_hlc_ms) {
        return cand->created_hlc_ms > cur->created_hlc_ms;
    }
    return strcmp(cand->file ? cand->file : "", cur->file ? cur->file : "") > 0;
}

static bool snb__manifest_meta_b_wins(const snb_manifest *a, const snb_manifest *b) {
    int c;
    if (b->updated_hlc_ms != a->updated_hlc_ms) return b->updated_hlc_ms > a->updated_hlc_ms;
    if ((c = strcmp(b->title ? b->title : "", a->title ? a->title : "")) != 0) return c > 0;
    if ((c = strcmp(b->cover_color ? b->cover_color : "", a->cover_color ? a->cover_color : "")) != 0) return c > 0;
    if ((c = strcmp(b->default_preset ? b->default_preset : "", a->default_preset ? a->default_preset : "")) != 0) return c > 0;
    if ((int)b->default_landscape != (int)a->default_landscape) return (int)b->default_landscape > (int)a->default_landscape;
    if ((c = strcmp(b->default_paper_style ? b->default_paper_style : "", a->default_paper_style ? a->default_paper_style : "")) != 0) return c > 0;
    return b->default_bg_argb > a->default_bg_argb;
}

SNB_API snb_status snb_manifest_merge(const snb_manifest *a, const snb_manifest *b, snb_manifest *out_merged) {
    snb_manifest res;
    snb_status err = SNB_OK;
    const snb_manifest *meta_win, *meta_other;
    const snb_page_ref **prefs = NULL;
    size_t n_del, n_pg;
    uint32_t i;

    if (!a || !b || !out_merged) return SNB_ERR_INVALID_ARG;
    n_del = (size_t)a->deleted_count + (size_t)b->deleted_count;
    n_pg = (size_t)a->page_count + (size_t)b->page_count;
    if (n_del > SNB_MAX_DELETED || n_pg > SNB_MAX_PAGES) return SNB_ERR_LIMIT_EXCEEDED;

    memset(&res, 0, sizeof(res));
    res.version = SNB_VERSION;
    if (snb__manifest_meta_b_wins(a, b)) {
        meta_win = b; meta_other = a;
    } else {
        meta_win = a; meta_other = b;
    }
    res.id = snb__strdup((meta_win->id && meta_win->id[0]) ? meta_win->id : (meta_other->id ? meta_other->id : ""));
    res.title = snb__strdup((meta_win->title && meta_win->title[0]) ? meta_win->title : (meta_other->title ? meta_other->title : "Notebook"));
    res.cover_color = snb__strdup((meta_win->cover_color && meta_win->cover_color[0]) ? meta_win->cover_color : "#8C6F52");
    res.default_preset = snb__strdup((meta_win->default_preset && meta_win->default_preset[0]) ? meta_win->default_preset : "A5");
    res.default_landscape = meta_win->default_landscape;
    res.default_paper_style = snb__strdup((meta_win->default_paper_style && meta_win->default_paper_style[0]) ? meta_win->default_paper_style : "grid");
    res.default_bg_argb = meta_win->default_bg_argb;
    res.updated_hlc_ms = meta_win->updated_hlc_ms;
    if (!res.id || !res.title || !res.cover_color || !res.default_preset || !res.default_paper_style) { err = SNB_ERR_NOMEM; goto fail; }

    if (n_del > 0u) {
        snb_deleted_page *tmp = (snb_deleted_page *)SNB_CALLOC(n_del, sizeof(snb_deleted_page));
        uint32_t k = 0, out_n = 0;
        if (!tmp) { err = SNB_ERR_NOMEM; goto fail; }
        for (i = 0; i < a->deleted_count; ++i) tmp[k++] = a->deleted_pages[i];
        for (i = 0; i < b->deleted_count; ++i) tmp[k++] = b->deleted_pages[i];
        qsort(tmp, (size_t)k, sizeof(snb_deleted_page), snb__cmp_del);
        res.deleted_pages = (snb_deleted_page *)SNB_CALLOC((size_t)k, sizeof(snb_deleted_page));
        if (!res.deleted_pages) { SNB_FREE(tmp); err = SNB_ERR_NOMEM; goto fail; }
        for (i = 0; i < k; ++i) {
            if (out_n > 0u && strcmp(res.deleted_pages[out_n - 1u].id, tmp[i].id) == 0) {
                if (tmp[i].deleted_hlc_ms > res.deleted_pages[out_n - 1u].deleted_hlc_ms) {
                    res.deleted_pages[out_n - 1u].deleted_hlc_ms = tmp[i].deleted_hlc_ms;
                }
            } else {
                res.deleted_pages[out_n].id = snb__strdup(tmp[i].id);
                if (!res.deleted_pages[out_n].id) { res.deleted_count = out_n; SNB_FREE(tmp); err = SNB_ERR_NOMEM; goto fail; }
                res.deleted_pages[out_n].deleted_hlc_ms = tmp[i].deleted_hlc_ms;
                out_n++;
            }
        }
        res.deleted_count = out_n;
        SNB_FREE(tmp);
    }

    if (n_pg > 0u) {
        uint32_t rn = 0, out_n = 0;
        const snb_manifest *srcs[2] = {a, b};
        int si;
        prefs = (const snb_page_ref **)SNB_MALLOC(n_pg * sizeof(const snb_page_ref *));
        if (!prefs) { err = SNB_ERR_NOMEM; goto fail; }
        for (si = 0; si < 2; ++si) {
            for (i = 0; i < srcs[si]->page_count; ++i) {
                const snb_page_ref *pr = &srcs[si]->pages[i];
                const snb_deleted_page *del = snb__find_del(res.deleted_pages, res.deleted_count, pr->id);
                if (del && del->deleted_hlc_ms >= pr->created_hlc_ms) continue;
                prefs[rn++] = pr;
            }
        }
        if (rn > 0u) {
            qsort(prefs, (size_t)rn, sizeof(const snb_page_ref *), snb__cmp_page_id);
            res.pages = (snb_page_ref *)SNB_CALLOC((size_t)rn, sizeof(snb_page_ref));
            if (!res.pages) { err = SNB_ERR_NOMEM; goto fail; }
            for (i = 0; i < rn; ) {
                const snb_page_ref *best = prefs[i];
                uint32_t j = i + 1u;
                while (j < rn && strcmp(prefs[j]->id, best->id) == 0) {
                    if (snb__page_meta_wins(best, prefs[j])) best = prefs[j];
                    j++;
                }
                res.pages[out_n].id = snb__strdup(best->id);
                res.pages[out_n].file = snb__strdup(best->file);
                res.pages[out_n].order_key = snb__strdup(best->order_key ? best->order_key : "");
                res.pages[out_n].created_hlc_ms = best->created_hlc_ms;
                res.pages[out_n].order_updated_hlc_ms = best->order_updated_hlc_ms;
                if (!res.pages[out_n].id || !res.pages[out_n].file || !res.pages[out_n].order_key) {
                    res.page_count = out_n + 1u; err = SNB_ERR_NOMEM; goto fail;
                }
                out_n++;
                i = j;
            }
            res.page_count = out_n;
            qsort(res.pages, (size_t)out_n, sizeof(snb_page_ref), snb__cmp_page_order);
        }
        SNB_FREE(prefs); prefs = NULL;
    }

    if (out_merged == a || out_merged == b) snb_manifest_free(out_merged);
    *out_merged = res;
    return SNB_OK;
fail:
    SNB_FREE(prefs);
    snb_manifest_free(&res);
    return err;
}

#endif /* SNB_IMPLEMENTATION */
