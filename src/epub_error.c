/*
 * SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: AGPL-3.0-or-later
 */

#include "../include/epub/epub.h"

const char *epub_err_str(epub_err_t err) {
    switch (err) {
    case EPUB_OK:               return "success";
    case EPUB_ERR_NULL_ARG:     return "null argument";
    case EPUB_ERR_IO:           return "I/O error";
    case EPUB_ERR_ZIP:          return "ZIP error";
    case EPUB_ERR_XML:          return "XML parse error";
    case EPUB_ERR_INVALID_EPUB: return "invalid EPUB structure";
    case EPUB_ERR_NOT_FOUND:    return "entry not found";
    case EPUB_ERR_OUT_OF_MEMORY:return "out of memory";
    case EPUB_ERR_UNSUPPORTED:  return "unsupported feature";
    case EPUB_ERR_ALREADY_EXISTS: return "already exists";
    default:                    return "unknown error";
    }
}
