/*
 * SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: AGPL-3.0-or-later
 */

#include "test_harness.h"
#include "../include/epub/epub.h"
#include "../include/epub/epub_metadata.h"

static const char *fixture_a = FIXTURE_DIR "/fixture_a.epub";
static const char *fixture_b = FIXTURE_DIR "/fixture_b.epub";

static void test_title(void) {
    epub_err_t err;
    epub_t *epub = epub_open(fixture_a, &err);
    ASSERT_NOT_NULL(epub);
    ASSERT_STR_EQ(epub_metadata_title(epub), "Test Book Alpha");
    epub_close(epub);
}

static void test_author(void) {
    epub_err_t err;
    epub_t *epub = epub_open(fixture_a, &err);
    ASSERT_NOT_NULL(epub);
    ASSERT_STR_EQ(epub_metadata_author(epub), "Author One");
    epub_close(epub);
}

static void test_language(void) {
    epub_err_t err;
    epub_t *epub = epub_open(fixture_a, &err);
    ASSERT_NOT_NULL(epub);
    ASSERT_STR_EQ(epub_metadata_language(epub), "en");
    epub_close(epub);
}

static void test_identifier(void) {
    epub_err_t err;
    epub_t *epub = epub_open(fixture_a, &err);
    ASSERT_NOT_NULL(epub);
    ASSERT_STR_EQ(epub_metadata_identifier(epub), "urn:uuid:fixture_a");
    epub_close(epub);
}

static void test_version(void) {
    epub_err_t err;
    epub_t *epub = epub_open(fixture_a, &err);
    ASSERT_NOT_NULL(epub);
    ASSERT_EQ(epub_metadata_version(epub), EPUB_VERSION_2);
    epub_close(epub);
}

static void test_set_title(void) {
    epub_err_t err;
    epub_t *epub = epub_open(fixture_a, &err);
    ASSERT_NOT_NULL(epub);
    err = epub_metadata_set_title(epub, "New Title");
    ASSERT_EQ(err, EPUB_OK);
    ASSERT_STR_EQ(epub_metadata_title(epub), "New Title");
    epub_close(epub);
}

static void test_fixture_b_title(void) {
    epub_err_t err;
    epub_t *epub = epub_open(fixture_b, &err);
    ASSERT_NOT_NULL(epub);
    ASSERT_STR_EQ(epub_metadata_title(epub), "Test Book Beta");
    ASSERT_STR_EQ(epub_metadata_author(epub), "Author Two");
    epub_close(epub);
}

static void test_author_count(void) {
    epub_err_t err;
    epub_t *epub = epub_open(fixture_a, &err);
    ASSERT_NOT_NULL(epub);
    ASSERT_EQ(epub_metadata_author_count(epub), 1);
    ASSERT_STR_EQ(epub_metadata_author_at(epub, 0), "Author One");
    ASSERT_NULL(epub_metadata_author_at(epub, 99));
    epub_close(epub);
}

static void test_add_author(void) {
    epub_err_t err;
    epub_t *epub = epub_open(fixture_a, &err);
    ASSERT_NOT_NULL(epub);
    err = epub_metadata_add_author(epub, "Co-Author");
    ASSERT_EQ(err, EPUB_OK);
    ASSERT_EQ(epub_metadata_author_count(epub), 2);
    ASSERT_STR_EQ(epub_metadata_author_at(epub, 1), "Co-Author");
    epub_close(epub);
}

static void test_description_rights(void) {
    epub_err_t err;
    epub_t *epub = epub_open(fixture_a, &err);
    ASSERT_NOT_NULL(epub);
    ASSERT_EQ(epub_metadata_set_description(epub, "A test book"), EPUB_OK);
    ASSERT_STR_EQ(epub_metadata_description(epub), "A test book");
    ASSERT_EQ(epub_metadata_set_rights(epub, "CC0"), EPUB_OK);
    ASSERT_STR_EQ(epub_metadata_rights(epub), "CC0");
    epub_close(epub);
}

static void test_subjects(void) {
    epub_err_t err;
    epub_t *epub = epub_open(fixture_a, &err);
    ASSERT_NOT_NULL(epub);
    ASSERT_EQ(epub_metadata_add_subject(epub, "Fiction"), EPUB_OK);
    ASSERT_EQ(epub_metadata_add_subject(epub, "Test"), EPUB_OK);
    ASSERT_EQ(epub_metadata_subject_count(epub), 2);
    ASSERT_STR_EQ(epub_metadata_subject_at(epub, 0), "Fiction");
    epub_close(epub);
}

static void test_null_epub(void) {
    ASSERT_NULL(epub_metadata_title(NULL));
    ASSERT_NULL(epub_metadata_author(NULL));
    ASSERT_NULL(epub_metadata_language(NULL));
    ASSERT_EQ(epub_metadata_author_count(NULL), 0);
    ASSERT_NULL(epub_metadata_description(NULL));
    ASSERT_NULL(epub_metadata_rights(NULL));
    ASSERT_EQ(epub_metadata_set_title(NULL, "x"), EPUB_ERR_NULL_ARG);
}

int main(void) {
    test_title();
    test_author();
    test_language();
    test_identifier();
    test_version();
    test_set_title();
    test_fixture_b_title();
    test_author_count();
    test_add_author();
    test_description_rights();
    test_subjects();
    test_null_epub();
    TEST_SUMMARY();
}
