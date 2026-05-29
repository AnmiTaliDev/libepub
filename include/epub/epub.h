/*
 * SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: AGPL-3.0-or-later
 */

#ifndef EPUB_H
#define EPUB_H

#include "epub_types.h"
#include "epub_metadata.h"
#include "epub_spine.h"
#include "epub_nav.h"
#include "epub_writer.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Open an EPUB file for reading.
 * @param path  Filesystem path to the .epub file.
 * @param err   Set to EPUB_OK on success, or a negative error code on failure.
 * @return Heap-allocated epub handle. Caller must call epub_close(). NULL on failure.
 */
epub_t *epub_open(const char *path, epub_err_t *err);

/**
 * @brief Open an EPUB from a memory buffer.
 * @param data  Pointer to EPUB bytes.
 * @param len   Length of the buffer in bytes.
 * @param err   Set to EPUB_OK on success, or a negative error code on failure.
 * @return Heap-allocated epub handle. Caller must call epub_close(). NULL on failure.
 * @note The buffer is copied; caller may free it after this call returns.
 */
epub_t *epub_open_memory(const uint8_t *data, size_t len, epub_err_t *err);

/**
 * @brief Close an EPUB handle and free all associated memory.
 * @param epub  Handle returned by epub_open() or epub_open_memory(). NULL is a no-op.
 */
void epub_close(epub_t *epub);

/**
 * @brief Save modifications made to an opened EPUB back to disk.
 * @param epub  Opened EPUB handle.
 * @param path  Destination path. May be the same as the source to overwrite.
 * @return EPUB_OK on success, negative epub_err_t on failure.
 */
epub_err_t epub_save(epub_t *epub, const char *path);

/**
 * @brief Get a human-readable description of an error code.
 * @param err  Error code.
 * @return Null-terminated ASCII string. Statically allocated; do not free.
 */
const char *epub_err_str(epub_err_t err);

/**
 * @brief Get the last error set by any epub_* call on the current thread.
 * @return Last epub_err_t value set on this thread.
 */
epub_err_t epub_last_error(void);

/**
 * @brief List all entry paths inside an EPUB ZIP container (Level 1 API).
 * @param epub       Opened EPUB handle.
 * @param out_names  Set to a heap-allocated array of heap-allocated strings.
 *                   Caller must free each string and then the array itself.
 * @param out_count  Set to the number of entries returned.
 * @return EPUB_OK on success, negative epub_err_t on failure.
 */
epub_err_t epub_list_entries(const epub_t *epub, char ***out_names, size_t *out_count);

/**
 * @brief Read raw bytes of any entry from the EPUB ZIP container (Level 1 API).
 * @param epub        Opened EPUB handle.
 * @param entry_path  Path inside the ZIP (e.g. "OEBPS/chapter1.xhtml").
 * @param out_size    Set to the number of bytes returned.
 * @return Heap-allocated buffer. Caller must free(). NULL on failure.
 */
uint8_t *epub_read_entry(const epub_t *epub, const char *entry_path, size_t *out_size);

#ifdef __cplusplus
}
#endif

#endif /* EPUB_H */
