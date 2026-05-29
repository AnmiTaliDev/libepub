/*
 * SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: AGPL-3.0-or-later
 */

#include <stdio.h>
#include <string.h>
#include "test_harness.h"
#include "../include/epub/epub.h"
#include "../include/epub/epub_writer.h"
#include "../include/epub/epub_metadata.h"

static const char *out_path = "/tmp/libepub_test_write.epub";

static const char *chapter_content =
    "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
    "<!DOCTYPE html PUBLIC \"-//W3C//DTD XHTML 1.1//EN\""
    " \"http://www.w3.org/TR/xhtml11/DTD/xhtml11.dtd\">"
    "<html xmlns=\"http://www.w3.org/1999/xhtml\">"
    "<head><title>Hello</title></head>"
    "<body><h1>Hello World</h1></body>"
    "</html>";

static void test_writer_new_free(void) {
    epub_writer_t *w = epub_writer_new(EPUB_VERSION_2);
    ASSERT_NOT_NULL(w);
    epub_writer_free(w);
    epub_writer_free(NULL); /* must not crash */
}

static void test_writer_set_metadata(void) {
    epub_writer_t *w = epub_writer_new(EPUB_VERSION_2);
    ASSERT_NOT_NULL(w);
    ASSERT_EQ(epub_writer_set_title(w, "My Book"), EPUB_OK);
    ASSERT_EQ(epub_writer_set_author(w, "John Doe"), EPUB_OK);
    ASSERT_EQ(epub_writer_set_language(w, "en"), EPUB_OK);
    ASSERT_EQ(epub_writer_set_identifier(w, "urn:uuid:test-1234"), EPUB_OK);
    epub_writer_free(w);
}

static void test_writer_add_chapter(void) {
    epub_writer_t *w = epub_writer_new(EPUB_VERSION_2);
    ASSERT_NOT_NULL(w);
    epub_err_t err = epub_writer_add_chapter(w, "ch1", "chapter1.xhtml",
                                             chapter_content,
                                             strlen(chapter_content));
    ASSERT_EQ(err, EPUB_OK);
    epub_writer_free(w);
}

static void test_writer_save(void) {
    epub_writer_t *w = epub_writer_new(EPUB_VERSION_2);
    ASSERT_NOT_NULL(w);
    epub_writer_set_title(w, "Write Test Book");
    epub_writer_set_author(w, "Test Author");
    epub_writer_set_language(w, "en");
    epub_writer_set_identifier(w, "urn:uuid:write-test-001");
    epub_writer_add_chapter(w, "ch1", "chapter1.xhtml",
                            chapter_content, strlen(chapter_content));

    epub_err_t err = epub_writer_save(w, out_path);
    ASSERT_EQ(err, EPUB_OK);
    epub_writer_free(w);
}

static void test_writer_null_args(void) {
    ASSERT_EQ(epub_writer_set_title(NULL, "x"), EPUB_ERR_NULL_ARG);
    ASSERT_EQ(epub_writer_set_author(NULL, "x"), EPUB_ERR_NULL_ARG);
    ASSERT_EQ(epub_writer_save(NULL, "/tmp/x.epub"), EPUB_ERR_NULL_ARG);

    epub_writer_t *w = epub_writer_new(EPUB_VERSION_2);
    ASSERT_NOT_NULL(w);
    ASSERT_EQ(epub_writer_set_title(w, NULL), EPUB_ERR_NULL_ARG);
    ASSERT_EQ(epub_writer_save(w, NULL), EPUB_ERR_NULL_ARG);
    epub_writer_free(w);
}

int main(void) {
    test_writer_new_free();
    test_writer_set_metadata();
    test_writer_add_chapter();
    test_writer_save();
    test_writer_null_args();
    TEST_SUMMARY();
}
