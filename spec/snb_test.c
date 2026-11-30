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

int main(void) {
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

    const char *evil_path_json =
        "{\"format\":\"silex-notebook\",\"version\":1,\"id\":\"x\",\"title\":\"Bad\",\"pages\":"
        "[{\"id\":\"p_1\",\"file\":\"../secret.ilp\",\"orderKey\":\"000000\",\"createdHlcMs\":1,\"orderUpdatedHlcMs\":1}]}";

    snb_manifest ma, mb, mab, mba, roundtrip;
    char *out_ab = NULL, *out_ba = NULL;
    size_t len_ab = 0, len_ba = 0;

    /* 1. Safe page path validation */
    CHECK(snb_is_safe_page_rel_file("pages/p_019ab.ilp"));
    CHECK(!snb_is_safe_page_rel_file("../p_1.ilp"));
    CHECK(!snb_is_safe_page_rel_file("pages/../p_1.ilp"));
    CHECK(!snb_is_safe_page_rel_file("pages/sub/p_1.ilp"));
    CHECK(!snb_is_safe_page_rel_file("pages/p_1.txt"));
    CHECK(!snb_is_safe_page_rel_file("pages/.ilp"));

    /* 2. Reject path traversal inside notebook.json */
    CHECK(snb_manifest_parse_json(evil_path_json, strlen(evil_path_json), &roundtrip) == SNB_ERR_UNSAFE_PATH);

    /* 3. Parse + CRDT merge commutativity */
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

    /* 4. Serialize -> Parse round-trip */
    CHECK(snb_manifest_parse_json(out_ab, len_ab, &roundtrip) == SNB_OK);
    CHECK(roundtrip.page_count == 2 && roundtrip.deleted_count == 1 && roundtrip.default_landscape == true);

    snb_free(out_ab);
    snb_free(out_ba);
    snb_manifest_free(&ma);
    snb_manifest_free(&mb);
    snb_manifest_free(&mab);
    snb_manifest_free(&mba);
    snb_manifest_free(&roundtrip);
    printf("[PASS] snb.h pure C99 manifest & CRDT merge tests succeeded.\n");
    return 0;
}
