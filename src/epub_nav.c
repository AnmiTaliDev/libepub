/*
 * SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: AGPL-3.0-or-later
 */

#include <stdlib.h>
#include "epub_internal.h"
#include "../include/epub/epub_nav.h"

epub_nav_t *epub_nav_new(void) {
    return calloc(1, sizeof(epub_nav_t));
}

epub_nav_point_t *epub_nav_point_new(const char *label, const char *href) {
    epub_nav_point_t *p = calloc(1, sizeof(epub_nav_point_t));
    if (!p) return NULL;
    p->label = epub_strdup(label ? label : "");
    p->href  = epub_strdup(href  ? href  : "");
    if (!p->label || !p->href) {
        free(p->label); free(p->href); free(p);
        return NULL;
    }
    return p;
}

const epub_nav_t *epub_nav_get(const epub_t *epub) {
    if (!epub) return NULL;
    return epub->nav;
}

size_t epub_nav_count(const epub_nav_t *nav) {
    if (!nav) return 0;
    return nav->count;
}

const epub_nav_point_t *epub_nav_point_at(const epub_nav_t *nav, size_t index) {
    if (!nav || index >= nav->count) return NULL;
    return nav->points[index];
}

const char *epub_nav_point_label(const epub_nav_point_t *point) {
    if (!point) return NULL;
    return point->label;
}

const char *epub_nav_point_href(const epub_nav_point_t *point) {
    if (!point) return NULL;
    return point->href;
}

size_t epub_nav_point_child_count(const epub_nav_point_t *point) {
    if (!point) return 0;
    return point->child_count;
}

const epub_nav_point_t *epub_nav_point_child_at(const epub_nav_point_t *point,
                                                 size_t index) {
    if (!point || index >= point->child_count) return NULL;
    return point->children[index];
}

epub_nav_point_t *epub_nav_add_point(epub_nav_t *nav, const char *label,
                                     const char *href, epub_nav_point_t *parent,
                                     epub_err_t *err) {
    epub_err_t local_err = EPUB_OK;
    if (!err) err = &local_err;

    if (!nav) { *err = EPUB_ERR_NULL_ARG; return NULL; }

    epub_nav_point_t *point = epub_nav_point_new(label, href);
    if (!point) { *err = EPUB_ERR_OUT_OF_MEMORY; return NULL; }

    if (parent) {
        epub_nav_point_t **tmp = realloc(parent->children,
                                         (parent->child_count + 1) * sizeof(*parent->children));
        if (!tmp) {
            free(point->label); free(point->href); free(point);
            *err = EPUB_ERR_OUT_OF_MEMORY;
            return NULL;
        }
        parent->children = tmp;
        parent->children[parent->child_count++] = point;
    } else {
        epub_nav_point_t **tmp = realloc(nav->points,
                                         (nav->count + 1) * sizeof(*nav->points));
        if (!tmp) {
            free(point->label); free(point->href); free(point);
            *err = EPUB_ERR_OUT_OF_MEMORY;
            return NULL;
        }
        nav->points = tmp;
        nav->points[nav->count++] = point;
    }

    *err = EPUB_OK;
    return point;
}

static void nav_point_free(epub_nav_point_t *point) {
    if (!point) return;
    free(point->label);
    free(point->href);
    for (size_t i = 0; i < point->child_count; i++)
        nav_point_free(point->children[i]);
    free(point->children);
    free(point);
}

void epub_nav_free(epub_nav_t *nav) {
    if (!nav) return;
    for (size_t i = 0; i < nav->count; i++)
        nav_point_free(nav->points[i]);
    free(nav->points);
    free(nav);
}
