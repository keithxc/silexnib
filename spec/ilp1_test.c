/*
 * Standalone C99 verification harness for ilp1.h (CC0 1.0 Public Domain).
 *
 * Build & run:
 *   cc -std=c99 -Wall -Wextra -Werror -pedantic -fsanitize=address,undefined spec/ilp1_test.c -lm -o /tmp/ilp1_test && /tmp/ilp1_test
 */

#define ILP1_IMPLEMENTATION
#include "ilp1.h"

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

static void patch_u32(uint8_t *buf, size_t off, uint32_t v) {
    buf[off]      = (uint8_t)(v & 0xFFu);
    buf[off + 1u] = (uint8_t)((v >> 8) & 0xFFu);
    buf[off + 2u] = (uint8_t)((v >> 16) & 0xFFu);
    buf[off + 3u] = (uint8_t)((v >> 24) & 0xFFu);
}

static void patch_f32_bits(uint8_t *buf, size_t off, uint32_t bits) {
    patch_u32(buf, off, bits);
}

static void patch_f32(uint8_t *buf, size_t off, float v) {
    uint32_t bits = 0;
    memcpy(&bits, &v, sizeof(bits));
    patch_u32(buf, off, bits);
}

static size_t find_tag(const uint8_t *buf, size_t len, const char tag[4]) {
    size_t i;
    if (len < 4u) return (size_t)-1;
    for (i = 0; i + 4u <= len; ++i) {
        if (memcmp(buf + i, tag, 4u) == 0) return i;
    }
    return (size_t)-1;
}

static int write_file(const char *path, const uint8_t *buf, size_t len) {
    FILE *fp = fopen(path, "wb");
    if (!fp) return 0;
    if (len > 0 && fwrite(buf, 1, len, fp) != len) {
        fclose(fp);
        return 0;
    }
    return fclose(fp) == 0;
}

static uint8_t *read_file(const char *path, size_t *out_len) {
    FILE *fp = fopen(path, "rb");
    long sz;
    uint8_t *buf;
    if (!fp) return NULL;
    if (fseek(fp, 0, SEEK_END) != 0) { fclose(fp); return NULL; }
    sz = ftell(fp);
    if (sz < 0) { fclose(fp); return NULL; }
    rewind(fp);
    buf = (uint8_t *)malloc((size_t)sz + 1u);
    if (!buf) { fclose(fp); return NULL; }
    if (sz > 0 && fread(buf, 1, (size_t)sz, fp) != (size_t)sz) {
        free(buf);
        fclose(fp);
        return NULL;
    }
    fclose(fp);
    *out_len = (size_t)sz;
    return buf;
}

