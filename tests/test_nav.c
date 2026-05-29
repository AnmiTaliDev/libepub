/*
 * SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: AGPL-3.0-or-later
 */

#include "test_harness.h"
#include "../include/epub/epub.h"
#include "../include/epub/epub_nav.h"

static const char *fixture_a = FIXTURE_DIR "/fixture_a.epub";

static void test_nav_not_null(void) {
    epub_err_t err;
    epub_t *epub = epub_open(fixture_a, &err);
    ASSERT_NOT_NULL(epub);
    const epub_nav_t *nav = epub_nav_get(epub);
    ASSERT_NOT_NULL(nav);
    epub_close(epub);
}

static void test_nav_count(void) {
    epub_err_t err;
    epub_t *epub = epub_open(fixture_a, &err);
    ASSERT_NOT_NULL(epub);
    const epub_nav_t *nav = epub_nav_get(epub);
    ASSERT_EQ(epub_nav_count(nav), 1);
    epub_close(epub);
}

static void test_nav_point_label(void) {
    epub_err_t err;
    epub_t *epub = epub_open(fixture_a, &err);
    ASSERT_NOT_NULL(epub);
    const epub_nav_t *nav = epub_nav_get(epub);
    const epub_nav_point_t *point = epub_nav_point_at(nav, 0);
    ASSERT_NOT_NULL(point);
    ASSERT_STR_EQ(epub_nav_point_label(point), "Chapter 1");
    epub_close(epub);
}

static void test_nav_point_href(void) {
    epub_err_t err;
    epub_t *epub = epub_open(fixture_a, &err);
    ASSERT_NOT_NULL(epub);
    const epub_nav_t *nav = epub_nav_get(epub);
    const epub_nav_point_t *point = epub_nav_point_at(nav, 0);
    ASSERT_NOT_NULL(point);
    ASSERT_NOT_NULL(epub_nav_point_href(point));
    epub_close(epub);
}

static void test_nav_point_no_children(void) {
    epub_err_t err;
    epub_t *epub = epub_open(fixture_a, &err);
    ASSERT_NOT_NULL(epub);
    const epub_nav_t *nav = epub_nav_get(epub);
    const epub_nav_point_t *point = epub_nav_point_at(nav, 0);
    ASSERT_NOT_NULL(point);
    ASSERT_EQ(epub_nav_point_child_count(point), 0);
    epub_close(epub);
}

static void test_nav_null_args(void) {
    ASSERT_NULL(epub_nav_get(NULL));
    ASSERT_EQ(epub_nav_count(NULL), 0);
    ASSERT_NULL(epub_nav_point_at(NULL, 0));
    ASSERT_NULL(epub_nav_point_label(NULL));
    ASSERT_NULL(epub_nav_point_href(NULL));
    ASSERT_EQ(epub_nav_point_child_count(NULL), 0);
    ASSERT_NULL(epub_nav_point_child_at(NULL, 0));
}

int main(void) {
    test_nav_not_null();
    test_nav_count();
    test_nav_point_label();
    test_nav_point_href();
    test_nav_point_no_children();
    test_nav_null_args();
    TEST_SUMMARY();
}
