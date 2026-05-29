/*
 * SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: AGPL-3.0-or-later
 */

#include <stdlib.h>
#include <string.h>
#include "epub_internal.h"
#include "../include/epub/epub_metadata.h"

const char *epub_metadata_title(const epub_t *epub) {
    if (!epub) return NULL;
    return epub->title;
}

const char *epub_metadata_author(const epub_t *epub) {
    if (!epub || epub->author_count == 0) return NULL;
    return epub->authors[0];
}

size_t epub_metadata_author_count(const epub_t *epub) {
    if (!epub) return 0;
    return epub->author_count;
}

const char *epub_metadata_author_at(const epub_t *epub, size_t index) {
    if (!epub || index >= epub->author_count) return NULL;
    return epub->authors[index];
}

epub_err_t epub_metadata_add_author(epub_t *epub, const char *author) {
    if (!epub || !author) return EPUB_ERR_NULL_ARG;
    char *copy = epub_strdup(author);
    if (!copy) return EPUB_ERR_OUT_OF_MEMORY;
    char **tmp = realloc(epub->authors, (epub->author_count + 1) * sizeof(char *));
    if (!tmp) { free(copy); return EPUB_ERR_OUT_OF_MEMORY; }
    epub->authors = tmp;
    epub->authors[epub->author_count++] = copy;
    return EPUB_OK;
}

const char *epub_metadata_publisher(const epub_t *epub) {
    if (!epub) return NULL;
    return epub->publisher;
}

const char *epub_metadata_language(const epub_t *epub) {
    if (!epub) return NULL;
    return epub->language;
}

const char *epub_metadata_identifier(const epub_t *epub) {
    if (!epub) return NULL;
    return epub->identifier;
}

const char *epub_metadata_date(const epub_t *epub) {
    if (!epub) return NULL;
    return epub->date;
}

const char *epub_metadata_description(const epub_t *epub) {
    if (!epub) return NULL;
    return epub->description;
}

const char *epub_metadata_rights(const epub_t *epub) {
    if (!epub) return NULL;
    return epub->rights;
}

size_t epub_metadata_subject_count(const epub_t *epub) {
    if (!epub) return 0;
    return epub->subject_count;
}

const char *epub_metadata_subject_at(const epub_t *epub, size_t index) {
    if (!epub || index >= epub->subject_count) return NULL;
    return epub->subjects[index];
}

epub_err_t epub_metadata_add_subject(epub_t *epub, const char *subject) {
    if (!epub || !subject) return EPUB_ERR_NULL_ARG;
    char *copy = epub_strdup(subject);
    if (!copy) return EPUB_ERR_OUT_OF_MEMORY;
    char **tmp = realloc(epub->subjects, (epub->subject_count + 1) * sizeof(char *));
    if (!tmp) { free(copy); return EPUB_ERR_OUT_OF_MEMORY; }
    epub->subjects = tmp;
    epub->subjects[epub->subject_count++] = copy;
    return EPUB_OK;
}

epub_version_t epub_metadata_version(const epub_t *epub) {
    if (!epub) return EPUB_VERSION_2;
    return epub->version;
}

epub_err_t epub_metadata_set_title(epub_t *epub, const char *title) {
    if (!epub || !title) return EPUB_ERR_NULL_ARG;
    char *copy = epub_strdup(title);
    if (!copy) return EPUB_ERR_OUT_OF_MEMORY;
    free(epub->title);
    epub->title = copy;
    return EPUB_OK;
}

epub_err_t epub_metadata_set_author(epub_t *epub, const char *author) {
    if (!epub || !author) return EPUB_ERR_NULL_ARG;
    for (size_t i = 0; i < epub->author_count; i++) free(epub->authors[i]);
    free(epub->authors);
    epub->authors = NULL;
    epub->author_count = 0;
    return epub_metadata_add_author(epub, author);
}

epub_err_t epub_metadata_set_language(epub_t *epub, const char *language) {
    if (!epub || !language) return EPUB_ERR_NULL_ARG;
    char *copy = epub_strdup(language);
    if (!copy) return EPUB_ERR_OUT_OF_MEMORY;
    free(epub->language);
    epub->language = copy;
    return EPUB_OK;
}

epub_err_t epub_metadata_set_identifier(epub_t *epub, const char *identifier) {
    if (!epub || !identifier) return EPUB_ERR_NULL_ARG;
    char *copy = epub_strdup(identifier);
    if (!copy) return EPUB_ERR_OUT_OF_MEMORY;
    free(epub->identifier);
    epub->identifier = copy;
    return EPUB_OK;
}

epub_err_t epub_metadata_set_description(epub_t *epub, const char *description) {
    if (!epub || !description) return EPUB_ERR_NULL_ARG;
    char *copy = epub_strdup(description);
    if (!copy) return EPUB_ERR_OUT_OF_MEMORY;
    free(epub->description);
    epub->description = copy;
    return EPUB_OK;
}

epub_err_t epub_metadata_set_rights(epub_t *epub, const char *rights) {
    if (!epub || !rights) return EPUB_ERR_NULL_ARG;
    char *copy = epub_strdup(rights);
    if (!copy) return EPUB_ERR_OUT_OF_MEMORY;
    free(epub->rights);
    epub->rights = copy;
    return EPUB_OK;
}