static int test_base_and_errors(void) {
    ilp1_point pts1[2] = {{10.0f, 20.0f, 0.7f}, {80.0f, 45.0f, 0.8f}};
    ilp1_point pts2[2] = {{12.0f, 90.0f, 0.6f}, {95.0f, 110.0f, 0.9f}};
    ilp1_point pts3[2] = {{30.0f, 30.0f, 0.5f}, {60.0f, 60.0f, 0.5f}};
    ilp1_stroke s_in[2];
    ilp1_text_block tb_in[1];
    ilp1_tombstone tm_in[1];
    ilp1_page page_a, dec, page_b, merged_ab, merged_ba;
    uint8_t *raw_a = NULL, *raw_ab = NULL, *raw_ba = NULL;
    size_t len_a = 0, len_ab = 0, len_ba = 0;

    memset(s_in, 0, sizeof(s_in));
    s_in[0].id_high = 10; s_in[0].id_low = 1; s_in[0].created_hlc_ms = 1000;
    s_in[0].argb_color = 0xFF1E293Bu; s_in[0].base_width_pt = 2.4f;
    s_in[0].flags = ((uint32_t)ILP1_BRUSH_BALLPOINT << ILP1_STROKE_BRUSH_SHIFT);
    s_in[0].points = pts1; s_in[0].point_count = 2;

    s_in[1].id_high = 10; s_in[1].id_low = 2; s_in[1].created_hlc_ms = 1100;
    s_in[1].argb_color = 0x55FACC15u; s_in[1].base_width_pt = 12.0f;
    s_in[1].flags = ILP1_STROKE_FLAG_HIGHLIGHTER | ((uint32_t)ILP1_BRUSH_PENCIL << ILP1_STROKE_BRUSH_SHIFT);
    s_in[1].points = pts2; s_in[1].point_count = 2;

    memset(tb_in, 0, sizeof(tb_in));
    tb_in[0].id_high = 20; tb_in[0].id_low = 1; tb_in[0].updated_hlc_ms = 1500;
    tb_in[0].x = 24.0f; tb_in[0].y = 60.0f; tb_in[0].width = 200.0f; tb_in[0].font_size_pt = 15.0f;
    tb_in[0].argb_color = 0xFF262420u;
    tb_in[0].text = "Hello Silex!";
    tb_in[0].text_len = (uint32_t)strlen(tb_in[0].text);

    tm_in[0].target_id_high = 99; tm_in[0].target_id_low = 1; tm_in[0].deleted_hlc_ms = 900;

    ilp1_page_init(&page_a);
    page_a.strokes = s_in; page_a.stroke_count = 2;
    page_a.text_blocks = tb_in; page_a.text_block_count = 1;
    page_a.tombstones = tm_in; page_a.tombstone_count = 1;

    /* 1. Encode -> Decode byte-exact round-trip & zero-overhead single layer (no LAYR) */
    CHECK(!ilp1_page_has_non_default_layers(&page_a));
    CHECK(ilp1_encode(&page_a, &raw_a, &len_a) == ILP1_OK);
    CHECK(len_a > ILP1_HEADER_SIZE);
    CHECK(find_tag(raw_a, len_a, "LAYR") == (size_t)-1);
    CHECK(ilp1_decode(raw_a, len_a, &dec) == ILP1_OK);
    CHECK(dec.stroke_count == 2);
    CHECK(dec.strokes[0].flags == ((uint32_t)ILP1_BRUSH_BALLPOINT << ILP1_STROKE_BRUSH_SHIFT));
    CHECK(dec.strokes[1].flags == (ILP1_STROKE_FLAG_HIGHLIGHTER | ((uint32_t)ILP1_BRUSH_PENCIL << ILP1_STROKE_BRUSH_SHIFT)));
    CHECK(dec.strokes[0].points[1].x == 80.0f);
    CHECK(dec.text_block_count == 1 && strcmp(dec.text_blocks[0].text, "Hello Silex!") == 0);
    CHECK(dec.tombstone_count == 1 && dec.tombstones[0].deleted_hlc_ms == 900);
    CHECK(dec.layer_count == 0 && dec.layer_tombstone_count == 0);
    CHECK(dec.strokes[0].layer_id_high == 0 && dec.strokes[0].layer_id_low == 0);

    /* 2. Error codes: INVALID_ARG, BUFFER_TOO_SMALL, TRUNCATED, BAD_MAGIC, UNSUPPORTED_VERSION, LIMIT_EXCEEDED */
    {
        ilp1_page bad, invalid_p;
        uint8_t bogus[40];
        uint8_t small_buf[16];
        uint8_t *mut = (uint8_t *)malloc(len_a);
        size_t sz = 0;
        CHECK(mut != NULL);

        /* ILP1_ERR_INVALID_ARG */
        CHECK(ilp1_decode(NULL, len_a, &bad) == ILP1_ERR_INVALID_ARG);
        CHECK(ilp1_decode(raw_a, len_a, NULL) == ILP1_ERR_INVALID_ARG);
        CHECK(ilp1_encoded_size(NULL, &sz) == ILP1_ERR_INVALID_ARG);
        CHECK(ilp1_encoded_size(&page_a, NULL) == ILP1_ERR_INVALID_ARG);
        CHECK(ilp1_encode_to(&page_a, NULL, len_a, &sz) == ILP1_ERR_INVALID_ARG);
        CHECK(ilp1_encode(&page_a, NULL, &sz) == ILP1_ERR_INVALID_ARG);
        CHECK(ilp1_merge(NULL, &page_a, &bad) == ILP1_ERR_INVALID_ARG);
        CHECK(ilp1_merge(&page_a, NULL, &bad) == ILP1_ERR_INVALID_ARG);
        CHECK(ilp1_merge(&page_a, &page_a, NULL) == ILP1_ERR_INVALID_ARG);

        ilp1_page_init(&invalid_p);
        invalid_p.stroke_count = 1; invalid_p.strokes = NULL;
        CHECK(ilp1_encoded_size(&invalid_p, &sz) == ILP1_ERR_INVALID_ARG);
        CHECK(ilp1_merge(&invalid_p, &page_a, &bad) == ILP1_ERR_INVALID_ARG);
        ilp1_page_init(&invalid_p);
        invalid_p.layer_count = 1; invalid_p.layers = NULL;
        CHECK(ilp1_encoded_size(&invalid_p, &sz) == ILP1_ERR_INVALID_ARG);
        CHECK(ilp1_merge(&invalid_p, &page_a, &bad) == ILP1_ERR_INVALID_ARG);

        /* ILP1_ERR_BUFFER_TOO_SMALL */
        CHECK(ilp1_encoded_size(&page_a, &sz) == ILP1_OK && sz == len_a);
        CHECK(ilp1_encode_to(&page_a, small_buf, sizeof(small_buf), &sz) == ILP1_ERR_BUFFER_TOO_SMALL);
        CHECK(ilp1_encode_to(&page_a, mut, len_a - 1u, &sz) == ILP1_ERR_BUFFER_TOO_SMALL);

        /* ILP1_ERR_TRUNCATED & ILP1_ERR_BAD_MAGIC */
        memset(bogus, 0, sizeof(bogus));
        CHECK(ilp1_decode(raw_a, 10, &bad) == ILP1_ERR_TRUNCATED);
        CHECK(ilp1_decode(bogus, sizeof(bogus), &bad) == ILP1_ERR_BAD_MAGIC);
        CHECK(ilp1_decode(raw_a, len_a - 1u, &bad) == ILP1_ERR_TRUNCATED);

        /* ILP1_ERR_UNSUPPORTED_VERSION */
        memcpy(mut, raw_a, len_a);
        patch_u32(mut, 4u, 2u);
        CHECK(ilp1_decode(mut, len_a, &bad) == ILP1_ERR_UNSUPPORTED_VERSION);

        /* ILP1_ERR_LIMIT_EXCEEDED: strokeCount, textBlockCount, tombstoneCount, pointCount, utf8Len */
        memcpy(mut, raw_a, len_a);
        patch_u32(mut, 24u, ILP1_MAX_STROKES + 1u);
        CHECK(ilp1_decode(mut, len_a, &bad) == ILP1_ERR_LIMIT_EXCEEDED);

        memcpy(mut, raw_a, len_a);
        patch_u32(mut, 28u, ILP1_MAX_TEXT_BLOCKS + 1u);
        CHECK(ilp1_decode(mut, len_a, &bad) == ILP1_ERR_LIMIT_EXCEEDED);

        memcpy(mut, raw_a, len_a);
        patch_u32(mut, 32u, ILP1_MAX_TOMBSTONES + 1u);
        CHECK(ilp1_decode(mut, len_a, &bad) == ILP1_ERR_LIMIT_EXCEEDED);

        memcpy(mut, raw_a, len_a);
        patch_u32(mut, ILP1_HEADER_SIZE + 52u, ILP1_MAX_POINTS + 1u);
        CHECK(ilp1_decode(mut, len_a, &bad) == ILP1_ERR_LIMIT_EXCEEDED);

        {
            size_t tb_off = ILP1_HEADER_SIZE + 2u * (ILP1_STROKE_HEADER_SIZE + 2u * ILP1_POINT_SIZE);
            memcpy(mut, raw_a, len_a);
            patch_u32(mut, tb_off + 44u, ILP1_MAX_TEXT_BYTES + 1u);
            CHECK(ilp1_decode(mut, len_a, &bad) == ILP1_ERR_LIMIT_EXCEEDED);
        }

        /* 3. Non-finite & out-of-bounds float coordinates across page, stroke, point, text block */
        /* NaN page_width_pt */
        memcpy(mut, raw_a, len_a);
        patch_f32_bits(mut, 8u, 0x7FC00000u);
        CHECK(ilp1_decode(mut, len_a, &bad) == ILP1_ERR_INVALID_DATA);
        /* +Inf page_height_pt */
        memcpy(mut, raw_a, len_a);
        patch_f32_bits(mut, 12u, 0x7F800000u);
        CHECK(ilp1_decode(mut, len_a, &bad) == ILP1_ERR_INVALID_DATA);
        /* Out-of-bounds page_width_pt > 8192 */
        memcpy(mut, raw_a, len_a);
        patch_f32(mut, 8u, 99999.0f);
        CHECK(ilp1_decode(mut, len_a, &bad) == ILP1_ERR_INVALID_DATA);
        /* NaN stroke base_width_pt */
        memcpy(mut, raw_a, len_a);
        patch_f32_bits(mut, ILP1_HEADER_SIZE + 28u, 0x7FC00000u);
        CHECK(ilp1_decode(mut, len_a, &bad) == ILP1_ERR_INVALID_DATA);
        /* +Inf stroke offset_x */
        memcpy(mut, raw_a, len_a);
        patch_f32_bits(mut, ILP1_HEADER_SIZE + 36u, 0x7F800000u);
        CHECK(ilp1_decode(mut, len_a, &bad) == ILP1_ERR_INVALID_DATA);
        /* Out-of-range stroke offset_y */
        memcpy(mut, raw_a, len_a);
        patch_f32(mut, ILP1_HEADER_SIZE + 40u, -100001.0f);
        CHECK(ilp1_decode(mut, len_a, &bad) == ILP1_ERR_INVALID_DATA);
        /* NaN point.x */
        memcpy(mut, raw_a, len_a);
        patch_f32_bits(mut, ILP1_HEADER_SIZE + ILP1_STROKE_HEADER_SIZE, 0x7FC00000u);
        CHECK(ilp1_decode(mut, len_a, &bad) == ILP1_ERR_INVALID_DATA);
        /* Out-of-range point.y */
        memcpy(mut, raw_a, len_a);
        patch_f32(mut, ILP1_HEADER_SIZE + ILP1_STROKE_HEADER_SIZE + 4u, 100001.0f);
        CHECK(ilp1_decode(mut, len_a, &bad) == ILP1_ERR_INVALID_DATA);
        /* -Inf point.pressure */
        memcpy(mut, raw_a, len_a);
        patch_f32_bits(mut, ILP1_HEADER_SIZE + ILP1_STROKE_HEADER_SIZE + 8u, 0xFF800000u);
        CHECK(ilp1_decode(mut, len_a, &bad) == ILP1_ERR_INVALID_DATA);
        /* Non-finite text block x, y, width, font_size_pt */
        {
            size_t tb_off = ILP1_HEADER_SIZE + 2u * (ILP1_STROKE_HEADER_SIZE + 2u * ILP1_POINT_SIZE);
            memcpy(mut, raw_a, len_a);
            patch_f32_bits(mut, tb_off + 24u, 0x7F800000u);
            CHECK(ilp1_decode(mut, len_a, &bad) == ILP1_ERR_INVALID_DATA);
            memcpy(mut, raw_a, len_a);
            patch_f32(mut, tb_off + 28u, 100001.0f);
            CHECK(ilp1_decode(mut, len_a, &bad) == ILP1_ERR_INVALID_DATA);
            memcpy(mut, raw_a, len_a);
            patch_f32_bits(mut, tb_off + 32u, 0x7FC00000u);
            CHECK(ilp1_decode(mut, len_a, &bad) == ILP1_ERR_INVALID_DATA);
            memcpy(mut, raw_a, len_a);
            patch_f32_bits(mut, tb_off + 36u, 0xFF800000u);
            CHECK(ilp1_decode(mut, len_a, &bad) == ILP1_ERR_INVALID_DATA);
        }

        free(mut);
    }

    /* 4. Concurrent CRDT merge + LWW flags copy fix + commutativity + in-place aliasing */
    {
        ilp1_stroke s_b[2];
        ilp1_text_block tb_b[1];
        ilp1_tombstone tm_b[2];

        s_b[0] = s_in[0];
        s_b[0].offset_x = 18.0f; s_b[0].offset_y = -6.0f;
        s_b[0].offset_updated_hlc_ms = 2000;
        s_b[0].argb_color = 0xFFDC2626u;
        s_b[0].flags = ((uint32_t)ILP1_BRUSH_BRUSH << ILP1_STROKE_BRUSH_SHIFT); /* Changed brush variant */

        memset(&s_b[1], 0, sizeof(s_b[1]));
        s_b[1].id_high = 10; s_b[1].id_low = 3; s_b[1].created_hlc_ms = 1200;
        s_b[1].argb_color = 0xFF2563EBu; s_b[1].base_width_pt = 2.0f;
        s_b[1].points = pts3; s_b[1].point_count = 2;

        tb_b[0] = tb_in[0];
        tb_b[0].updated_hlc_ms = 2500;
        tb_b[0].text = "Updated on iPad!";
        tb_b[0].text_len = (uint32_t)strlen(tb_b[0].text);

        tm_b[0].target_id_high = 99; tm_b[0].target_id_low = 1; tm_b[0].deleted_hlc_ms = 1800;
        tm_b[1].target_id_high = 10; tm_b[1].target_id_low = 2; tm_b[1].deleted_hlc_ms = 2100;

        ilp1_page_init(&page_b);
        page_b.strokes = s_b; page_b.stroke_count = 2;
        page_b.text_blocks = tb_b; page_b.text_block_count = 1;
        page_b.tombstones = tm_b; page_b.tombstone_count = 2;

        CHECK(ilp1_merge(&page_a, &page_b, &merged_ab) == ILP1_OK);
        CHECK(ilp1_merge(&page_b, &page_a, &merged_ba) == ILP1_OK);

        CHECK(merged_ab.stroke_count == 2);
        CHECK(merged_ab.strokes[0].id_low == 1 && merged_ab.strokes[0].offset_x == 18.0f &&
              merged_ab.strokes[0].argb_color == 0xFFDC2626u);
        /* Verify rival flags ARE copied when rival stroke wins LWW */
        CHECK(merged_ab.strokes[0].flags == ((uint32_t)ILP1_BRUSH_BRUSH << ILP1_STROKE_BRUSH_SHIFT));
        CHECK(merged_ba.strokes[0].flags == ((uint32_t)ILP1_BRUSH_BRUSH << ILP1_STROKE_BRUSH_SHIFT));
        CHECK(merged_ab.strokes[1].id_low == 3);
        CHECK(merged_ab.text_block_count == 1 && strcmp(merged_ab.text_blocks[0].text, "Updated on iPad!") == 0);
        CHECK(merged_ab.tombstone_count == 2);
        CHECK(merged_ab.layer_count == 0 && merged_ab.layer_tombstone_count == 0);

        CHECK(ilp1_encode(&merged_ab, &raw_ab, &len_ab) == ILP1_OK);
        CHECK(ilp1_encode(&merged_ba, &raw_ba, &len_ba) == ILP1_OK);
        CHECK(find_tag(raw_ab, len_ab, "LAYR") == (size_t)-1);
        CHECK(len_ab == len_ba && memcmp(raw_ab, raw_ba, len_ab) == 0);

        /* In-place merge aliasing test */
        CHECK(ilp1_merge(&dec, &page_b, &dec) == ILP1_OK);
        CHECK(dec.stroke_count == 2 && dec.tombstone_count == 2);
        CHECK(dec.strokes[0].flags == ((uint32_t)ILP1_BRUSH_BRUSH << ILP1_STROKE_BRUSH_SHIFT));
    }

    /* 5. Equal-HLC deterministic tie-breakers (base_width_pt & flags-only tie-break) */
    {
        ilp1_stroke sa = s_in[0], sb = s_in[0];
        ilp1_page pa, pb, m1, m2;
        uint8_t *b1 = NULL, *b2 = NULL;
        size_t l1 = 0, l2 = 0;

        sa.offset_updated_hlc_ms = 5000; sa.offset_x = 12.0f; sa.base_width_pt = 2.0f;
        sb.offset_updated_hlc_ms = 5000; sb.offset_x = 12.0f; sb.base_width_pt = 3.5f;
        ilp1_page_init(&pa); pa.strokes = &sa; pa.stroke_count = 1;
        ilp1_page_init(&pb); pb.strokes = &sb; pb.stroke_count = 1;
        CHECK(ilp1_merge(&pa, &pb, &m1) == ILP1_OK);
        CHECK(ilp1_merge(&pb, &pa, &m2) == ILP1_OK);
        CHECK(m1.strokes[0].base_width_pt == 3.5f && m2.strokes[0].base_width_pt == 3.5f);
        CHECK(ilp1_encode(&m1, &b1, &l1) == ILP1_OK);
        CHECK(ilp1_encode(&m2, &b2, &l2) == ILP1_OK);
        CHECK(l1 == l2 && memcmp(b1, b2, l1) == 0);
        ilp1_free(b1); ilp1_free(b2);
        ilp1_page_free(&m1); ilp1_page_free(&m2);

        /* Flags-only tie-break at identical offset_updated_hlc_ms & geometry */
        sa = s_in[0]; sb = s_in[0];
        sa.offset_updated_hlc_ms = 7000; sa.flags = ((uint32_t)ILP1_BRUSH_FOUNTAIN << ILP1_STROKE_BRUSH_SHIFT);
        sb.offset_updated_hlc_ms = 7000; sb.flags = ((uint32_t)ILP1_BRUSH_PENCIL << ILP1_STROKE_BRUSH_SHIFT) | ILP1_STROKE_FLAG_HIGHLIGHTER;
        ilp1_page_init(&pa); pa.strokes = &sa; pa.stroke_count = 1;
        ilp1_page_init(&pb); pb.strokes = &sb; pb.stroke_count = 1;
        CHECK(ilp1_merge(&pa, &pb, &m1) == ILP1_OK);
        CHECK(ilp1_merge(&pb, &pa, &m2) == ILP1_OK);
        CHECK(m1.strokes[0].flags == sb.flags && m2.strokes[0].flags == sb.flags);
        CHECK(ilp1_encode(&m1, &b1, &l1) == ILP1_OK);
        CHECK(ilp1_encode(&m2, &b2, &l2) == ILP1_OK);
        CHECK(l1 == l2 && memcmp(b1, b2, l1) == 0);
        ilp1_free(b1); ilp1_free(b2);
        ilp1_page_free(&m1); ilp1_page_free(&m2);
    }

    /* 6. TextBlock tombstone resurrection boundary (deleted_hlc_ms < updated_hlc_ms vs >=) */
    {
        ilp1_text_block tbs[3];
        ilp1_tombstone tms[3];
        ilp1_page pa, pb, mab, mba;
        uint8_t *b1 = NULL, *b2 = NULL;
        size_t l1 = 0, l2 = 0;

        memset(tbs, 0, sizeof(tbs));
        /* (30, 1): deleted_hlc_ms (1500) == updated_hlc_ms (1500) -> DROPPED */
        tbs[0].id_high = 30; tbs[0].id_low = 1; tbs[0].updated_hlc_ms = 1500;
        tbs[0].x = 10; tbs[0].y = 10; tbs[0].width = 100; tbs[0].font_size_pt = 15; tbs[0].argb_color = 0xFF000000u;
        tbs[0].text = "equal"; tbs[0].text_len = 5;
        /* (30, 2): deleted_hlc_ms (1501) > updated_hlc_ms (1500) -> DROPPED */
        tbs[1] = tbs[0]; tbs[1].id_low = 2; tbs[1].text = "older"; tbs[1].text_len = 5;
        /* (30, 3): deleted_hlc_ms (1499) < updated_hlc_ms (1500) -> RESURRECTED */
        tbs[2] = tbs[0]; tbs[2].id_low = 3; tbs[2].text = "alive"; tbs[2].text_len = 5;

        tms[0].target_id_high = 30; tms[0].target_id_low = 1; tms[0].deleted_hlc_ms = 1500;
        tms[1].target_id_high = 30; tms[1].target_id_low = 2; tms[1].deleted_hlc_ms = 1501;
        tms[2].target_id_high = 30; tms[2].target_id_low = 3; tms[2].deleted_hlc_ms = 1499;

        ilp1_page_init(&pa); pa.text_blocks = tbs; pa.text_block_count = 3;
        ilp1_page_init(&pb); pb.tombstones = tms; pb.tombstone_count = 3;

        CHECK(ilp1_merge(&pa, &pb, &mab) == ILP1_OK);
        CHECK(ilp1_merge(&pb, &pa, &mba) == ILP1_OK);
        CHECK(mab.text_block_count == 1 && mab.text_blocks[0].id_low == 3 &&
              strcmp(mab.text_blocks[0].text, "alive") == 0);
        CHECK(ilp1_encode(&mab, &b1, &l1) == ILP1_OK);
        CHECK(ilp1_encode(&mba, &b2, &l2) == ILP1_OK);
        CHECK(l1 == l2 && memcmp(b1, b2, l1) == 0);
        ilp1_free(b1); ilp1_free(b2);
        ilp1_page_free(&mab); ilp1_page_free(&mba);
    }

    ilp1_free(raw_a);
    ilp1_free(raw_ab);
    ilp1_free(raw_ba);
    ilp1_page_free(&dec);
    ilp1_page_free(&merged_ab);
    ilp1_page_free(&merged_ba);
    return 0;
}

