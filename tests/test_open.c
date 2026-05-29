/*
 * SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: AGPL-3.0-or-later
 */

#include <stdio.h>
#include "test_harness.h"
#include "../include/epub/epub.h"

static const char *fixture_a = FIXTURE_DIR "/fixture_a.epub";

static void test_open_valid(void) {
    epub_err_t err = EPUB_OK;
    epub_t *epub = epub_open(fixture_a, &err);
    ASSERT_EQ(err, EPUB_OK);
    ASSERT_NOT_NULL(epub);
    epub_close(epub);
}

static void test_open_null_path(void) {
    epub_err_t err = EPUB_OK;
    epub_t *epub = epub_open(NULL, &err);
    ASSERT_EQ(err, EPUB_ERR_NULL_ARG);
    ASSERT_NULL(epub);
}

static void test_open_missing_file(void) {
    epub_err_t err = EPUB_OK;
    epub_t *epub = epub_open("/nonexistent/path/book.epub", &err);
    ASSERT_NULL(epub);
    ASSERT_EQ(err != EPUB_OK, 1);
}

static void test_close_null(void) {
    epub_close(NULL);
    ASSERT_EQ(1, 1); /* must not crash */
}

static void test_err_str(void) {
    ASSERT_NOT_NULL(epub_err_str(EPUB_OK));
    ASSERT_NOT_NULL(epub_err_str(EPUB_ERR_IO));
    ASSERT_NOT_NULL(epub_err_str(EPUB_ERR_ZIP));
    ASSERT_NOT_NULL(epub_err_str(EPUB_ERR_XML));
    ASSERT_NOT_NULL(epub_err_str(EPUB_ERR_NULL_ARG));
}

int main(void) {
    test_open_valid();
    test_open_null_path();
    test_open_missing_file();
    test_close_null();
    test_err_str();
    TEST_SUMMARY();
}
