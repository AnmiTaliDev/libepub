/*
 * SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: AGPL-3.0-or-later
 */

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdint.h>
#include <unistd.h>
#include "epub_internal.h"
#include "../include/epub/epub_writer.h"

epub_writer_t *epub_writer_new(epub_version_t version) {
    epub_writer_t *w = calloc(1, sizeof(*w));
    if (!w) return NULL;
    w->version = version;
    w->nav = epub_nav_new();
    if (!w->nav) { free(w); return NULL; }
    return w;
}

void epub_writer_free(epub_writer_t *writer) {
    if (!writer) return;
    free(writer->title);
    for (size_t i = 0; i < writer->author_count; i++) free(writer->authors[i]);
    free(writer->authors);
    free(writer->language);
    free(writer->identifier);
    for (size_t i = 0; i < writer->item_count; i++) {
        if (writer->items[i]) {
            free(writer->items[i]->id);
            free(writer->items[i]->filename);
            free(writer->items[i]->media_type);
            free(writer->items[i]->data);
            free(writer->items[i]);
        }
    }
    free(writer->items);
    epub_nav_free(writer->nav);
    free(writer);
}

epub_err_t epub_writer_set_title(epub_writer_t *writer, const char *title) {
    if (!writer || !title) return EPUB_ERR_NULL_ARG;
    char *copy = epub_strdup(title);
    if (!copy) return EPUB_ERR_OUT_OF_MEMORY;
    free(writer->title);
    writer->title = copy;
    return EPUB_OK;
}

epub_err_t epub_writer_set_author(epub_writer_t *writer, const char *author) {
    if (!writer || !author) return EPUB_ERR_NULL_ARG;
    for (size_t i = 0; i < writer->author_count; i++) free(writer->authors[i]);
    free(writer->authors);
    writer->authors = NULL;
    writer->author_count = 0;
    return epub_writer_add_author(writer, author);
}

epub_err_t epub_writer_add_author(epub_writer_t *writer, const char *author) {
    if (!writer || !author) return EPUB_ERR_NULL_ARG;
    char *copy = epub_strdup(author);
    if (!copy) return EPUB_ERR_OUT_OF_MEMORY;
    char **tmp = realloc(writer->authors,
                         (writer->author_count + 1) * sizeof(char *));
    if (!tmp) { free(copy); return EPUB_ERR_OUT_OF_MEMORY; }
    writer->authors = tmp;
    writer->authors[writer->author_count++] = copy;
    return EPUB_OK;
}

epub_err_t epub_writer_set_language(epub_writer_t *writer, const char *language) {
    if (!writer || !language) return EPUB_ERR_NULL_ARG;
    char *copy = epub_strdup(language);
    if (!copy) return EPUB_ERR_OUT_OF_MEMORY;
    free(writer->language);
    writer->language = copy;
    return EPUB_OK;
}

epub_err_t epub_writer_set_identifier(epub_writer_t *writer, const char *identifier) {
    if (!writer || !identifier) return EPUB_ERR_NULL_ARG;
    char *copy = epub_strdup(identifier);
    if (!copy) return EPUB_ERR_OUT_OF_MEMORY;
    free(writer->identifier);
    writer->identifier = copy;
    return EPUB_OK;
}

static epub_err_t writer_add_item(epub_writer_t *writer, const char *id,
                                  const char *filename, const char *media_type,
                                  const unsigned char *data, size_t size,
                                  int in_spine) {
    if (!writer || !id || !filename || !media_type) return EPUB_ERR_NULL_ARG;

    epub_writer_item_t *item = calloc(1, sizeof(*item));
    if (!item) return EPUB_ERR_OUT_OF_MEMORY;

    item->id = epub_strdup(id);
    item->filename = epub_strdup(filename);
    item->media_type = epub_strdup(media_type);
    item->in_spine = in_spine;

    if (size > 0 && data) {
        item->data = malloc(size);
        if (!item->data) {
            free(item->id); free(item->filename); free(item->media_type); free(item);
            return EPUB_ERR_OUT_OF_MEMORY;
        }
        memcpy(item->data, data, size);
        item->size = size;
    }

    epub_writer_item_t **tmp = realloc(writer->items,
                                       (writer->item_count + 1) * sizeof(*writer->items));
    if (!tmp) {
        free(item->id); free(item->filename); free(item->media_type);
        free(item->data); free(item);
        return EPUB_ERR_OUT_OF_MEMORY;
    }
    writer->items = tmp;
    writer->items[writer->item_count++] = item;
    return EPUB_OK;
}

epub_err_t epub_writer_add_chapter(epub_writer_t *writer, const char *id,
                                   const char *filename, const char *content,
                                   size_t size) {
    return writer_add_item(writer, id, filename, "application/xhtml+xml",
                           (const unsigned char *)content, size, 1);
}

