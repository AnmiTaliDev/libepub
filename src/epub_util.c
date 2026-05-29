/*
 * SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: AGPL-3.0-or-later
 */

#include <stdlib.h>
#include <string.h>
#include <libxml/tree.h>
#include "epub_internal.h"

char *epub_strdup(const char *s) {
    if (!s) return NULL;
    size_t len = strlen(s) + 1;
    char *copy = malloc(len);
    if (!copy) return NULL;
    memcpy(copy, s, len);
    return copy;
}

char *epub_xml_node_text(xmlNodePtr node) {
    if (!node) return NULL;
    xmlChar *content = xmlNodeGetContent(node);
    if (!content) return NULL;
    char *result = epub_strdup((const char *)content);
    xmlFree(content);
    return result;
}

const char *epub_xml_attr(xmlNodePtr node, const char *name) {
    if (!node || !name) return NULL;
    xmlAttrPtr attr = xmlHasProp(node, (const xmlChar *)name);
    if (!attr || !attr->children) return NULL;
    return (const char *)attr->children->content;
}

epub_media_type_t epub_parse_media_type(const char *mt_str) {
    if (!mt_str) return EPUB_MEDIA_TYPE_OTHER;
    if (strcmp(mt_str, "application/xhtml+xml") == 0) return EPUB_MEDIA_TYPE_XHTML;
    if (strcmp(mt_str, "text/html") == 0)             return EPUB_MEDIA_TYPE_HTML;
    if (strcmp(mt_str, "image/svg+xml") == 0)         return EPUB_MEDIA_TYPE_SVG;
    if (strcmp(mt_str, "text/css") == 0)              return EPUB_MEDIA_TYPE_CSS;
    if (strcmp(mt_str, "image/png") == 0)             return EPUB_MEDIA_TYPE_PNG;
    if (strcmp(mt_str, "image/jpeg") == 0)            return EPUB_MEDIA_TYPE_JPEG;
    if (strcmp(mt_str, "image/gif") == 0)             return EPUB_MEDIA_TYPE_GIF;
    return EPUB_MEDIA_TYPE_OTHER;
}
