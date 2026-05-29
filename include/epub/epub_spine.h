/*
 * SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: AGPL-3.0-or-later
 */

#ifndef EPUB_SPINE_H
#define EPUB_SPINE_H

#include "epub_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Get the spine of an opened EPUB.
 * @param epub  Opened EPUB handle.
 * @return Pointer to the spine owned by the epub handle, or NULL on error.
 * @note Do not free the returned pointer.
 */
const epub_spine_t *epub_spine_get(const epub_t *epub);

/**
 * @brief Get the number of items in the spine.
 * @param spine  Spine handle returned by epub_spine_get().
 * @return Number of spine items, or 0 if spine is NULL.
 */
size_t epub_spine_count(const epub_spine_t *spine);

/**
 * @brief Get a spine item by index.
 * @param spine  Spine handle.
 * @param index  Zero-based index.
 * @return Pointer to the spine item owned by the spine, or NULL if out of range.
 * @note Do not free the returned pointer.
 */
const epub_spine_item_t *epub_spine_item_at(const epub_spine_t *spine, size_t index);

/**
 * @brief Get the idref attribute of a spine item.
 * @param item  Spine item handle.
 * @return Null-terminated UTF-8 string owned by the item, or NULL.
 * @note Do not free the returned pointer.
 */
const char *epub_spine_item_idref(const epub_spine_item_t *item);

/**
 * @brief Get the resolved href (path inside the EPUB container) for a spine item.
 * @param item  Spine item handle.
 * @return Null-terminated UTF-8 string owned by the item, or NULL.
 * @note Do not free the returned pointer.
 */
const char *epub_spine_item_href(const epub_spine_item_t *item);

/**
 * @brief Get the media type of a spine item.
 * @param item  Spine item handle.
 * @return epub_media_type_t value.
 */
epub_media_type_t epub_spine_item_media_type(const epub_spine_item_t *item);

/**
 * @brief Check whether a spine item is marked linear.
 * @param item  Spine item handle.
 * @return 1 if linear, 0 if non-linear or item is NULL.
 */
int epub_spine_item_is_linear(const epub_spine_item_t *item);

/**
 * @brief Read the raw content of a spine item from the EPUB archive.
 * @param epub   Opened EPUB handle.
 * @param item   Spine item to read.
 * @param out_size  Set to the number of bytes returned (not including NUL terminator).
 * @return Heap-allocated buffer with the item content, NUL-terminated.
 *         Caller must free() the returned buffer.
 * @note Returns NULL and sets out_size to 0 on failure.
 */
char *epub_spine_item_read(const epub_t *epub, const epub_spine_item_t *item,
                           size_t *out_size);

/**
 * @brief Get the MIME media type string of a spine item.
 * @param item  Spine item handle.
 * @return Null-terminated string (e.g. "application/xhtml+xml"), or NULL.
 * @note Do not free the returned pointer.
 */
const char *epub_spine_item_media_type_str(const epub_spine_item_t *item);

/**
 * @brief Get the Media Overlay linked to a spine item (EPUB 3 only).
 * @param item  Spine item handle.
 * @return epub_overlay_t pointer owned by the item, or NULL if none.
 * @note Do not free the returned pointer.
 */
const epub_overlay_t *epub_spine_item_get_overlay(const epub_spine_item_t *item);

#ifdef __cplusplus
}
#endif

#endif /* EPUB_SPINE_H */
