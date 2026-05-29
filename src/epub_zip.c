/*
 * SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: AGPL-3.0-or-later
 */

#include <stdlib.h>
#include <string.h>
#include <minizip/unzip.h>
#include <minizip/zip.h>
#include "epub_internal.h"

epub_err_t epub_zip_read_file(const char *epub_path, const char *entry_path,
                              char **out_buf, size_t *out_size) {
    if (!epub_path || !entry_path || !out_buf || !out_size)
        return EPUB_ERR_NULL_ARG;

    *out_buf = NULL;
    *out_size = 0;

    unzFile zf = unzOpen(epub_path);
    if (!zf) return EPUB_ERR_ZIP;

    epub_err_t result = EPUB_ERR_NOT_FOUND;

    if (unzLocateFile(zf, entry_path, 0) == UNZ_OK) {
        unz_file_info fi;
        if (unzGetCurrentFileInfo(zf, &fi, NULL, 0, NULL, 0, NULL, 0) == UNZ_OK) {
            uLong sz = fi.uncompressed_size;
            char *buf = malloc(sz + 1);
            if (!buf) {
                result = EPUB_ERR_OUT_OF_MEMORY;
            } else if (unzOpenCurrentFile(zf) == UNZ_OK) {
                int bytes_read = unzReadCurrentFile(zf, buf, (unsigned)sz);
                unzCloseCurrentFile(zf);
                if (bytes_read >= 0 && (uLong)bytes_read == sz) {
                    buf[sz] = '\0';
                    *out_buf = buf;
                    *out_size = sz;
                    result = EPUB_OK;
                } else {
                    free(buf);
                    result = EPUB_ERR_ZIP;
                }
            } else {
                free(buf);
                result = EPUB_ERR_ZIP;
            }
        }
    }

    unzClose(zf);
    return result;
}

epub_err_t epub_zip_list_entries(const char *epub_path, char ***out_names,
                                 size_t *out_count) {
    if (!epub_path || !out_names || !out_count) return EPUB_ERR_NULL_ARG;

    *out_names = NULL;
    *out_count = 0;

    unzFile zf = unzOpen(epub_path);
    if (!zf) return EPUB_ERR_ZIP;

    epub_err_t result = EPUB_OK;
    char **names = NULL;
    size_t count = 0;

    int rv = unzGoToFirstFile(zf);
    while (rv == UNZ_OK) {
        char filename[4096];
        unz_file_info fi;
        if (unzGetCurrentFileInfo(zf, &fi, filename, sizeof(filename),
                                  NULL, 0, NULL, 0) == UNZ_OK) {
            char **tmp = realloc(names, (count + 1) * sizeof(char *));
            if (!tmp) { result = EPUB_ERR_OUT_OF_MEMORY; break; }
            names = tmp;
            names[count] = epub_strdup(filename);
            if (!names[count]) { result = EPUB_ERR_OUT_OF_MEMORY; break; }
            count++;
        }
        rv = unzGoToNextFile(zf);
    }

    unzClose(zf);

    if (result != EPUB_OK) {
        for (size_t i = 0; i < count; i++) free(names[i]);
        free(names);
        return result;
    }

    *out_names = names;
    *out_count = count;
    return EPUB_OK;
}

epub_err_t epub_zip_write(const char *dest_path, const char **entry_names,
                          const unsigned char **entry_data, const size_t *entry_sizes,
                          size_t entry_count) {
    if (!dest_path || !entry_names || !entry_data || !entry_sizes)
        return EPUB_ERR_NULL_ARG;

    zipFile zf = zipOpen(dest_path, APPEND_STATUS_CREATE);
    if (!zf) return EPUB_ERR_ZIP;

    epub_err_t result = EPUB_OK;

    for (size_t i = 0; i < entry_count; i++) {
        zip_fileinfo fi;
        memset(&fi, 0, sizeof(fi));

        int method = Z_DEFLATED;
        int level = Z_DEFAULT_COMPRESSION;

        /* mimetype must be stored uncompressed as per EPUB spec */
        if (strcmp(entry_names[i], "mimetype") == 0) {
            method = 0;
            level = 0;
        }

        if (zipOpenNewFileInZip(zf, entry_names[i], &fi,
                                NULL, 0, NULL, 0, NULL,
                                method, level) != ZIP_OK) {
            result = EPUB_ERR_ZIP;
            break;
        }

        if (entry_data[i] && entry_sizes[i] > 0) {
            if (zipWriteInFileInZip(zf, entry_data[i], (unsigned)entry_sizes[i]) != ZIP_OK) {
                zipCloseFileInZip(zf);
                result = EPUB_ERR_ZIP;
                break;
            }
        }

        zipCloseFileInZip(zf);
    }

    zipClose(zf, NULL);
    return result;
}