static int test_layr_roundtrip_and_errors(void) {
    ilp1_point pts[2] = {{10.0f, 20.0f, 0.6f}, {30.0f, 40.0f, 0.8f}};
    ilp1_stroke strokes[2];
    ilp1_layer layers[3];
    ilp1_tombstone ltombs[1];
    ilp1_page pg, dec;
    uint8_t *raw = NULL, *reenc = NULL;
    size_t len = 0, relen = 0, ext = 0, n;

    memset(strokes, 0, sizeof(strokes));
    strokes[0].id_high = 1; strokes[0].id_low = 1; strokes[0].created_hlc_ms = 100;
    strokes[0].argb_color = 0xFF112233u; strokes[0].base_width_pt = 2.0f;
    strokes[0].points = pts; strokes[0].point_count = 2;
    strokes[0].layer_id_high = 0; strokes[0].layer_id_low = 0; /* default layer -> omitted from bindings */

    strokes[1].id_high = 1; strokes[1].id_low = 2; strokes[1].created_hlc_ms = 200;
    strokes[1].argb_color = 0xFF445566u; strokes[1].base_width_pt = 3.0f;
    strokes[1].flags = ((uint32_t)ILP1_BRUSH_PENCIL << ILP1_STROKE_BRUSH_SHIFT);
    strokes[1].points = pts; strokes[1].point_count = 2;
    strokes[1].layer_id_high = 11; strokes[1].layer_id_low = 12; /* bound to top layer */

    /* Intentionally supply out-of-order layers so encoder must sort deterministically by order_key */
    ilp1_layer_init(&layers[0]);
    layers[0].id_high = 11; layers[0].id_low = 12;
    layers[0].opacity = 0.5f; layers[0].visible = true; layers[0].locked = true;
    layers[0].blend_mode = ILP1_BLEND_MULTIPLY;
    layers[0].created_hlc_ms = 100; layers[0].props_updated_hlc_ms = 110; layers[0].order_updated_hlc_ms = 120;
    layers[0].name = "Ink & shade"; layers[0].name_len = (uint32_t)strlen(layers[0].name);
    layers[0].order_key = "b"; layers[0].order_key_len = 1;

    ilp1_layer_init(&layers[1]);
    layers[1].id_high = 0; layers[1].id_low = 0;
    layers[1].name = "\xE7\xB4\x99"; layers[1].name_len = 3; /* UTF-8 "紙" */
    layers[1].order_key = "a"; layers[1].order_key_len = 1;

    ilp1_layer_init(&layers[2]);
    layers[2].id_high = 21; layers[2].id_low = 22;
    layers[2].opacity = 0.25f; layers[2].visible = false; layers[2].locked = false;
    layers[2].blend_mode = ILP1_BLEND_NORMAL;
    layers[2].created_hlc_ms = 150; layers[2].props_updated_hlc_ms = 160; layers[2].order_updated_hlc_ms = 170;
    layers[2].name = "HiddenGuide"; layers[2].name_len = (uint32_t)strlen(layers[2].name);
    layers[2].order_key = "c"; layers[2].order_key_len = 1;

    ltombs[0].target_id_high = 15; ltombs[0].target_id_low = 16; ltombs[0].deleted_hlc_ms = 200;

    ilp1_page_init(&pg);
    pg.page_width_pt = 595.0f; pg.page_height_pt = 842.0f;
    pg.paper_style = ILP1_PAPER_RULED; pg.bg_argb = 0xFFFAF3E0u;
    pg.strokes = strokes; pg.stroke_count = 2;
    pg.layers = layers; pg.layer_count = 3;
    pg.layer_tombstones = ltombs; pg.layer_tombstone_count = 1;

    CHECK(ilp1_page_has_non_default_layers(&pg));
    CHECK(ilp1_encode(&pg, &raw, &len) == ILP1_OK);
    ext = find_tag(raw, len, "LAYR");
    CHECK(ext != (size_t)-1);
    /* Verify exact LAYR header counts: version=1, layers=3, tombstones=1, bindings=1 */
    CHECK(ilp1__u32(raw + ext + 4u) == 1u);
    CHECK(ilp1__u32(raw + ext + 8u) == 3u);
    CHECK(ilp1__u32(raw + ext + 12u) == 1u);
    CHECK(ilp1__u32(raw + ext + 16u) == 1u);

    /* Exact semantic & byte round-trip */
    CHECK(ilp1_decode(raw, len, &dec) == ILP1_OK);
    CHECK(dec.layer_count == 3);
    CHECK(dec.layers[0].id_high == 0 && strcmp(dec.layers[0].name, "\xE7\xB4\x99") == 0);
    CHECK(dec.layers[1].id_high == 11 && dec.layers[1].id_low == 12);
    CHECK(dec.layers[1].opacity == 0.5f && dec.layers[1].visible == true && dec.layers[1].locked == true);
    CHECK(dec.layers[1].blend_mode == ILP1_BLEND_MULTIPLY);
    CHECK(dec.layers[1].created_hlc_ms == 100 && dec.layers[1].props_updated_hlc_ms == 110 &&
          dec.layers[1].order_updated_hlc_ms == 120);
    CHECK(dec.layers[2].id_high == 21 && dec.layers[2].visible == false && dec.layers[2].opacity == 0.25f);
    CHECK(dec.layer_tombstone_count == 1 && dec.layer_tombstones[0].target_id_high == 15 &&
          dec.layer_tombstones[0].deleted_hlc_ms == 200);
    CHECK(dec.strokes[0].layer_id_high == 0 && dec.strokes[0].layer_id_low == 0);
    CHECK(dec.strokes[1].layer_id_high == 11 && dec.strokes[1].layer_id_low == 12);

    CHECK(ilp1_encode(&dec, &reenc, &relen) == ILP1_OK);
    CHECK(relen == len && memcmp(reenc, raw, len) == 0);
    ilp1_free(reenc);
    ilp1_page_free(&dec);

    /* Legacy base ILP1 prefix (without LAYR) decodes cleanly with 0 layers */
    CHECK(ilp1_decode(raw, ext, &dec) == ILP1_OK);
    CHECK(dec.stroke_count == 2 && dec.layer_count == 0 && dec.layer_tombstone_count == 0);
    CHECK(dec.strokes[1].layer_id_high == 0 && dec.strokes[1].layer_id_low == 0);
    ilp1_page_free(&dec);

    /* Forward compatibility: unknown trailing chunk tag is ignored cleanly */
    {
        uint8_t *fut = (uint8_t *)malloc(ext + 8u);
        CHECK(fut != NULL);
        memcpy(fut, raw, ext);
        memcpy(fut + ext, "FUTR\x01\x02\x03\x04", 8u);
        CHECK(ilp1_decode(fut, ext + 8u, &dec) == ILP1_OK);
        CHECK(dec.layer_count == 0 && dec.stroke_count == 2);
        ilp1_page_free(&dec);
        free(fut);
    }

    /* Every truncation inside recognized LAYR prefix ("L", "LA", "LAY", ..., len-1) MUST fail */
    for (n = ext + 1u; n < len; ++n) {
        ilp1_page bad;
        CHECK(ilp1_decode(raw, n, &bad) == ILP1_ERR_TRUNCATED);
    }

    /* LAYR version, count limits, name/orderKey bounds, invalid binding index, opacity normalization */
    {
        ilp1_page bad;
        uint8_t *mut = (uint8_t *)malloc(len);
        CHECK(mut != NULL);

        /* Bad LAYR version = 2 */
        memcpy(mut, raw, len);
        patch_u32(mut, ext + 4u, 2u);
        CHECK(ilp1_decode(mut, len, &bad) == ILP1_ERR_UNSUPPORTED_VERSION);

        /* layerCount > 512 */
        memcpy(mut, raw, len);
        patch_u32(mut, ext + 8u, ILP1_MAX_LAYERS + 1u);
        CHECK(ilp1_decode(mut, len, &bad) == ILP1_ERR_LIMIT_EXCEEDED);

        /* layerTombstoneCount > 4096 */
        memcpy(mut, raw, len);
        patch_u32(mut, ext + 12u, ILP1_MAX_LAYER_TOMBSTONES + 1u);
        CHECK(ilp1_decode(mut, len, &bad) == ILP1_ERR_LIMIT_EXCEEDED);

        /* bindCount > strokeCount */
        memcpy(mut, raw, len);
        patch_u32(mut, ext + 16u, 3u);
        CHECK(ilp1_decode(mut, len, &bad) == ILP1_ERR_LIMIT_EXCEEDED);

        /* Layer 0 nameLen > 256 (at ext + 20 + 48) */
        memcpy(mut, raw, len);
        patch_u32(mut, ext + 20u + 48u, ILP1_MAX_LAYER_NAME_BYTES + 1u);
        CHECK(ilp1_decode(mut, len, &bad) == ILP1_ERR_LIMIT_EXCEEDED);

        /* Binding strokeIndex >= strokeCount (at len - 20) */
        memcpy(mut, raw, len);
        patch_u32(mut, len - ILP1_LAYR_BINDING_SIZE, 99u);
        CHECK(ilp1_decode(mut, len, &bad) == ILP1_ERR_INVALID_DATA);

        /* Non-finite layer opacity normalizes to 1.0f; unknown blendMode falls back to Normal */
        memcpy(mut, raw, len);
        patch_f32_bits(mut, ext + 20u + 16u, 0x7FC00000u); /* NaN opacity on layer 0 */
        patch_u32(mut, ext + 20u + 20u, ILP1_LAYER_FLAG_VISIBLE | (9u << ILP1_LAYER_BLEND_SHIFT));
        CHECK(ilp1_decode(mut, len, &dec) == ILP1_OK);
        CHECK(dec.layers[0].opacity == 1.0f && dec.layers[0].blend_mode == ILP1_BLEND_NORMAL);
        ilp1_page_free(&dec);

        free(mut);
    }

    ilp1_free(raw);
    return 0;
}

