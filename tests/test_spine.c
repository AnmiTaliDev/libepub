/*
 * SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: AGPL-3.0-or-later
 */

#include <stdlib.h>
#include "test_harness.h"
#include "../include/epub/epub.h"
#include "../include/epub/epub_spine.h"

static const char *fixture_a = FIXTURE_DIR "/fixture_a.epub";

static void test_spine_not_null(void) {
    epub_err_t err;
    epub_t *epub = epub_open(fixture_a, &err);
    ASSERT_NOT_NULL(epub);
    const epub_spine_t *spine = epub_spine_get(epub);
    ASSERT_NOT_NULL(spine);
    epub_close(epub);
}

static void test_spine_count(void) {
    epub_err_t err;
    epub_t *epub = epub_open(fixture_a, &err);
    ASSERT_NOT_NULL(epub);
    const epub_spine_t *spine = epub_spine_get(epub);
    ASSERT_EQ(epub_spine_count(spine), 1);
    epub_close(epub);
}

static void test_spine_item_idref(void) {
    epub_err_t err;
    epub_t *epub = epub_open(fixture_a, &err);
    ASSERT_NOT_NULL(epub);
    const epub_spine_t *spine = epub_spine_get(epub);
    const epub_spine_item_t *item = epub_spine_item_at(spine, 0);
    ASSERT_NOT_NULL(item);
    ASSERT_STR_EQ(epub_spine_item_idref(item), "chapter1");
    epub_close(epub);
}

static void test_spine_item_out_of_range(void) {
    epub_err_t err;
    epub_t *epub = epub_open(fixture_a, &err);
    ASSERT_NOT_NULL(epub);
    const epub_spine_t *spine = epub_spine_get(epub);
    ASSERT_NULL(epub_spine_item_at(spine, 999));
    epub_close(epub);
}

static void test_spine_item_linear(void) {
    epub_err_t err;
    epub_t *epub = epub_open(fixture_a, &err);
    ASSERT_NOT_NULL(epub);
    const epub_spine_t *spine = epub_spine_get(epub);
    const epub_spine_item_t *item = epub_spine_item_at(spine, 0);
    ASSERT_NOT_NULL(item);
    ASSERT_EQ(epub_spine_item_is_linear(item), 1);
    epub_close(epub);
}

static void test_spine_item_read(void) {
    epub_err_t err;
    epub_t *epub = epub_open(fixture_a, &err);
    ASSERT_NOT_NULL(epub);
    const epub_spine_t *spine = epub_spine_get(epub);
    const epub_spine_item_t *item = epub_spine_item_at(spine, 0);
    ASSERT_NOT_NULL(item);

    size_t sz = 0;
    char *content = epub_spine_item_read(epub, item, &sz);
    ASSERT_NOT_NULL(content);
    ASSERT_EQ(sz > 0, 1);
    free(content);
    epub_close(epub);
}

static void test_spine_null_args(void) {
    ASSERT_NULL(epub_spine_get(NULL));
    ASSERT_EQ(epub_spine_count(NULL), 0);
    ASSERT_NULL(epub_spine_item_at(NULL, 0));
    ASSERT_NULL(epub_spine_item_idref(NULL));
    ASSERT_NULL(epub_spine_item_href(NULL));
    ASSERT_EQ(epub_spine_item_is_linear(NULL), 0);
}

int main(void) {
    test_spine_not_null();
    test_spine_count();
    test_spine_item_idref();
    test_spine_item_out_of_range();
    test_spine_item_linear();
    test_spine_item_read();
    test_spine_null_args();
    TEST_SUMMARY();
}