epub_err_t epub_writer_add_resource(epub_writer_t *writer, const char *id,
                                    const char *filename, const char *media_type,
                                    const unsigned char *data, size_t size) {
    return writer_add_item(writer, id, filename, media_type, data, size, 0);
}

epub_nav_t *epub_writer_get_nav(epub_writer_t *writer) {
    if (!writer) return NULL;
    return writer->nav;
}

static char *build_opf(epub_writer_t *writer) {
    char *buf = malloc(65536);
    if (!buf) return NULL;

    const char *title      = writer->title      ? writer->title      : "Untitled";
    const char *language   = writer->language   ? writer->language   : "en";
    const char *identifier = writer->identifier ? writer->identifier : "urn:uuid:unknown";

    int len = snprintf(buf, 65536,
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
        "<package xmlns=\"http://www.idpf.org/2007/opf\" version=\"2.0\""
        " unique-identifier=\"bookid\">\n"
        "  <metadata xmlns:dc=\"http://purl.org/dc/elements/1.1/\">\n"
        "    <dc:title>%s</dc:title>\n"
        "    <dc:language>%s</dc:language>\n"
        "    <dc:identifier id=\"bookid\">%s</dc:identifier>\n",
        title, language, identifier);

    for (size_t i = 0; i < writer->author_count; i++) {
        len += snprintf(buf + len, 65536 - len,
            "    <dc:creator>%s</dc:creator>\n", writer->authors[i]);
    }
    if (writer->author_count == 0) {
        len += snprintf(buf + len, 65536 - len,
            "    <dc:creator>Unknown</dc:creator>\n");
    }

    len += snprintf(buf + len, 65536 - len,
        "  </metadata>\n"
        "  <manifest>\n"
        "    <item id=\"ncx\" href=\"toc.ncx\" media-type=\"application/x-dtbncx+xml\"/>\n");

    for (size_t i = 0; i < writer->item_count; i++) {
        epub_writer_item_t *it = writer->items[i];
        len += snprintf(buf + len, 65536 - len,
            "    <item id=\"%s\" href=\"%s\" media-type=\"%s\"/>\n",
            it->id, it->filename, it->media_type);
    }

    len += snprintf(buf + len, 65536 - len,
        "  </manifest>\n"
        "  <spine toc=\"ncx\">\n");

    for (size_t i = 0; i < writer->item_count; i++) {
        epub_writer_item_t *it = writer->items[i];
        if (it->in_spine) {
            len += snprintf(buf + len, 65536 - len,
                "    <itemref idref=\"%s\"/>\n", it->id);
        }
    }

    snprintf(buf + len, 65536 - len,
        "  </spine>\n"
        "</package>\n");

    return buf;
}

static char *build_ncx(epub_writer_t *writer) {
    char *buf = malloc(65536);
    if (!buf) return NULL;

    const char *title      = writer->title      ? writer->title      : "Untitled";
    const char *identifier = writer->identifier ? writer->identifier : "urn:uuid:unknown";

    int len = snprintf(buf, 65536,
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
        "<!DOCTYPE ncx PUBLIC \"-//NISO//DTD ncx 2005-1//EN\""
        " \"http://www.daisy.org/z3986/2005/ncx-2005-1.dtd\">\n"
        "<ncx xmlns=\"http://www.daisy.org/z3986/2005/ncx/\" version=\"2005-1\">\n"
        "  <head>\n"
        "    <meta name=\"dtb:uid\" content=\"%s\"/>\n"
        "    <meta name=\"dtb:depth\" content=\"1\"/>\n"
        "    <meta name=\"dtb:totalPageCount\" content=\"0\"/>\n"
        "    <meta name=\"dtb:maxPageNumber\" content=\"0\"/>\n"
        "  </head>\n"
        "  <docTitle><text>%s</text></docTitle>\n"
        "  <navMap>\n",
        identifier, title);

    /* Use writer nav if it has points, otherwise fall back to spine items */
    if (writer->nav && writer->nav->count > 0) {
        for (size_t i = 0; i < writer->nav->count; i++) {
            epub_nav_point_t *p = writer->nav->points[i];
            len += snprintf(buf + len, 65536 - len,
                "    <navPoint id=\"np%zu\" playOrder=\"%zu\">\n"
                "      <navLabel><text>%s</text></navLabel>\n"
                "      <content src=\"%s\"/>\n"
                "    </navPoint>\n",
                i, i + 1,
                p->label ? p->label : "",
                p->href  ? p->href  : "");
        }
    } else {
        int play_order = 1;
        for (size_t i = 0; i < writer->item_count; i++) {
            epub_writer_item_t *it = writer->items[i];
            if (!it->in_spine) continue;
            len += snprintf(buf + len, 65536 - len,
                "    <navPoint id=\"np%zu\" playOrder=\"%d\">\n"
                "      <navLabel><text>%s</text></navLabel>\n"
                "      <content src=\"%s\"/>\n"
                "    </navPoint>\n",
                i, play_order++, it->id, it->filename);
        }
    }

    snprintf(buf + len, 65536 - len,
        "  </navMap>\n"
        "</ncx>\n");

    return buf;
}

