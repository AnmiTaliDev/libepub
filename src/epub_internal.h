/*
 * SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: AGPL-3.0-or-later
 */

#ifndef EPUB_INTERNAL_H
#define EPUB_INTERNAL_H

#include <stddef.h>
#include <libxml/tree.h>
#include "../include/epub/epub_types.h"

struct epub_nav_point_t {
    char *label;
    char *href;
    struct epub_nav_point_t **children;
    size_t child_count;
};

struct epub_nav_t {
    epub_nav_point_t **points;
    size_t count;
};

struct epub_overlay_t {
    char *smil_path;
    char **audio_clips;
    char **text_srcs;
    size_t sync_count;
};

struct epub_spine_item_t {
    char *idref;
    char *href;
    char *media_type_str;
    epub_media_type_t media_type;
    int linear;
    xmlDocPtr xmldoc;
    epub_overlay_t *overlay;
};

struct epub_spine_t {
    epub_spine_item_t **items;
    size_t count;
};

struct epub_t {
    char *path;
    char *opf_path;
    epub_version_t version;
    int is_temp;

    char *title;
    char **authors;
    size_t author_count;
    char *publisher;
    char *language;
    char *identifier;
    char *date;
    char *description;
    char *rights;
    char **subjects;
    size_t subject_count;

    epub_spine_t *spine;
    epub_nav_t *nav;

    epub_err_t last_err;
};

typedef struct {
    char *id;
    char *filename;
    char *media_type;
    unsigned char *data;
    size_t size;
    int in_spine;
} epub_writer_item_t;

struct epub_writer_t {
    epub_version_t version;
    char *title;
    char **authors;
    size_t author_count;
    char *language;
    char *identifier;

    epub_writer_item_t **items;
    size_t item_count;

    epub_nav_t *nav;

    epub_err_t last_err;
};

epub_err_t epub_zip_read_file(const char *epub_path, const char *entry_path,
                              char **out_buf, size_t *out_size);

epub_err_t epub_zip_list_entries(const char *epub_path, char ***out_names,
                                 size_t *out_count);

epub_err_t epub_zip_write(const char *dest_path, const char **entry_names,
                          const unsigned char **entry_data, const size_t *entry_sizes,
                          size_t entry_count);

char *epub_strdup(const char *s);
char *epub_xml_node_text(xmlNodePtr node);
const char *epub_xml_attr(xmlNodePtr node, const char *name);
epub_media_type_t epub_parse_media_type(const char *mt_str);

void epub_nav_free(epub_nav_t *nav);
void epub_spine_free(epub_spine_t *spine);
void epub_overlay_free(epub_overlay_t *overlay);

epub_nav_t       *epub_nav_new(void);
epub_nav_point_t *epub_nav_point_new(const char *label, const char *href);

void epub_set_last_error(epub_err_t err);

#endif /* EPUB_INTERNAL_H */
