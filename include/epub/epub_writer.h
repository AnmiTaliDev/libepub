/*
 * SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: AGPL-3.0-or-later
 */

#ifndef EPUB_WRITER_H
#define EPUB_WRITER_H

#include "epub_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Create a new EPUB writer for building an EPUB from scratch.
 * @param version  EPUB version to produce (EPUB_VERSION_2 or EPUB_VERSION_3).
 * @return Heap-allocated writer handle. Caller must call epub_writer_free().
 * @note Returns NULL on allocation failure.
 */
epub_writer_t *epub_writer_new(epub_version_t version);

/**
 * @brief Free a writer and all associated memory.
 * @param writer  Writer handle to free. NULL is a no-op.
 */
void epub_writer_free(epub_writer_t *writer);

/**
 * @brief Set the title in the writer's metadata.
 * @param writer  Writer handle.
 * @param title   Null-terminated UTF-8 string; copied internally.
 * @return EPUB_OK on success, negative epub_err_t on failure.
 */
epub_err_t epub_writer_set_title(epub_writer_t *writer, const char *title);

/**
 * @brief Set the author in the writer's metadata.
 * @param writer  Writer handle.
 * @param author  Null-terminated UTF-8 string; copied internally.
 * @return EPUB_OK on success, negative epub_err_t on failure.
 */
epub_err_t epub_writer_set_author(epub_writer_t *writer, const char *author);

/**
 * @brief Set the language in the writer's metadata.
 * @param writer    Writer handle.
 * @param language  Null-terminated BCP 47 language tag; copied internally.
 * @return EPUB_OK on success, negative epub_err_t on failure.
 */
epub_err_t epub_writer_set_language(epub_writer_t *writer, const char *language);

/**
 * @brief Set the unique identifier in the writer's metadata.
 * @param writer      Writer handle.
 * @param identifier  Null-terminated UTF-8 string; copied internally.
 * @return EPUB_OK on success, negative epub_err_t on failure.
 */
epub_err_t epub_writer_set_identifier(epub_writer_t *writer, const char *identifier);

/**
 * @brief Add an XHTML chapter to the EPUB.
 * @param writer    Writer handle.
 * @param id        Unique manifest ID for this item (e.g. "chapter1").
 * @param filename  Filename within the EPUB (e.g. "chapter1.xhtml").
 * @param content   Raw XHTML content bytes.
 * @param size      Length of content in bytes.
 * @return EPUB_OK on success, negative epub_err_t on failure.
 * @note content is copied internally.
 */
epub_err_t epub_writer_add_chapter(epub_writer_t *writer, const char *id,
                                   const char *filename, const char *content,
                                   size_t size);

/**
 * @brief Add an arbitrary resource (CSS, image, font, etc.) to the EPUB.
 * @param writer      Writer handle.
 * @param id          Unique manifest ID.
 * @param filename    Filename within the EPUB.
 * @param media_type  MIME type string (e.g. "text/css").
 * @param data        Raw bytes of the resource.
 * @param size        Length in bytes.
 * @return EPUB_OK on success, negative epub_err_t on failure.
 * @note data is copied internally.
 */
epub_err_t epub_writer_add_resource(epub_writer_t *writer, const char *id,
                                    const char *filename, const char *media_type,
                                    const unsigned char *data, size_t size);

/**
 * @brief Append an author to the writer's author list.
 * @param writer  Writer handle.
 * @param author  Null-terminated UTF-8 string; copied internally.
 * @return EPUB_OK on success, negative epub_err_t on failure.
 */
epub_err_t epub_writer_add_author(epub_writer_t *writer, const char *author);

/**
 * @brief Get the mutable navigation object of the writer (for building TOC).
 * @param writer  Writer handle.
 * @return Pointer to the nav owned by the writer. Never NULL after epub_writer_new().
 * @note Do not free the returned pointer.
 */
epub_nav_t *epub_writer_get_nav(epub_writer_t *writer);

/**
 * @brief Write the EPUB to a file path.
 * @param writer   Writer handle.
 * @param path     Destination file path.
 * @return EPUB_OK on success, negative epub_err_t on failure.
 */
epub_err_t epub_writer_save(epub_writer_t *writer, const char *path);

/**
 * @brief Write the EPUB to a heap-allocated memory buffer.
 * @param writer    Writer handle.
 * @param out_data  Set to the heap-allocated EPUB bytes. Caller must free().
 * @param out_len   Set to the number of bytes.
 * @return EPUB_OK on success, negative epub_err_t on failure.
 */
epub_err_t epub_writer_save_memory(epub_writer_t *writer, uint8_t **out_data,
                                   size_t *out_len);

#ifdef __cplusplus
}
#endif

#endif /* EPUB_WRITER_H */