epub_err_t epub_writer_save(epub_writer_t *writer, const char *path) {
    if (!writer || !path) return EPUB_ERR_NULL_ARG;

    const char *mimetype_str = "application/epub+zip";
    const char *container_xml =
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
        "<container version=\"1.0\""
        " xmlns=\"urn:oasis:names:tc:opendocument:xmlns:container\">\n"
        "  <rootfiles>\n"
        "    <rootfile full-path=\"OEBPS/content.opf\""
        " media-type=\"application/oebps-package+xml\"/>\n"
        "  </rootfiles>\n"
        "</container>\n";

    char *opf = build_opf(writer);
    char *ncx = build_ncx(writer);
    if (!opf || !ncx) { free(opf); free(ncx); return EPUB_ERR_OUT_OF_MEMORY; }

    size_t base_count = 4;
    size_t total = base_count + writer->item_count;

    const char **names = calloc(total, sizeof(char *));
    const unsigned char **data = calloc(total, sizeof(unsigned char *));
    size_t *sizes = calloc(total, sizeof(size_t));

    if (!names || !data || !sizes) {
        free(names); free(data); free(sizes); free(opf); free(ncx);
        return EPUB_ERR_OUT_OF_MEMORY;
    }

    names[0] = "mimetype";
    data[0]  = (const unsigned char *)mimetype_str;
    sizes[0] = strlen(mimetype_str);

    names[1] = "META-INF/container.xml";
    data[1]  = (const unsigned char *)container_xml;
    sizes[1] = strlen(container_xml);

    names[2] = "OEBPS/content.opf";
    data[2]  = (const unsigned char *)opf;
    sizes[2] = strlen(opf);

    names[3] = "OEBPS/toc.ncx";
    data[3]  = (const unsigned char *)ncx;
    sizes[3] = strlen(ncx);

    char **item_paths = calloc(writer->item_count, sizeof(char *));
    if (!item_paths) {
        free(names); free(data); free(sizes); free(opf); free(ncx);
        return EPUB_ERR_OUT_OF_MEMORY;
    }

    for (size_t i = 0; i < writer->item_count; i++) {
        epub_writer_item_t *it = writer->items[i];
        char *full = malloc(strlen("OEBPS/") + strlen(it->filename) + 1);
        if (!full) {
            for (size_t j = 0; j < i; j++) free(item_paths[j]);
            free(item_paths); free(names); free(data); free(sizes);
            free(opf); free(ncx);
            return EPUB_ERR_OUT_OF_MEMORY;
        }
        strcpy(full, "OEBPS/");
        strcat(full, it->filename);
        item_paths[i] = full;
        names[base_count + i] = full;
        data[base_count + i]  = it->data;
        sizes[base_count + i] = it->size;
    }

    epub_err_t result = epub_zip_write(path, names, data, sizes, total);

    for (size_t i = 0; i < writer->item_count; i++) free(item_paths[i]);
    free(item_paths);
    free(names); free(data); free(sizes);
    free(opf); free(ncx);

    return result;
}

epub_err_t epub_writer_save_memory(epub_writer_t *writer, uint8_t **out_data,
                                   size_t *out_len) {
    if (!writer || !out_data || !out_len) return EPUB_ERR_NULL_ARG;

    *out_data = NULL;
    *out_len  = 0;

    char tmp_path[] = "/tmp/libepub_wXXXXXX.epub";
    int fd = mkstemps(tmp_path, 5);
    if (fd < 0) return EPUB_ERR_IO;
    close(fd);

    epub_err_t err = epub_writer_save(writer, tmp_path);
    if (err != EPUB_OK) { remove(tmp_path); return err; }

    FILE *f = fopen(tmp_path, "rb");
    if (!f) { remove(tmp_path); return EPUB_ERR_IO; }

    fseek(f, 0, SEEK_END);
    long fsz = ftell(f);
    rewind(f);

    if (fsz <= 0) { fclose(f); remove(tmp_path); return EPUB_ERR_IO; }

    uint8_t *buf = malloc((size_t)fsz);
    if (!buf) { fclose(f); remove(tmp_path); return EPUB_ERR_OUT_OF_MEMORY; }

    if (fread(buf, 1, (size_t)fsz, f) != (size_t)fsz) {
        free(buf); fclose(f); remove(tmp_path);
        return EPUB_ERR_IO;
    }

    fclose(f);
    remove(tmp_path);

    *out_data = buf;
    *out_len  = (size_t)fsz;
    return EPUB_OK;
}
