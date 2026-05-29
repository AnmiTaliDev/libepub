/*
 * SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: AGPL-3.0-or-later
 */

#include <stdio.h>
#include <stdlib.h>
#include "../include/epub/epub.h"
#include "../include/epub/epub_metadata.h"
#include "../include/epub/epub_spine.h"
#include "../include/epub/epub_nav.h"

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "usage: read_metadata <book.epub>\n");
        return 1;
    }

    epub_err_t err;
    epub_t *epub = epub_open(argv[1], &err);
    if (!epub) {
        fprintf(stderr, "error: %s\n", epub_err_str(err));
        return 1;
    }

    printf("Title:      %s\n", epub_metadata_title(epub) ? epub_metadata_title(epub) : "(none)");
    printf("Author:     %s\n", epub_metadata_author(epub) ? epub_metadata_author(epub) : "(none)");
    printf("Publisher:  %s\n", epub_metadata_publisher(epub) ? epub_metadata_publisher(epub) : "(none)");
    printf("Language:   %s\n", epub_metadata_language(epub) ? epub_metadata_language(epub) : "(none)");
    printf("Identifier: %s\n", epub_metadata_identifier(epub) ? epub_metadata_identifier(epub) : "(none)");
    printf("Version:    EPUB%d\n", (int)epub_metadata_version(epub));

    const epub_spine_t *spine = epub_spine_get(epub);
    printf("\nSpine (%zu items):\n", epub_spine_count(spine));
    for (size_t i = 0; i < epub_spine_count(spine); i++) {
        const epub_spine_item_t *item = epub_spine_item_at(spine, i);
        printf("  [%zu] %s -> %s\n", i,
               epub_spine_item_idref(item) ? epub_spine_item_idref(item) : "?",
               epub_spine_item_href(item) ? epub_spine_item_href(item) : "?");
    }

    const epub_nav_t *nav = epub_nav_get(epub);
    if (nav) {
        printf("\nNavigation (%zu points):\n", epub_nav_count(nav));
        for (size_t i = 0; i < epub_nav_count(nav); i++) {
            const epub_nav_point_t *point = epub_nav_point_at(nav, i);
            printf("  [%zu] %s -> %s\n", i,
                   epub_nav_point_label(point) ? epub_nav_point_label(point) : "?",
                   epub_nav_point_href(point) ? epub_nav_point_href(point) : "?");
        }
    }

    epub_close(epub);
    return 0;
}
