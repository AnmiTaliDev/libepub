/*
 * SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: AGPL-3.0-or-later
 */

#ifndef EPUB_METADATA_H
#define EPUB_METADATA_H

#include "epub_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Get the title of the EPUB.
 * @param epub  Opened EPUB handle.
 * @return Null-terminated UTF-8 string owned by the epub handle, or NULL on error.
 * @note Do not free the returned pointer. It is valid until epub_close() is called.
 */
const char *epub_metadata_title(const epub_t *epub);

/**
 * @brief Get the primary author of the EPUB.
 * @param epub  Opened EPUB handle.
 * @return Null-terminated UTF-8 string owned by the epub handle, or NULL on error.
 * @note Do not free the returned pointer.
 */
const char *epub_metadata_author(const epub_t *epub);

/**
 * @brief Get the publisher of the EPUB.
 * @param epub  Opened EPUB handle.
 * @return Null-terminated UTF-8 string owned by the epub handle, or NULL if absent.
 * @note Do not free the returned pointer.
 */
const char *epub_metadata_publisher(const epub_t *epub);

/**
 * @brief Get the language tag (e.g. "en", "ru") of the EPUB.
 * @param epub  Opened EPUB handle.
 * @return Null-terminated UTF-8 string owned by the epub handle, or NULL if absent.
 * @note Do not free the returned pointer.
 */
const char *epub_metadata_language(const epub_t *epub);

/**
 * @brief Get the unique identifier of the EPUB.
 * @param epub  Opened EPUB handle.
 * @return Null-terminated UTF-8 string owned by the epub handle, or NULL if absent.
 * @note Do not free the returned pointer.
 */
const char *epub_metadata_identifier(const epub_t *epub);

/**
 * @brief Get the publication date of the EPUB.
 * @param epub  Opened EPUB handle.
 * @return Null-terminated UTF-8 string (ISO 8601 date) owned by the epub handle,
 *         or NULL if absent.
 * @note Do not free the returned pointer.
 */
const char *epub_metadata_date(const epub_t *epub);

/**
 * @brief Get the EPUB format version.
 * @param epub  Opened EPUB handle.
 * @return EPUB_VERSION_2 or EPUB_VERSION_3.
 */
epub_version_t epub_metadata_version(const epub_t *epub);

/**
 * @brief Set the title in the working metadata.
 * @param epub   Opened EPUB handle.
 * @param title  Null-terminated UTF-8 string; copied internally.
 * @return EPUB_OK on success, negative epub_err_t on failure.
 */
epub_err_t epub_metadata_set_title(epub_t *epub, const char *title);

/**
 * @brief Set the author in the working metadata.
 * @param epub    Opened EPUB handle.
 * @param author  Null-terminated UTF-8 string; copied internally.
 * @return EPUB_OK on success, negative epub_err_t on failure.
 */
epub_err_t epub_metadata_set_author(epub_t *epub, const char *author);

/**
 * @brief Set the language tag in the working metadata.
 * @param epub      Opened EPUB handle.
 * @param language  Null-terminated UTF-8 string; copied internally.
 * @return EPUB_OK on success, negative epub_err_t on failure.
 */
epub_err_t epub_metadata_set_language(epub_t *epub, const char *language);

/**
 * @brief Set the identifier in the working metadata.
 * @param epub       Opened EPUB handle.
 * @param identifier Null-terminated UTF-8 string; copied internally.
 * @return EPUB_OK on success, negative epub_err_t on failure.
 */
epub_err_t epub_metadata_set_identifier(epub_t *epub, const char *identifier);

/**
 * @brief Get the number of authors in the EPUB metadata.
 * @param epub  Opened EPUB handle.
 * @return Number of authors, 0 if none or epub is NULL.
 */
size_t epub_metadata_author_count(const epub_t *epub);

/**
 * @brief Get an author by index.
 * @param epub   Opened EPUB handle.
 * @param index  Zero-based index.
 * @return Null-terminated UTF-8 string owned by the handle, or NULL if out of range.
 * @note Do not free the returned pointer.
 */
const char *epub_metadata_author_at(const epub_t *epub, size_t index);

/**
 * @brief Append an author to the author list.
 * @param epub    Opened EPUB handle.
 * @param author  Null-terminated UTF-8 string; copied internally.
 * @return EPUB_OK on success, negative epub_err_t on failure.
 */
epub_err_t epub_metadata_add_author(epub_t *epub, const char *author);

/**
 * @brief Get the description of the EPUB.
 * @param epub  Opened EPUB handle.
 * @return Null-terminated UTF-8 string owned by the handle, or NULL if absent.
 * @note Do not free the returned pointer.
 */
const char *epub_metadata_description(const epub_t *epub);

/**
 * @brief Set the description in the working metadata.
 * @param epub         Opened EPUB handle.
 * @param description  Null-terminated UTF-8 string; copied internally.
 * @return EPUB_OK on success, negative epub_err_t on failure.
 */
epub_err_t epub_metadata_set_description(epub_t *epub, const char *description);

/**
 * @brief Get the rights/copyright statement of the EPUB.
 * @param epub  Opened EPUB handle.
 * @return Null-terminated UTF-8 string owned by the handle, or NULL if absent.
 * @note Do not free the returned pointer.
 */
const char *epub_metadata_rights(const epub_t *epub);

/**
 * @brief Set the rights statement in the working metadata.
 * @param epub    Opened EPUB handle.
 * @param rights  Null-terminated UTF-8 string; copied internally.
 * @return EPUB_OK on success, negative epub_err_t on failure.
 */
epub_err_t epub_metadata_set_rights(epub_t *epub, const char *rights);

/**
 * @brief Get the number of subjects/tags in the EPUB metadata.
 * @param epub  Opened EPUB handle.
 * @return Number of subjects.
 */
size_t epub_metadata_subject_count(const epub_t *epub);

/**
 * @brief Get a subject by index.
 * @param epub   Opened EPUB handle.
 * @param index  Zero-based index.
 * @return Null-terminated UTF-8 string owned by the handle, or NULL if out of range.
 * @note Do not free the returned pointer.
 */
const char *epub_metadata_subject_at(const epub_t *epub, size_t index);

/**
 * @brief Append a subject to the subject list.
 * @param epub     Opened EPUB handle.
 * @param subject  Null-terminated UTF-8 string; copied internally.
 * @return EPUB_OK on success, negative epub_err_t on failure.
 */
epub_err_t epub_metadata_add_subject(epub_t *epub, const char *subject);

#ifdef __cplusplus
}
#endif

#endif /* EPUB_METADATA_H */
