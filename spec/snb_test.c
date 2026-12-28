/*
 * Standalone C99 verification harness for snb.h (CC0 1.0 Public Domain).
 *
 * Build & run:
 *   cc -std=c99 -Wall -Wextra -Werror -pedantic -fsanitize=address,undefined spec/snb_test.c -o /tmp/snb_test && /tmp/snb_test
 */

#define SNB_IMPLEMENTATION
#include "snb.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(cond)                                                                   \
    do {                                                                              \
        if (!(cond)) {                                                                \
            fprintf(stderr, "[FAIL] %s:%d: %s\n", __FILE__, __LINE__, #cond);         \
            return 1;                                                                 \
        }                                                                             \
    } while (0)

static int test_presets(void) {
    float w = 0.0f, h = 0.0f;

    /* Standard paper presets */
    CHECK(strcmp(snb_preset_name(SNB_PRESET_A5), "A5") == 0);
    CHECK(strcmp(snb_preset_name(SNB_PRESET_B5), "B5") == 0);
    CHECK(strcmp(snb_preset_name(SNB_PRESET_A4), "A4") == 0);
    CHECK(strcmp(snb_preset_name(SNB_PRESET_IPAD_3X4), "iPad3x4") == 0);
    CHECK(strcmp(snb_preset_name(SNB_PRESET_SQUARE_1X1), "Square1x1") == 0);
    CHECK(strcmp(snb_preset_name(SNB_PRESET_CANVAS_4X3), "Canvas4x3") == 0);
    CHECK(strcmp(snb_preset_name(SNB_PRESET_CANVAS_16X9), "Canvas16x9") == 0);

    CHECK(snb_parse_preset("A5") == SNB_PRESET_A5);
    CHECK(snb_parse_preset("b5") == SNB_PRESET_B5);
    CHECK(snb_parse_preset("A4") == SNB_PRESET_A4);
    CHECK(snb_parse_preset("iPad3x4") == SNB_PRESET_IPAD_3X4);
    CHECK(snb_parse_preset("ipad") == SNB_PRESET_IPAD_3X4);
    CHECK(snb_parse_preset("Square1x1") == SNB_PRESET_SQUARE_1X1);
    CHECK(snb_parse_preset("1:1") == SNB_PRESET_SQUARE_1X1);
    CHECK(snb_parse_preset("square") == SNB_PRESET_SQUARE_1X1);
    CHECK(snb_parse_preset("Canvas4x3") == SNB_PRESET_CANVAS_4X3);
    CHECK(snb_parse_preset("4:3") == SNB_PRESET_CANVAS_4X3);
    CHECK(snb_parse_preset("Canvas16x9") == SNB_PRESET_CANVAS_16X9);
    CHECK(snb_parse_preset("16:9") == SNB_PRESET_CANVAS_16X9);
    CHECK(snb_parse_preset("unknown") == SNB_PRESET_A5);
    CHECK(snb_parse_preset(NULL) == SNB_PRESET_A5);

    /* Exact portrait & rotated dimensions matching src/core/silex_notebook.cpp */
    CHECK(snb_preset_dimensions_pt(SNB_PRESET_A5, false, &w, &h) && w == 420.0f && h == 595.0f);
    CHECK(snb_preset_dimensions_pt(SNB_PRESET_A5, true, &w, &h) && w == 595.0f && h == 420.0f);
    CHECK(snb_preset_dimensions_pt(SNB_PRESET_B5, false, &w, &h) && w == 499.0f && h == 709.0f);
    CHECK(snb_preset_dimensions_pt(SNB_PRESET_A4, false, &w, &h) && w == 595.0f && h == 842.0f);
    CHECK(snb_preset_dimensions_pt(SNB_PRESET_IPAD_3X4, false, &w, &h) && w == 768.0f && h == 1024.0f);

    /* Gallery presets: Square1x1, Canvas4x3 (landscape default), Canvas16x9 (widescreen default) */
    CHECK(snb_preset_dimensions_pt(SNB_PRESET_SQUARE_1X1, false, &w, &h) && w == 768.0f && h == 768.0f);
    CHECK(snb_preset_dimensions_pt(SNB_PRESET_SQUARE_1X1, true, &w, &h) && w == 768.0f && h == 768.0f);
    CHECK(snb_preset_dimensions_pt(SNB_PRESET_CANVAS_4X3, false, &w, &h) && w == 1024.0f && h == 768.0f);
    CHECK(snb_preset_dimensions_pt(SNB_PRESET_CANVAS_4X3, true, &w, &h) && w == 768.0f && h == 1024.0f);
    CHECK(snb_preset_dimensions_pt(SNB_PRESET_CANVAS_16X9, false, &w, &h) && w == 1280.0f && h == 720.0f);
    CHECK(snb_preset_dimensions_pt(SNB_PRESET_CANVAS_16X9, true, &w, &h) && w == 720.0f && h == 1280.0f);

    /* Round-trip JSON manifests for all 3 Gallery presets */
    {
        const char *presets[3] = {"Square1x1", "Canvas4x3", "Canvas16x9"};
        int i;
        for (i = 0; i < 3; ++i) {
            char jbuf[512];
            snb_manifest m, rt;
            char *out = NULL;
            size_t out_len = 0;
            snprintf(jbuf, sizeof(jbuf),
                     "{\"format\":\"silex-notebook\",\"version\":1,\"id\":\"gal-%d\","
                     "\"title\":\"Gallery %s\",\"defaultPreset\":\"%s\",\"defaultPaperStyle\":\"blank\","
                     "\"pages\":[{\"id\":\"p_1\",\"file\":\"pages/p_1.ilp\",\"orderKey\":\"000000\","
                     "\"createdHlcMs\":10,\"orderUpdatedHlcMs\":10}]}",
                     i, presets[i], presets[i]);
            CHECK(snb_manifest_parse_json(jbuf, strlen(jbuf), &m) == SNB_OK);
            CHECK(strcmp(m.default_preset, presets[i]) == 0);
            CHECK(snb_parse_preset(m.default_preset) == (snb_paper_preset)(SNB_PRESET_SQUARE_1X1 + i));
            CHECK(snb_manifest_to_json(&m, &out, &out_len) == SNB_OK);
            CHECK(snb_manifest_parse_json(out, out_len, &rt) == SNB_OK);
            CHECK(strcmp(rt.default_preset, presets[i]) == 0);
            snb_free(out);
            snb_manifest_free(&m);
            snb_manifest_free(&rt);
        }
    }
    return 0;
}

static int test_parse_edge_cases(void) {
    snb_manifest m, rt;
    char *out = NULL;
    size_t out_len = 0;

    /* 1. Safe path validation */
    CHECK(snb_is_safe_page_rel_file("pages/p_019ab.ilp"));
    CHECK(snb_is_safe_page_rel_file("pages/PAGE_1.ILP"));
    CHECK(!snb_is_safe_page_rel_file(NULL));
    CHECK(!snb_is_safe_page_rel_file("../p_1.ilp"));
    CHECK(!snb_is_safe_page_rel_file("pages/../p_1.ilp"));
    CHECK(!snb_is_safe_page_rel_file("pages/sub/p_1.ilp"));
    CHECK(!snb_is_safe_page_rel_file("pages/sub\\p_1.ilp"));
    CHECK(!snb_is_safe_page_rel_file("pages/p_1.txt"));
    CHECK(!snb_is_safe_page_rel_file("pages/.ilp"));
    CHECK(!snb_is_safe_page_rel_file("pages/foo..bar.ilp"));

    /* 2. Omitted-`file` path synthesis & safety checks */
    {
        const char *ok_omit =
            "{\"format\":\"silex-notebook\",\"version\":1,\"id\":\"nb1\",\"title\":\"AutoFile\","
            "\"pages\":[{\"id\":\"p_auto_01\",\"orderKey\":\"000000\",\"createdHlcMs\":1,\"orderUpdatedHlcMs\":1}]}";
        const char *evil_omit_dotdot =
            "{\"format\":\"silex-notebook\",\"version\":1,\"id\":\"nb1\",\"title\":\"Bad\","
            "\"pages\":[{\"id\":\"../escape\",\"orderKey\":\"000000\",\"createdHlcMs\":1,\"orderUpdatedHlcMs\":1}]}";
        const char *evil_omit_slash =
            "{\"format\":\"silex-notebook\",\"version\":1,\"id\":\"nb1\",\"title\":\"Bad\","
            "\"pages\":[{\"id\":\"sub/p1\",\"orderKey\":\"000000\",\"createdHlcMs\":1,\"orderUpdatedHlcMs\":1}]}";
        const char *evil_omit_bslash =
            "{\"format\":\"silex-notebook\",\"version\":1,\"id\":\"nb1\",\"title\":\"Bad\","
            "\"pages\":[{\"id\":\"sub\\\\p1\",\"orderKey\":\"000000\",\"createdHlcMs\":1,\"orderUpdatedHlcMs\":1}]}";
        const char *evil_explicit =
            "{\"format\":\"silex-notebook\",\"version\":1,\"id\":\"x\",\"title\":\"Bad\",\"pages\":"
            "[{\"id\":\"p_1\",\"file\":\"../secret.ilp\",\"orderKey\":\"000000\",\"createdHlcMs\":1,\"orderUpdatedHlcMs\":1}]}";

        CHECK(snb_manifest_parse_json(ok_omit, strlen(ok_omit), &m) == SNB_OK);
        CHECK(m.page_count == 1 && strcmp(m.pages[0].file, "pages/p_auto_01.ilp") == 0);
        snb_manifest_free(&m);

        CHECK(snb_manifest_parse_json(evil_omit_dotdot, strlen(evil_omit_dotdot), &m) == SNB_ERR_UNSAFE_PATH);
        CHECK(snb_manifest_parse_json(evil_omit_slash, strlen(evil_omit_slash), &m) == SNB_ERR_UNSAFE_PATH);
        CHECK(snb_manifest_parse_json(evil_omit_bslash, strlen(evil_omit_bslash), &m) == SNB_ERR_UNSAFE_PATH);
        CHECK(snb_manifest_parse_json(evil_explicit, strlen(evil_explicit), &m) == SNB_ERR_UNSAFE_PATH);
    }

    /* 3. Numeric defaultBgArgb + #hex + overflow rejection */
    {
        const char *num_bg =
            "{\"format\":\"silex-notebook\",\"version\":1,\"id\":\"nb\",\"title\":\"NumBg\","
            "\"defaultBgArgb\":4294637811,\"pages\":[]}";
        const char *hash_bg =
            "{\"format\":\"silex-notebook\",\"version\":1,\"id\":\"nb\",\"title\":\"HashBg\","
            "\"defaultBgArgb\":\"#FF112233\",\"pages\":[]}";
        const char *overflow_bg =
            "{\"format\":\"silex-notebook\",\"version\":1,\"id\":\"nb\",\"title\":\"BadBg\","
            "\"defaultBgArgb\":4294967296,\"pages\":[]}";
        CHECK(snb_manifest_parse_json(num_bg, strlen(num_bg), &m) == SNB_OK);
        CHECK(m.default_bg_argb == 0xFFFAF8F3u);
        snb_manifest_free(&m);

        CHECK(snb_manifest_parse_json(hash_bg, strlen(hash_bg), &m) == SNB_OK);
        CHECK(m.default_bg_argb == 0xFF112233u);
        snb_manifest_free(&m);

        CHECK(snb_manifest_parse_json(overflow_bg, strlen(overflow_bg), &m) == SNB_ERR_PARSE);
    }

    /* 4. UTF-16 surrogate pairs (valid emoji + lone surrogate rejection) */
    {
        /* U+1F4D3 (📓 = F0 9F 93 93) and U+1F3A8 (🎨 = F0 9F 8E A8) */
        const char *surr_ok =
            "{\"format\":\"silex-notebook\",\"version\":1,\"id\":\"nb\","
            "\"title\":\"Art \\uD83D\\uDCD3 \\uD83C\\uDFA8\",\"pages\":[]}";
        const char *lone_hi =
            "{\"format\":\"silex-notebook\",\"version\":1,\"id\":\"nb\","
            "\"title\":\"Bad \\uD83D end\",\"pages\":[]}";
        const char *lone_lo =
            "{\"format\":\"silex-notebook\",\"version\":1,\"id\":\"nb\","
            "\"title\":\"Bad \\uDCD3 end\",\"pages\":[]}";
        const char *expected = "Art \xF0\x9F\x93\x93 \xF0\x9F\x8E\xA8";

        CHECK(snb_manifest_parse_json(surr_ok, strlen(surr_ok), &m) == SNB_OK);
        CHECK(strcmp(m.title, expected) == 0);
        CHECK(snb_manifest_to_json(&m, &out, &out_len) == SNB_OK);
        CHECK(snb_manifest_parse_json(out, out_len, &rt) == SNB_OK);
        CHECK(strcmp(rt.title, expected) == 0);
        snb_free(out);
        snb_manifest_free(&m);
        snb_manifest_free(&rt);

        CHECK(snb_manifest_parse_json(lone_hi, strlen(lone_hi), &m) == SNB_ERR_PARSE);
        CHECK(snb_manifest_parse_json(lone_lo, strlen(lone_lo), &m) == SNB_ERR_PARSE);
    }

    /* 5. Unknown-field skipping (nested objects, arrays, numbers, bools, null) */
    {
        const char *extra_fields =
            "{\n"
            "  \"format\": \"silex-notebook\",\n"
            "  \"version\": 1,\n"
            "  \"id\": \"nb-ext\",\n"
            "  \"title\": \"Extensible\",\n"
            "  \"unknownObj\": {\"a\": [1, -2.5e+3, true, false, null, {\"deep\": \"ok\"}]},\n"
            "  \"unknownArr\": [],\n"
            "  \"pages\": [\n"
            "    {\"id\": \"p_1\", \"file\": \"pages/p_1.ilp\", \"orderKey\": \"000000\",\n"
            "     \"createdHlcMs\": 10, \"orderUpdatedHlcMs\": 10, \"futureTag\": [\"x\", 42], \"meta\": null}\n"
            "  ],\n"
            "  \"deletedPages\": [\n"
            "    {\"id\": \"p_old\", \"deletedHlcMs\": 5, \"reason\": \"user\", \"extra\": {\"k\": true}}\n"
            "  ]\n"
            "}\n";
        CHECK(snb_manifest_parse_json(extra_fields, strlen(extra_fields), &m) == SNB_OK);
        CHECK(strcmp(m.id, "nb-ext") == 0 && m.page_count == 1 && m.deleted_count == 1);
        snb_manifest_free(&m);
    }

    /* 6. Malformed & unsupported-version JSON */
    {
        const char *ver2 = "{\"format\":\"silex-notebook\",\"version\":2,\"id\":\"x\",\"title\":\"T\",\"pages\":[]}";
        const char *ver0 = "{\"format\":\"silex-notebook\",\"version\":0,\"id\":\"x\",\"title\":\"T\",\"pages\":[]}";
        const char *no_fmt = "{\"version\":1,\"id\":\"x\",\"title\":\"T\",\"pages\":[]}";
        const char *bad_fmt = "{\"format\":\"other\",\"version\":1,\"id\":\"x\",\"title\":\"T\",\"pages\":[]}";
        const char *trunc = "{\"format\":\"silex-notebook\",\"version\":1";
        const char *trailing = "{\"format\":\"silex-notebook\",\"version\":1,\"pages\":[]} junk";
        const char *bad_esc = "{\"format\":\"silex-notebook\",\"version\":1,\"title\":\"\\q\",\"pages\":[]}";

        CHECK(snb_manifest_parse_json(NULL, 10, &m) == SNB_ERR_INVALID_ARG);
        CHECK(snb_manifest_parse_json(ver2, strlen(ver2), NULL) == SNB_ERR_INVALID_ARG);
        CHECK(snb_manifest_parse_json("", 0, &m) == SNB_ERR_LIMIT_EXCEEDED);
        CHECK(snb_manifest_parse_json(ver2, strlen(ver2), &m) == SNB_ERR_UNSUPPORTED_VERSION);
        CHECK(snb_manifest_parse_json(ver0, strlen(ver0), &m) == SNB_ERR_UNSUPPORTED_VERSION);
        CHECK(snb_manifest_parse_json(no_fmt, strlen(no_fmt), &m) == SNB_ERR_PARSE);
        CHECK(snb_manifest_parse_json(bad_fmt, strlen(bad_fmt), &m) == SNB_ERR_PARSE);
        CHECK(snb_manifest_parse_json(trunc, strlen(trunc), &m) == SNB_ERR_PARSE);
        CHECK(snb_manifest_parse_json(trailing, strlen(trailing), &m) == SNB_ERR_PARSE);
        CHECK(snb_manifest_parse_json(bad_esc, strlen(bad_esc), &m) == SNB_ERR_PARSE);
    }

    return 0;
}

static int test_merge_crdt_and_boundaries(void) {
    const char *json_a =
        "{\n"
        "  \"format\": \"silex-notebook\",\n"
        "  \"version\": 1,\n"
        "  \"id\": \"nb-uuid-1\",\n"
        "  \"title\": \"2026 \\\"Planner\\\" \\u4E2D\\u6587\",\n"
        "  \"coverColor\": \"#8C6F52\",\n"
        "  \"defaultPreset\": \"A5\",\n"
        "  \"defaultLandscape\": false,\n"
        "  \"defaultPaperStyle\": \"grid\",\n"
        "  \"defaultBgArgb\": \"0xFFFAF8F3\",\n"
        "  \"updatedHlcMs\": 1000,\n"
        "  \"pages\": [\n"
        "    {\"id\": \"p_1\", \"file\": \"pages/p_1.ilp\", \"orderKey\": \"000000\", \"createdHlcMs\": 100, \"orderUpdatedHlcMs\": 100},\n"
        "    {\"id\": \"p_2\", \"file\": \"pages/p_2.ilp\", \"orderKey\": \"000100\", \"createdHlcMs\": 200, \"orderUpdatedHlcMs\": 200}\n"
        "  ],\n"
        "  \"deletedPages\": []\n"
        "}\n";

    const char *json_b =
        "{\n"
        "  \"format\": \"silex-notebook\",\n"
        "  \"version\": 1,\n"
        "  \"id\": \"nb-uuid-1\",\n"
        "  \"title\": \"2026 Landscape Planner\",\n"
        "  \"coverColor\": \"#334155\",\n"
        "  \"defaultPreset\": \"A4\",\n"
        "  \"defaultLandscape\": true,\n"
        "  \"defaultPaperStyle\": \"dotted\",\n"
        "  \"defaultBgArgb\": \"0xFFFFFFFF\",\n"
        "  \"updatedHlcMs\": 2000,\n"
        "  \"pages\": [\n"
        "    {\"id\": \"p_1\", \"file\": \"pages/p_1.ilp\", \"orderKey\": \"000200\", \"createdHlcMs\": 100, \"orderUpdatedHlcMs\": 1500},\n"
        "    {\"id\": \"p_3\", \"file\": \"pages/p_3.ilp\", \"orderKey\": \"000050\", \"createdHlcMs\": 300, \"orderUpdatedHlcMs\": 300}\n"
        "  ],\n"
        "  \"deletedPages\": [\n"
        "    {\"id\": \"p_2\", \"deletedHlcMs\": 1800}\n"
        "  ]\n"
        "}\n";

    snb_manifest ma, mb, mab, mba, roundtrip;
    char *out_ab = NULL, *out_ba = NULL, *out_alias = NULL;
    size_t len_ab = 0, len_ba = 0, len_alias = 0;

    /* 1. Standard CRDT merge commutativity + round-trip */
    CHECK(snb_manifest_parse_json(json_a, strlen(json_a), &ma) == SNB_OK);
    CHECK(snb_manifest_parse_json(json_b, strlen(json_b), &mb) == SNB_OK);
    CHECK(strcmp(ma.title, "2026 \"Planner\" \xE4\xB8\xAD\xE6\x96\x87") == 0);
    CHECK(mb.default_landscape == true);

    CHECK(snb_manifest_merge(&ma, &mb, &mab) == SNB_OK);
    CHECK(snb_manifest_merge(&mb, &ma, &mba) == SNB_OK);
    CHECK(mab.default_landscape == true);
    CHECK(strcmp(mab.default_preset, "A4") == 0);
    CHECK(mab.page_count == 2);
    CHECK(strcmp(mab.pages[0].id, "p_3") == 0);
    CHECK(strcmp(mab.pages[1].id, "p_1") == 0);
    CHECK(strcmp(mab.pages[1].order_key, "000200") == 0);
    CHECK(mab.deleted_count == 1 && strcmp(mab.deleted_pages[0].id, "p_2") == 0);

    CHECK(snb_manifest_to_json(&mab, &out_ab, &len_ab) == SNB_OK);
    CHECK(snb_manifest_to_json(&mba, &out_ba, &len_ba) == SNB_OK);
    CHECK(len_ab == len_ba && memcmp(out_ab, out_ba, len_ab) == 0);

    CHECK(snb_manifest_parse_json(out_ab, len_ab, &roundtrip) == SNB_OK);
    CHECK(roundtrip.page_count == 2 && roundtrip.deleted_count == 1 && roundtrip.default_landscape == true);

    /* 2. In-place merge aliasing (&ma, &mb, &ma) and (&ma, &mb, &mb) */
    CHECK(snb_manifest_merge(&ma, &mb, &ma) == SNB_OK);
    CHECK(snb_manifest_to_json(&ma, &out_alias, &len_alias) == SNB_OK);
    CHECK(len_alias == len_ab && memcmp(out_alias, out_ab, len_ab) == 0);
    snb_free(out_alias); out_alias = NULL;

    snb_manifest_free(&roundtrip);
    CHECK(snb_manifest_parse_json(json_a, strlen(json_a), &roundtrip) == SNB_OK);
    CHECK(snb_manifest_merge(&roundtrip, &mb, &mb) == SNB_OK);
    CHECK(snb_manifest_to_json(&mb, &out_alias, &len_alias) == SNB_OK);
    CHECK(len_alias == len_ab && memcmp(out_alias, out_ab, len_ab) == 0);
    snb_free(out_alias);

    snb_free(out_ab);
    snb_free(out_ba);
    snb_manifest_free(&ma);
    snb_manifest_free(&mb);
    snb_manifest_free(&mab);
    snb_manifest_free(&mba);
    snb_manifest_free(&roundtrip);

    /* 3. Deleted-page resurrection boundary (deletedHlcMs < createdHlcMs vs >=) */
    {
        const char *res_a =
            "{\"format\":\"silex-notebook\",\"version\":1,\"id\":\"nb-res\",\"title\":\"Res\",\"updatedHlcMs\":100,"
            "\"pages\":["
            "{\"id\":\"p_eq\",\"file\":\"pages/p_eq.ilp\",\"orderKey\":\"000000\",\"createdHlcMs\":1500,\"orderUpdatedHlcMs\":1500},"
            "{\"id\":\"p_gt\",\"file\":\"pages/p_gt.ilp\",\"orderKey\":\"000100\",\"createdHlcMs\":1500,\"orderUpdatedHlcMs\":1500},"
            "{\"id\":\"p_lt\",\"file\":\"pages/p_lt.ilp\",\"orderKey\":\"000200\",\"createdHlcMs\":1500,\"orderUpdatedHlcMs\":1500}"
            "],\"deletedPages\":[]}";
        const char *res_b =
            "{\"format\":\"silex-notebook\",\"version\":1,\"id\":\"nb-res\",\"title\":\"Res\",\"updatedHlcMs\":100,"
            "\"pages\":[],\"deletedPages\":["
            "{\"id\":\"p_eq\",\"deletedHlcMs\":1500},"
            "{\"id\":\"p_gt\",\"deletedHlcMs\":1501},"
            "{\"id\":\"p_lt\",\"deletedHlcMs\":1499}"
            "]}";
        snb_manifest ra, rb, r1, r2;
        char *j1 = NULL, *j2 = NULL;
        size_t s1 = 0, s2 = 0;

        CHECK(snb_manifest_parse_json(res_a, strlen(res_a), &ra) == SNB_OK);
        CHECK(snb_manifest_parse_json(res_b, strlen(res_b), &rb) == SNB_OK);
        CHECK(snb_manifest_merge(&ra, &rb, &r1) == SNB_OK);
        CHECK(snb_manifest_merge(&rb, &ra, &r2) == SNB_OK);
        CHECK(r1.page_count == 1 && strcmp(r1.pages[0].id, "p_lt") == 0);
        CHECK(r1.deleted_count == 3);
        CHECK(snb_manifest_to_json(&r1, &j1, &s1) == SNB_OK);
        CHECK(snb_manifest_to_json(&r2, &j2, &s2) == SNB_OK);
        CHECK(s1 == s2 && memcmp(j1, j2, s1) == 0);
        snb_free(j1); snb_free(j2);
        snb_manifest_free(&ra); snb_manifest_free(&rb);
        snb_manifest_free(&r1); snb_manifest_free(&r2);
    }

    /* 4. Equal-HLC tie-breakers (manifest metadata & page orderUpdatedHlcMs) */
    {
        const char *tie_a =
            "{\"format\":\"silex-notebook\",\"version\":1,\"id\":\"nb-tie\",\"title\":\"Same\","
            "\"defaultPreset\":\"Canvas4x3\",\"defaultBgArgb\":\"0xFFFAF8F3\",\"updatedHlcMs\":5000,"
            "\"pages\":["
            "{\"id\":\"p_1\",\"file\":\"pages/p_1.ilp\",\"orderKey\":\"000100\",\"createdHlcMs\":10,\"orderUpdatedHlcMs\":900},"
            "{\"id\":\"p_b\",\"file\":\"pages/p_b.ilp\",\"orderKey\":\"000050\",\"createdHlcMs\":20,\"orderUpdatedHlcMs\":20}"
            "],\"deletedPages\":[]}";
        const char *tie_b =
            "{\"format\":\"silex-notebook\",\"version\":1,\"id\":\"nb-tie\",\"title\":\"Same\","
            "\"defaultPreset\":\"Square1x1\",\"defaultBgArgb\":\"0xFFFFFFFF\",\"updatedHlcMs\":5000,"
            "\"pages\":["
            "{\"id\":\"p_1\",\"file\":\"pages/p_1.ilp\",\"orderKey\":\"000250\",\"createdHlcMs\":10,\"orderUpdatedHlcMs\":900},"
            "{\"id\":\"p_a\",\"file\":\"pages/p_a.ilp\",\"orderKey\":\"000050\",\"createdHlcMs\":20,\"orderUpdatedHlcMs\":20}"
            "],\"deletedPages\":[]}";
        snb_manifest ta, tb, t1, t2;
        char *j1 = NULL, *j2 = NULL;
        size_t s1 = 0, s2 = 0;

        CHECK(snb_manifest_parse_json(tie_a, strlen(tie_a), &ta) == SNB_OK);
        CHECK(snb_manifest_parse_json(tie_b, strlen(tie_b), &tb) == SNB_OK);
        CHECK(snb_manifest_merge(&ta, &tb, &t1) == SNB_OK);
        CHECK(snb_manifest_merge(&tb, &ta, &t2) == SNB_OK);
        /* "Square1x1" > "Canvas4x3" breaks equal (updatedHlcMs, title) tie deterministically */
        CHECK(strcmp(t1.default_preset, "Square1x1") == 0 && strcmp(t2.default_preset, "Square1x1") == 0);
        /* p_a < p_b at equal (orderKey="000050", createdHlcMs=20); p_1 adopts orderKey "000250" > "000100" */
        CHECK(t1.page_count == 3);
        CHECK(strcmp(t1.pages[0].id, "p_a") == 0);
        CHECK(strcmp(t1.pages[1].id, "p_b") == 0);
        CHECK(strcmp(t1.pages[2].id, "p_1") == 0 && strcmp(t1.pages[2].order_key, "000250") == 0);
        CHECK(snb_manifest_to_json(&t1, &j1, &s1) == SNB_OK);
        CHECK(snb_manifest_to_json(&t2, &j2, &s2) == SNB_OK);
        CHECK(s1 == s2 && memcmp(j1, j2, s1) == 0);
        snb_free(j1); snb_free(j2);
        snb_manifest_free(&ta); snb_manifest_free(&tb);
        snb_manifest_free(&t1); snb_manifest_free(&t2);
    }

    return 0;
}

int main(void) {
    if (test_presets() != 0) return 1;
    if (test_parse_edge_cases() != 0) return 1;
    if (test_merge_crdt_and_boundaries() != 0) return 1;
    printf("[PASS] snb.h pure C99 preset, manifest & CRDT merge tests succeeded.\n");
    return 0;
}
