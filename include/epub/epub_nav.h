/*
 * SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: AGPL-3.0-or-later
 */

#ifndef EPUB_NAV_H
#define EPUB_NAV_H

#include "epub_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Get the navigation document of an opened EPUB.
 * @param epub  Opened EPUB handle.
 * @return Pointer to the nav owned by the epub handle, or NULL if absent.
 * @note Do not free the returned pointer.
 */
const epub_nav_t *epub_nav_get(const epub_t *epub);

/**
 * @brief Get the number of top-level navigation points.
 * @param nav  Navigation handle returned by epub_nav_get().
 * @return Number of top-level nav points, or 0 if nav is NULL.
 */
size_t epub_nav_count(const epub_nav_t *nav);

/**
 * @brief Get a top-level navigation point by index.
 * @param nav    Navigation handle.
 * @param index  Zero-based index.
 * @return Pointer to the nav point owned by nav, or NULL if out of range.
 * @note Do not free the returned pointer.
 */
const epub_nav_point_t *epub_nav_point_at(const epub_nav_t *nav, size_t index);

/**
 * @brief Get the label (display text) of a navigation point.
 * @param point  Navigation point handle.
 * @return Null-terminated UTF-8 string owned by the point, or NULL.
 * @note Do not free the returned pointer.
 */
const char *epub_nav_point_label(const epub_nav_point_t *point);

/**
 * @brief Get the href target of a navigation point.
 * @param point  Navigation point handle.
 * @return Null-terminated UTF-8 string owned by the point, or NULL.
 * @note Do not free the returned pointer.
 */
const char *epub_nav_point_href(const epub_nav_point_t *point);

/**
 * @brief Get the number of children of a navigation point.
 * @param point  Navigation point handle.
 * @return Number of child nav points.
 */
size_t epub_nav_point_child_count(const epub_nav_point_t *point);

/**
 * @brief Get a child navigation point by index.
 * @param point  Navigation point handle.
 * @param index  Zero-based index.
 * @return Pointer to the child nav point owned by parent, or NULL if out of range.
 * @note Do not free the returned pointer.
 */
const epub_nav_point_t *epub_nav_point_child_at(const epub_nav_point_t *point,
                                                 size_t index);

/**
 * @brief Add a navigation point to a nav (for building/modifying nav).
 * @param nav     Mutable nav handle (from epub_writer or epub_nav_new()).
 * @param label   Display label; copied internally.
 * @param href    Target href; copied internally.
 * @param parent  Parent nav point, or NULL to add at top level.
 * @param err     Set on failure.
 * @return Pointer to the new nav point owned by nav. NULL on failure.
 * @note Do not free the returned pointer directly; it is freed with the nav.
 */
epub_nav_point_t *epub_nav_add_point(epub_nav_t *nav, const char *label,
                                     const char *href, epub_nav_point_t *parent,
                                     epub_err_t *err);

#ifdef __cplusplus
}
#endif

#endif /* EPUB_NAV_H */
