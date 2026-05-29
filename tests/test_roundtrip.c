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
#include "../include/epub/epub_spine.h"

static const char *out_path = "/tmp/libepub_test_roundtrip.epub";

static const char *chapter_content =
    "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
    "<html xmlns=\"http://www.w3.org/1999/xhtml\">"
    "<head><title>Round Trip</title></head>"
    "<body><h1>Round Trip Test</h1><p>Hello from round trip.</p></body>"
    "</html>";

static void test_roundtrip(void) {
    /* Write */
    epub_writer_t *w = epub_writer_new(EPUB_VERSION_2);
    ASSERT_NOT_NULL(w);
    epub_writer_set_title(w, "Round Trip Book");
    epub_writer_set_author(w, "RT Author");
    epub_writer_set_language(w, "en");
    epub_writer_set_identifier(w, "urn:uuid:roundtrip-001");
    epub_writer_add_chapter(w, "ch1", "chapter1.xhtml",
                            chapter_content, strlen(chapter_content));
    epub_err_t err = epub_writer_save(w, out_path);
    ASSERT_EQ(err, EPUB_OK);
    epub_writer_free(w);

    /* Reopen */
    epub_t *epub = epub_open(out_path, &err);
    ASSERT_EQ(err, EPUB_OK);
    ASSERT_NOT_NULL(epub);

    /* Verify metadata */
    ASSERT_STR_EQ(epub_metadata_title(epub), "Round Trip Book");
    ASSERT_STR_EQ(epub_metadata_author(epub), "RT Author");
    ASSERT_STR_EQ(epub_metadata_language(epub), "en");
    ASSERT_STR_EQ(epub_metadata_identifier(epub), "urn:uuid:roundtrip-001");

    /* Verify spine */
    const epub_spine_t *spine = epub_spine_get(epub);
    ASSERT_NOT_NULL(spine);
    ASSERT_EQ(epub_spine_count(spine), 1);

    const epub_spine_item_t *item = epub_spine_item_at(spine, 0);
    ASSERT_NOT_NULL(item);
    ASSERT_STR_EQ(epub_spine_item_idref(item), "ch1");

    /* Verify content readable */
    size_t sz = 0;
    char *content = epub_spine_item_read(epub, item, &sz);
    ASSERT_NOT_NULL(content);
    ASSERT_EQ(sz > 0, 1);
    free(content);

    /* Modify and verify in-memory change */
    err = epub_metadata_set_title(epub, "Modified Title");
    ASSERT_EQ(err, EPUB_OK);
    ASSERT_STR_EQ(epub_metadata_title(epub), "Modified Title");

    epub_close(epub);
}

int main(void) {
    test_roundtrip();
    TEST_SUMMARY();
}
