/*
 * SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: AGPL-3.0-or-later
 */

#include <stdio.h>
#include <string.h>
#include "../include/epub/epub.h"
#include "../include/epub/epub_writer.h"

static const char *chapter1 =
    "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
    "<!DOCTYPE html PUBLIC \"-//W3C//DTD XHTML 1.1//EN\""
    " \"http://www.w3.org/TR/xhtml11/DTD/xhtml11.dtd\">\n"
    "<html xmlns=\"http://www.w3.org/1999/xhtml\">\n"
    "  <head><title>Chapter 1</title></head>\n"
    "  <body>\n"
    "    <h1>Chapter 1</h1>\n"
    "    <p>This is the first chapter of our book.</p>\n"
    "  </body>\n"
    "</html>\n";

static const char *chapter2 =
    "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
    "<!DOCTYPE html PUBLIC \"-//W3C//DTD XHTML 1.1//EN\""
    " \"http://www.w3.org/TR/xhtml11/DTD/xhtml11.dtd\">\n"
    "<html xmlns=\"http://www.w3.org/1999/xhtml\">\n"
    "  <head><title>Chapter 2</title></head>\n"
    "  <body>\n"
    "    <h1>Chapter 2</h1>\n"
    "    <p>This is the second chapter of our book.</p>\n"
    "  </body>\n"
    "</html>\n";

int main(int argc, char **argv) {
    const char *out = (argc >= 2) ? argv[1] : "output.epub";

    epub_writer_t *w = epub_writer_new(EPUB_VERSION_2);
    if (!w) {
        fprintf(stderr, "error: out of memory\n");
        return 1;
    }

    epub_writer_set_title(w, "My First Book");
    epub_writer_set_author(w, "Jane Doe");
    epub_writer_set_language(w, "en");
    epub_writer_set_identifier(w, "urn:uuid:my-first-book-001");

    epub_err_t err;
    err = epub_writer_add_chapter(w, "ch1", "chapter1.xhtml",
                                  chapter1, strlen(chapter1));
    if (err != EPUB_OK) {
        fprintf(stderr, "error adding chapter 1: %s\n", epub_err_str(err));
        epub_writer_free(w);
        return 1;
    }

    err = epub_writer_add_chapter(w, "ch2", "chapter2.xhtml",
                                  chapter2, strlen(chapter2));
    if (err != EPUB_OK) {
        fprintf(stderr, "error adding chapter 2: %s\n", epub_err_str(err));
        epub_writer_free(w);
        return 1;
    }

    err = epub_writer_save(w, out);
    epub_writer_free(w);

    if (err != EPUB_OK) {
        fprintf(stderr, "error saving: %s\n", epub_err_str(err));
        return 1;
    }

    printf("Saved: %s\n", out);
    return 0;
}