static int test_layr_crdt_merge(void) {
    ilp1_point pts[2] = {{15.0f, 25.0f, 0.7f}, {75.0f, 85.0f, 0.9f}};
    ilp1_stroke sa[2], sb[3];
    ilp1_layer la[3], lb[4];
    ilp1_tombstone lta[1], ltb[1];
    ilp1_page pa, pb, mab, mba, aliased_a, aliased_b;
    uint8_t *raw_ab = NULL, *raw_ba = NULL, *raw_aa = NULL, *raw_bb = NULL;
    size_t len_ab = 0, len_ba = 0, len_aa = 0, len_bb = 0;

    /* Peer A:
     *  - Layer 0 (0,0) "Base" order="000000"
     *  - Layer 2 (20,2) props updated at 500 ("Shadows", opacity=0.45, visible=false, locked=true, Multiply),
     *                   order updated at 100 ("000100")
     *  - Layer 3 (30,3) deleted via layer tombstone at 600
     *  - Layer 5 (50,5) created at 700 (resurrects past tombstone at 650!)
     *  - Stroke (1,1) bound to (20,2), offset_updated_hlc_ms=100
     *  - Stroke (1,2) bound to (99,99) — missing layer ID -> must be rescued! */
    ilp1_layer_init(&la[0]);
    la[0].id_high = 0; la[0].id_low = 0; la[0].created_hlc_ms = 10;
    la[0].name = "Base"; la[0].name_len = 4; la[0].order_key = "000000"; la[0].order_key_len = 6;

    ilp1_layer_init(&la[1]);
    la[1].id_high = 20; la[1].id_low = 2; la[1].created_hlc_ms = 100;
    la[1].opacity = 0.45f; la[1].visible = false; la[1].locked = true; la[1].blend_mode = ILP1_BLEND_MULTIPLY;
    la[1].props_updated_hlc_ms = 500; la[1].order_updated_hlc_ms = 100;
    la[1].name = "Shadows"; la[1].name_len = 7; la[1].order_key = "000100"; la[1].order_key_len = 6;

    ilp1_layer_init(&la[2]);
    la[2].id_high = 50; la[2].id_low = 5; la[2].created_hlc_ms = 700;
    la[2].props_updated_hlc_ms = 700; la[2].order_updated_hlc_ms = 700;
    la[2].name = "Resurrected"; la[2].name_len = 11; la[2].order_key = "000300"; la[2].order_key_len = 6;

    lta[0].target_id_high = 30; lta[0].target_id_low = 3; lta[0].deleted_hlc_ms = 600;

    memset(sa, 0, sizeof(sa));
    sa[0].id_high = 1; sa[0].id_low = 1; sa[0].created_hlc_ms = 100;
    sa[0].argb_color = 0xFF000000u; sa[0].base_width_pt = 2.0f;
    sa[0].offset_updated_hlc_ms = 100;
    sa[0].layer_id_high = 20; sa[0].layer_id_low = 2;
    sa[0].points = pts; sa[0].point_count = 2;

    sa[1].id_high = 1; sa[1].id_low = 2; sa[1].created_hlc_ms = 150;
    sa[1].argb_color = 0xFF16A34Au; sa[1].base_width_pt = 2.5f;
    sa[1].layer_id_high = 99; sa[1].layer_id_low = 99; /* Orphan layer ID -> rescued */
    sa[1].points = pts; sa[1].point_count = 2;

    /* Peer B:
     *  - Layer 0 (0,0) "Base" order="000000"
     *  - Layer 2 (20,2) older props (200, "OldName", opacity=0.9, visible=true, locked=false, Normal),
     *                   NEWER order (800, "000050") -> order wins while Peer A's props win!
     *  - Layer 3 (30,3) created at 600 (== tombstone 600 -> dropped!)
     *  - Layer 4 (40,4) new layer added concurrently on Peer B
     *  - Layer tombstone for (50,5) at 650 (< created 700 -> Layer 5 survives!)
     *  - Stroke (1,1) re-bound to (40,4) at offset_updated_hlc_ms=900 (wins LWW!)
     *  - Stroke (1,3) new stroke on Layer 4 (40,4) */
    ilp1_layer_init(&lb[0]);
    lb[0] = la[0];

    ilp1_layer_init(&lb[1]);
    lb[1].id_high = 20; lb[1].id_low = 2; lb[1].created_hlc_ms = 100;
    lb[1].opacity = 0.9f; lb[1].visible = true; lb[1].locked = false; lb[1].blend_mode = ILP1_BLEND_NORMAL;
    lb[1].props_updated_hlc_ms = 200; lb[1].order_updated_hlc_ms = 800;
    lb[1].name = "OldName"; lb[1].name_len = 7; lb[1].order_key = "000050"; lb[1].order_key_len = 6;

    ilp1_layer_init(&lb[2]);
    lb[2].id_high = 30; lb[2].id_low = 3; lb[2].created_hlc_ms = 600;
    lb[2].name = "DeletedExactBoundary"; lb[2].name_len = 20; lb[2].order_key = "000150"; lb[2].order_key_len = 6;

    ilp1_layer_init(&lb[3]);
    lb[3].id_high = 40; lb[3].id_low = 4; lb[3].created_hlc_ms = 300;
    lb[3].props_updated_hlc_ms = 300; lb[3].order_updated_hlc_ms = 300;
    lb[3].name = "PeerBInk"; lb[3].name_len = 8; lb[3].order_key = "000200"; lb[3].order_key_len = 6;

    ltb[0].target_id_high = 50; ltb[0].target_id_low = 5; ltb[0].deleted_hlc_ms = 650;

    memset(sb, 0, sizeof(sb));
    sb[0] = sa[0];
    sb[0].offset_updated_hlc_ms = 900;
    sb[0].layer_id_high = 40; sb[0].layer_id_low = 4;

    sb[1].id_high = 1; sb[1].id_low = 3; sb[1].created_hlc_ms = 300;
    sb[1].argb_color = 0xFF2563EBu; sb[1].base_width_pt = 3.0f;
    sb[1].layer_id_high = 40; sb[1].layer_id_low = 4;
    sb[1].points = pts; sb[1].point_count = 2;

    ilp1_page_init(&pa);
    pa.strokes = sa; pa.stroke_count = 2;
    pa.layers = la; pa.layer_count = 3;
    pa.layer_tombstones = lta; pa.layer_tombstone_count = 1;

    ilp1_page_init(&pb);
    pb.strokes = sb; pb.stroke_count = 2;
    pb.layers = lb; pb.layer_count = 4;
    pb.layer_tombstones = ltb; pb.layer_tombstone_count = 1;

    CHECK(ilp1_merge(&pa, &pb, &mab) == ILP1_OK);
    CHECK(ilp1_merge(&pb, &pa, &mba) == ILP1_OK);

    /* Expected surviving layers sorted by order_key:
     *  0: (0,0) "Base" ("000000")
     *  1: (20,2) "Shadows" ("000050", opacity=0.45, visible=false, locked=true, Multiply)
     *  2: (40,4) "PeerBInk" ("000200")
     *  3: (50,5) "Resurrected" ("000300")
     *  4: (99,99) rescued ("000400", "Layer 5") */
    CHECK(mab.layer_count == 5);
    CHECK(mab.layers[0].id_high == 0 && mab.layers[0].id_low == 0);
    CHECK(mab.layers[1].id_high == 20 && mab.layers[1].id_low == 2);
    CHECK(strcmp(mab.layers[1].name, "Shadows") == 0);
    CHECK(mab.layers[1].opacity == 0.45f && mab.layers[1].visible == false &&
          mab.layers[1].locked == true && mab.layers[1].blend_mode == ILP1_BLEND_MULTIPLY);
    CHECK(strcmp(mab.layers[1].order_key, "000050") == 0);
    CHECK(mab.layers[2].id_high == 40 && strcmp(mab.layers[2].name, "PeerBInk") == 0);
    CHECK(mab.layers[3].id_high == 50 && strcmp(mab.layers[3].name, "Resurrected") == 0);
    CHECK(mab.layers[4].id_high == 99 && mab.layers[4].id_low == 99 &&
          strcmp(mab.layers[4].name, "Layer 5") == 0 && strcmp(mab.layers[4].order_key, "000400") == 0);
    CHECK(mab.layer_tombstone_count == 2);

    /* Stroke (1,1) adopted Peer B's re-binding to (40,4) via LWW */
    CHECK(mab.stroke_count == 3);
    CHECK(mab.strokes[0].id_low == 1 && mab.strokes[0].layer_id_high == 40 && mab.strokes[0].layer_id_low == 4);
    CHECK(mab.strokes[1].id_low == 2 && mab.strokes[1].layer_id_high == 99 && mab.strokes[1].layer_id_low == 99);
    CHECK(mab.strokes[2].id_low == 3 && mab.strokes[2].layer_id_high == 40 && mab.strokes[2].layer_id_low == 4);

    /* Strict byte-for-byte commutativity */
    CHECK(ilp1_encode(&mab, &raw_ab, &len_ab) == ILP1_OK);
    CHECK(ilp1_encode(&mba, &raw_ba, &len_ba) == ILP1_OK);
    CHECK(len_ab == len_ba && memcmp(raw_ab, raw_ba, len_ab) == 0);

    /* In-place merge aliasing with LAYR */
    CHECK(ilp1_decode(raw_ab, len_ab, &aliased_a) == ILP1_OK);
    CHECK(ilp1_merge(&aliased_a, &pb, &aliased_a) == ILP1_OK);
    CHECK(ilp1_encode(&aliased_a, &raw_aa, &len_aa) == ILP1_OK);
    CHECK(len_aa == len_ab && memcmp(raw_aa, raw_ab, len_ab) == 0);

    CHECK(ilp1_decode(raw_ba, len_ba, &aliased_b) == ILP1_OK);
    CHECK(ilp1_merge(&pa, &aliased_b, &aliased_b) == ILP1_OK);
    CHECK(ilp1_encode(&aliased_b, &raw_bb, &len_bb) == ILP1_OK);
    CHECK(len_bb == len_ab && memcmp(raw_bb, raw_ab, len_ab) == 0);

    /* Equal props_updated_hlc_ms & order_updated_hlc_ms tie-breaker commutativity */
    {
        ilp1_layer ta, tb;
        ilp1_page p1, p2, o1, o2;
        uint8_t *e1 = NULL, *e2 = NULL;
        size_t s1 = 0, s2 = 0;

        ilp1_layer_init(&ta);
        ta.id_high = 77; ta.id_low = 1; ta.created_hlc_ms = 100;
        ta.props_updated_hlc_ms = 500; ta.order_updated_hlc_ms = 500;
        ta.opacity = 0.5f; ta.visible = true; ta.locked = false; ta.blend_mode = ILP1_BLEND_NORMAL;
        ta.name = "Alpha"; ta.name_len = 5; ta.order_key = "000100"; ta.order_key_len = 6;

        ilp1_layer_init(&tb);
        tb.id_high = 77; tb.id_low = 1; tb.created_hlc_ms = 100;
        tb.props_updated_hlc_ms = 500; tb.order_updated_hlc_ms = 500;
        tb.opacity = 0.8f; tb.visible = true; tb.locked = true; tb.blend_mode = ILP1_BLEND_MULTIPLY;
        tb.name = "Beta"; tb.name_len = 4; tb.order_key = "000200"; tb.order_key_len = 6;

        ilp1_page_init(&p1); p1.layers = &ta; p1.layer_count = 1;
        ilp1_page_init(&p2); p2.layers = &tb; p2.layer_count = 1;
        CHECK(ilp1_merge(&p1, &p2, &o1) == ILP1_OK);
        CHECK(ilp1_merge(&p2, &p1, &o2) == ILP1_OK);
        CHECK(strcmp(o1.layers[0].name, "Beta") == 0 && strcmp(o1.layers[0].order_key, "000200") == 0);
        CHECK(ilp1_encode(&o1, &e1, &s1) == ILP1_OK);
        CHECK(ilp1_encode(&o2, &e2, &s2) == ILP1_OK);
        CHECK(s1 == s2 && memcmp(e1, e2, s1) == 0);
        ilp1_free(e1); ilp1_free(e2);
        ilp1_page_free(&o1); ilp1_page_free(&o2);
    }

    /* Legacy single-layer page merged with multi-layer page preserves implicit default layer (0,0) */
    {
        ilp1_page legacy, multi, m1, m2;
        ilp1_layer extra;
        uint8_t *e1 = NULL, *e2 = NULL;
        size_t s1 = 0, s2 = 0;

        ilp1_page_init(&legacy);
        legacy.strokes = &sa[0]; legacy.stroke_count = 1;
        legacy.strokes[0].layer_id_high = 0; legacy.strokes[0].layer_id_low = 0;

        ilp1_layer_init(&extra);
        extra.id_high = 88; extra.id_low = 1; extra.created_hlc_ms = 200;
        extra.name = "Top"; extra.name_len = 3; extra.order_key = "000100"; extra.order_key_len = 6;
        ilp1_page_init(&multi);
        multi.layers = &extra; multi.layer_count = 1;

        CHECK(ilp1_merge(&legacy, &multi, &m1) == ILP1_OK);
        CHECK(ilp1_merge(&multi, &legacy, &m2) == ILP1_OK);
        CHECK(m1.layer_count == 2 && m1.layers[0].id_high == 0 && m1.layers[1].id_high == 88);
        CHECK(ilp1_encode(&m1, &e1, &s1) == ILP1_OK);
        CHECK(ilp1_encode(&m2, &e2, &s2) == ILP1_OK);
        CHECK(s1 == s2 && memcmp(e1, e2, s1) == 0);
        ilp1_free(e1); ilp1_free(e2);
        ilp1_page_free(&m1); ilp1_page_free(&m2);
    }

    ilp1_free(raw_ab); ilp1_free(raw_ba); ilp1_free(raw_aa); ilp1_free(raw_bb);
    ilp1_page_free(&mab); ilp1_page_free(&mba);
    ilp1_page_free(&aliased_a); ilp1_page_free(&aliased_b);
    return 0;
}

