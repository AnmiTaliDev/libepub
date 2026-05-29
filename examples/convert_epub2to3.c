/*
 * SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: AGPL-3.0-or-later
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/epub/epub.h"
#include "../include/epub/epub_metadata.h"
#include "../include/epub/epub_spine.h"
#include "../include/epub/epub_nav.h"
#include "../include/epub/epub_writer.h"

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "usage: convert_epub2to3 <input.epub> <output.epub>\n");
        return 1;
    }

    epub_err_t err;
    epub_t *src = epub_open(argv[1], &err);
    if (!src) {
        fprintf(stderr, "open error: %s\n", epub_err_str(err));
        return 1;
    }

    if (epub_metadata_version(src) != EPUB_VERSION_2)
        fprintf(stderr, "warning: input is not EPUB 2, converting anyway\n");

    epub_writer_t *w = epub_writer_new(EPUB_VERSION_3);
    if (!w) { epub_close(src); return 1; }

    if (epub_metadata_title(src))
        epub_writer_set_title(w, epub_metadata_title(src));
    if (epub_metadata_language(src))
        epub_writer_set_language(w, epub_metadata_language(src));
    if (epub_metadata_identifier(src))
        epub_writer_set_identifier(w, epub_metadata_identifier(src));

    for (size_t i = 0; i < epub_metadata_author_count(src); i++)
        epub_writer_add_author(w, epub_metadata_author_at(src, i));

    const epub_spine_t *spine = epub_spine_get(src);
    for (size_t i = 0; i < epub_spine_count(spine); i++) {
        const epub_spine_item_t *item = epub_spine_item_at(spine, i);
        size_t sz = 0;
        char *content = epub_spine_item_read(src, item, &sz);
        if (!content) continue;

        const char *idref = epub_spine_item_idref(item);
        char filename[256];
        snprintf(filename, sizeof(filename), "%s.xhtml", idref ? idref : "chapter");

        epub_writer_add_chapter(w, idref ? idref : "chapter", filename, content, sz);
        free(content);
    }

    const epub_nav_t *nav = epub_nav_get(src);
    epub_nav_t *wnav = epub_writer_get_nav(w);
    for (size_t i = 0; i < epub_nav_count(nav); i++) {
        const epub_nav_point_t *p = epub_nav_point_at(nav, i);
        epub_nav_add_point(wnav,
                           epub_nav_point_label(p),
                           epub_nav_point_href(p),
                           NULL, &err);
    }

    err = epub_writer_save(w, argv[2]);
    if (err != EPUB_OK)
        fprintf(stderr, "save error: %s\n", epub_err_str(err));
    else
        printf("Saved: %s\n", argv[2]);

    epub_writer_free(w);
    epub_close(src);
    return err != EPUB_OK ? 1 : 0;
}
