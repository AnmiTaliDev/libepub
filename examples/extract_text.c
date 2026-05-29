/*
 * SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: AGPL-3.0-or-later
 */

#include <stdio.h>
#include <stdlib.h>
#include "../include/epub/epub.h"
#include "../include/epub/epub_metadata.h"
#include "../include/epub/epub_spine.h"

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "usage: extract_text <book.epub>\n");
        return 1;
    }

    epub_err_t err;
    epub_t *epub = epub_open(argv[1], &err);
    if (!epub) {
        fprintf(stderr, "error: %s\n", epub_err_str(err));
        return 1;
    }

    printf("=== %s ===\n\n",
           epub_metadata_title(epub) ? epub_metadata_title(epub) : "(untitled)");

    const epub_spine_t *spine = epub_spine_get(epub);
    size_t count = epub_spine_count(spine);

    for (size_t i = 0; i < count; i++) {
        const epub_spine_item_t *item = epub_spine_item_at(spine, i);
        if (!epub_spine_item_is_linear(item)) continue;

        size_t sz = 0;
        char *content = epub_spine_item_read(epub, item, &sz);
        if (content) {
            fwrite(content, 1, sz, stdout);
            putchar('\n');
            free(content);
        }
    }

    epub_close(epub);
    return 0;
}