static int run_unit_tests(void) {
    if (test_base_and_errors() != 0) return 1;
    if (test_layr_roundtrip_and_errors() != 0) return 1;
    if (test_layr_crdt_merge() != 0) return 1;
    printf("[PASS] ilp1.h pure C99 unit, LAYR & CRDT merge tests succeeded.\n");
    return 0;
}

int main(int argc, char **argv) {
    if (argc == 4 && strcmp(argv[1], "--merge-files") == 0) {
        size_t la = 0, lb = 0, lo = 0;
        uint8_t *ba = read_file(argv[2], &la);
        uint8_t *bb = read_file(argv[3], &lb);
        ilp1_page pa, pb, pm;
        uint8_t *out = NULL;
        CHECK(ba && bb);
        CHECK(ilp1_decode(ba, la, &pa) == ILP1_OK);
        CHECK(ilp1_decode(bb, lb, &pb) == ILP1_OK);
        CHECK(ilp1_merge(&pa, &pb, &pm) == ILP1_OK);
        CHECK(ilp1_encode(&pm, &out, &lo) == ILP1_OK);
        CHECK(write_file(argv[2], out, lo));
        ilp1_free(out);
        ilp1_page_free(&pa);
        ilp1_page_free(&pb);
        ilp1_page_free(&pm);
        free(ba);
        free(bb);
        return 0;
    }
    if (argc == 5 && strcmp(argv[1], "--merge-to") == 0) {
        size_t la = 0, lb = 0, lo = 0;
        uint8_t *ba = read_file(argv[2], &la);
        uint8_t *bb = read_file(argv[3], &lb);
        ilp1_page pa, pb, pm;
        uint8_t *out = NULL;
        CHECK(ba && bb);
        CHECK(ilp1_decode(ba, la, &pa) == ILP1_OK);
        CHECK(ilp1_decode(bb, lb, &pb) == ILP1_OK);
        CHECK(ilp1_merge(&pa, &pb, &pm) == ILP1_OK);
        CHECK(ilp1_encode(&pm, &out, &lo) == ILP1_OK);
        CHECK(write_file(argv[4], out, lo));
        ilp1_free(out);
        ilp1_page_free(&pa);
        ilp1_page_free(&pb);
        ilp1_page_free(&pm);
        free(ba);
        free(bb);
        return 0;
    }
    return run_unit_tests();
}
