/*
 * SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: AGPL-3.0-or-later
 */

#ifndef EPUB_TYPES_H
#define EPUB_TYPES_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct epub_t epub_t;
typedef struct epub_metadata_t epub_metadata_t;
typedef struct epub_spine_t epub_spine_t;
typedef struct epub_spine_item_t epub_spine_item_t;
typedef struct epub_nav_t epub_nav_t;
typedef struct epub_nav_point_t epub_nav_point_t;
typedef struct epub_writer_t epub_writer_t;
typedef struct epub_overlay_t epub_overlay_t;

typedef enum {
    EPUB_OK                  = 0,
    EPUB_ERR_NULL_ARG        = -1,
    EPUB_ERR_IO              = -2,
    EPUB_ERR_ZIP             = -3,
    EPUB_ERR_XML             = -4,
    EPUB_ERR_INVALID_EPUB    = -5,
    EPUB_ERR_NOT_FOUND       = -6,
    EPUB_ERR_OUT_OF_MEMORY   = -7,
    EPUB_ERR_UNSUPPORTED     = -8,
    EPUB_ERR_ALREADY_EXISTS  = -9,
} epub_err_t;

typedef enum {
    EPUB_VERSION_2 = 2,
    EPUB_VERSION_3 = 3,
} epub_version_t;

typedef enum {
    EPUB_MEDIA_TYPE_XHTML     = 0,
    EPUB_MEDIA_TYPE_HTML      = 1,
    EPUB_MEDIA_TYPE_SVG       = 2,
    EPUB_MEDIA_TYPE_CSS       = 3,
    EPUB_MEDIA_TYPE_PNG       = 4,
    EPUB_MEDIA_TYPE_JPEG      = 5,
    EPUB_MEDIA_TYPE_GIF       = 6,
    EPUB_MEDIA_TYPE_OTHER     = 7,
} epub_media_type_t;

#ifdef __cplusplus
}
#endif

#endif /* EPUB_TYPES_H */
