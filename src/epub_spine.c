/*
 * SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: AGPL-3.0-or-later
 */

#include <stdlib.h>
#include "epub_internal.h"
#include "../include/epub/epub_spine.h"

const epub_spine_t *epub_spine_get(const epub_t *epub) {
    if (!epub) return NULL;
    return epub->spine;
}

size_t epub_spine_count(const epub_spine_t *spine) {
    if (!spine) return 0;
    return spine->count;
}

const epub_spine_item_t *epub_spine_item_at(const epub_spine_t *spine, size_t index) {
    if (!spine || index >= spine->count) return NULL;
    return spine->items[index];
}

const char *epub_spine_item_idref(const epub_spine_item_t *item) {
    if (!item) return NULL;
    return item->idref;
}

const char *epub_spine_item_href(const epub_spine_item_t *item) {
    if (!item) return NULL;
    return item->href;
}

epub_media_type_t epub_spine_item_media_type(const epub_spine_item_t *item) {
    if (!item) return EPUB_MEDIA_TYPE_OTHER;
    return item->media_type;
}

const char *epub_spine_item_media_type_str(const epub_spine_item_t *item) {
    if (!item) return NULL;
    return item->media_type_str;
}

int epub_spine_item_is_linear(const epub_spine_item_t *item) {
    if (!item) return 0;
    return item->linear;
}

char *epub_spine_item_read(const epub_t *epub, const epub_spine_item_t *item,
                           size_t *out_size) {
    if (!epub || !item || !out_size) {
        if (out_size) *out_size = 0;
        return NULL;
    }
    *out_size = 0;
    if (!item->href) return NULL;

    char *buf = NULL;
    epub_err_t err = epub_zip_read_file(epub->path, item->href, &buf, out_size);
    if (err != EPUB_OK) return NULL;
    return buf;
}

const epub_overlay_t *epub_spine_item_get_overlay(const epub_spine_item_t *item) {
    if (!item) return NULL;
    return item->overlay;
}

void epub_spine_free(epub_spine_t *spine) {
    if (!spine) return;
    for (size_t i = 0; i < spine->count; i++) {
        if (spine->items[i]) {
            free(spine->items[i]->idref);
            free(spine->items[i]->href);
            free(spine->items[i]->media_type_str);
            if (spine->items[i]->xmldoc)
                xmlFreeDoc(spine->items[i]->xmldoc);
            epub_overlay_free(spine->items[i]->overlay);
            free(spine->items[i]);
        }
    }
    free(spine->items);
    free(spine);
}
