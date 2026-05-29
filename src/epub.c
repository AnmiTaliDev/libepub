/*
 * SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: AGPL-3.0-or-later
 */

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <libxml/parser.h>
#include <libxml/tree.h>
#include <libxml/xpath.h>
#include <libxml/xpathInternals.h>
#include "epub_internal.h"
#include "../include/epub/epub.h"
#include "../include/epub/epub_xml.h"

#ifdef __GNUC__
static __thread epub_err_t tl_last_error = EPUB_OK;
#else
static epub_err_t tl_last_error = EPUB_OK;
#endif

void epub_set_last_error(epub_err_t err) {
    tl_last_error = err;
}

epub_err_t epub_last_error(void) {
    return tl_last_error;
}

static epub_err_t parse_container(epub_t *epub) {
    char *buf = NULL;
    size_t sz = 0;
    epub_err_t err = epub_zip_read_file(epub->path, "META-INF/container.xml", &buf, &sz);
    if (err != EPUB_OK) return err;

    xmlDocPtr doc = xmlReadMemory(buf, (int)sz, "container.xml", NULL, 0);
    free(buf);
    if (!doc) return EPUB_ERR_XML;

    xmlXPathContextPtr ctx = xmlXPathNewContext(doc);
    if (!ctx) { xmlFreeDoc(doc); return EPUB_ERR_XML; }

    xmlXPathRegisterNs(ctx, (const xmlChar *)"ocf",
                       (const xmlChar *)"urn:oasis:names:tc:opendocument:xmlns:container");

    xmlXPathObjectPtr obj = xmlXPathEvalExpression(
        (const xmlChar *)"//ocf:rootfile/@full-path", ctx);

    epub_err_t result = EPUB_ERR_INVALID_EPUB;
    if (obj && obj->nodesetval && obj->nodesetval->nodeNr > 0) {
        xmlNodePtr attr_node = obj->nodesetval->nodeTab[0];
        const char *full_path = (const char *)attr_node->children->content;
        if (full_path) {
            epub->opf_path = epub_strdup(full_path);
            result = epub->opf_path ? EPUB_OK : EPUB_ERR_OUT_OF_MEMORY;
        }
    }

    if (obj) xmlXPathFreeObject(obj);
    xmlXPathFreeContext(ctx);
    xmlFreeDoc(doc);
    return result;
}

static epub_err_t epub_authors_append(epub_t *epub, const char *author) {
    char *copy = epub_strdup(author);
    if (!copy) return EPUB_ERR_OUT_OF_MEMORY;
    char **tmp = realloc(epub->authors, (epub->author_count + 1) * sizeof(char *));
    if (!tmp) { free(copy); return EPUB_ERR_OUT_OF_MEMORY; }
    epub->authors = tmp;
    epub->authors[epub->author_count++] = copy;
    return EPUB_OK;
}

static epub_err_t epub_subjects_append(epub_t *epub, const char *subject) {
    char *copy = epub_strdup(subject);
    if (!copy) return EPUB_ERR_OUT_OF_MEMORY;
    char **tmp = realloc(epub->subjects, (epub->subject_count + 1) * sizeof(char *));
    if (!tmp) { free(copy); return EPUB_ERR_OUT_OF_MEMORY; }
    epub->subjects = tmp;
    epub->subjects[epub->subject_count++] = copy;
    return EPUB_OK;
}

static epub_err_t parse_opf(epub_t *epub) {
    char *buf = NULL;
    size_t sz = 0;
    epub_err_t err = epub_zip_read_file(epub->path, epub->opf_path, &buf, &sz);
    if (err != EPUB_OK) return err;

    xmlDocPtr doc = xmlReadMemory(buf, (int)sz, epub->opf_path, NULL, 0);
    free(buf);
    if (!doc) return EPUB_ERR_XML;

    xmlNodePtr root = xmlDocGetRootElement(doc);
    if (!root) { xmlFreeDoc(doc); return EPUB_ERR_INVALID_EPUB; }

    const char *ver = epub_xml_attr(root, "version");
    if (ver && ver[0] == '3')
        epub->version = EPUB_VERSION_3;
    else
        epub->version = EPUB_VERSION_2;

    typedef struct { char *id; char *href; char *media_type; } manifest_item;
    manifest_item *manifest = NULL;
    size_t manifest_count = 0;

    for (xmlNodePtr child = root->children; child; child = child->next) {
        if (child->type != XML_ELEMENT_NODE) continue;
        const char *name = (const char *)child->name;

        if (strcmp(name, "metadata") == 0) {
            for (xmlNodePtr m = child->children; m; m = m->next) {
                if (m->type != XML_ELEMENT_NODE) continue;
                const char *mn = (const char *)m->name;
                if (strcmp(mn, "title") == 0 && !epub->title)
                    epub->title = epub_xml_node_text(m);
                else if (strcmp(mn, "creator") == 0) {
                    char *a = epub_xml_node_text(m);
                    if (a) { epub_authors_append(epub, a); free(a); }
                } else if (strcmp(mn, "publisher") == 0 && !epub->publisher)
                    epub->publisher = epub_xml_node_text(m);
                else if (strcmp(mn, "language") == 0 && !epub->language)
                    epub->language = epub_xml_node_text(m);
                else if (strcmp(mn, "identifier") == 0 && !epub->identifier)
                    epub->identifier = epub_xml_node_text(m);
                else if (strcmp(mn, "date") == 0 && !epub->date)
                    epub->date = epub_xml_node_text(m);
                else if (strcmp(mn, "description") == 0 && !epub->description)
                    epub->description = epub_xml_node_text(m);
                else if (strcmp(mn, "rights") == 0 && !epub->rights)
                    epub->rights = epub_xml_node_text(m);
                else if (strcmp(mn, "subject") == 0) {
                    char *s = epub_xml_node_text(m);
                    if (s) { epub_subjects_append(epub, s); free(s); }
                }
            }
        } else if (strcmp(name, "manifest") == 0) {
            for (xmlNodePtr item = child->children; item; item = item->next) {
                if (item->type != XML_ELEMENT_NODE) continue;
                if (strcmp((const char *)item->name, "item") != 0) continue;

                const char *id = epub_xml_attr(item, "id");
                const char *href = epub_xml_attr(item, "href");
                const char *mt = epub_xml_attr(item, "media-type");
                if (!id || !href) continue;

                manifest_item *tmp = realloc(manifest,
                                             (manifest_count + 1) * sizeof(*manifest));
                if (!tmp) continue;
                manifest = tmp;
                manifest[manifest_count].id = epub_strdup(id);
                manifest[manifest_count].href = epub_strdup(href);
                manifest[manifest_count].media_type = epub_strdup(mt ? mt : "");
                manifest_count++;
            }
        }
    }

    char opf_dir[1024] = {0};
    const char *slash = strrchr(epub->opf_path, '/');
    if (slash) {
        size_t dir_len = (size_t)(slash - epub->opf_path) + 1;
        if (dir_len < sizeof(opf_dir))
            memcpy(opf_dir, epub->opf_path, dir_len);
    }

    for (xmlNodePtr child = root->children; child; child = child->next) {
        if (child->type != XML_ELEMENT_NODE) continue;
        if (strcmp((const char *)child->name, "spine") != 0) continue;

        epub_spine_t *spine = calloc(1, sizeof(*spine));
        if (!spine) break;

        for (xmlNodePtr item = child->children; item; item = item->next) {
            if (item->type != XML_ELEMENT_NODE) continue;
            if (strcmp((const char *)item->name, "itemref") != 0) continue;

            const char *idref = epub_xml_attr(item, "idref");
            const char *linear_attr = epub_xml_attr(item, "linear");
            if (!idref) continue;

            epub_spine_item_t *si = calloc(1, sizeof(*si));
            if (!si) continue;

            si->idref = epub_strdup(idref);
            si->linear = !linear_attr || strcmp(linear_attr, "no") != 0;

            for (size_t mi = 0; mi < manifest_count; mi++) {
                if (strcmp(manifest[mi].id, idref) == 0) {
                    char full_href[2048];
                    snprintf(full_href, sizeof(full_href), "%s%s",
                             opf_dir, manifest[mi].href);
                    si->href = epub_strdup(full_href);
                    si->media_type_str = epub_strdup(manifest[mi].media_type);
                    si->media_type = epub_parse_media_type(manifest[mi].media_type);
                    break;
                }
            }

            epub_spine_item_t **tmp = realloc(spine->items,
                                              (spine->count + 1) * sizeof(*spine->items));
            if (!tmp) { free(si->idref); free(si->href); free(si->media_type_str); free(si); continue; }
            spine->items = tmp;
            spine->items[spine->count++] = si;
        }

        epub->spine = spine;
        break;
    }

    for (size_t i = 0; i < manifest_count; i++) {
        free(manifest[i].id);
        free(manifest[i].href);
        free(manifest[i].media_type);
    }
    free(manifest);

    xmlFreeDoc(doc);
    return EPUB_OK;
}

static epub_err_t parse_ncx_nav(epub_t *epub, const char *ncx_path) {
    char *buf = NULL;
    size_t sz = 0;
    epub_err_t err = epub_zip_read_file(epub->path, ncx_path, &buf, &sz);
    if (err != EPUB_OK) return err;

    xmlDocPtr doc = xmlReadMemory(buf, (int)sz, ncx_path, NULL, 0);
    free(buf);
    if (!doc) return EPUB_ERR_XML;

    epub_nav_t *nav = epub_nav_new();
    if (!nav) { xmlFreeDoc(doc); return EPUB_ERR_OUT_OF_MEMORY; }

    xmlNodePtr root = xmlDocGetRootElement(doc);
    xmlNodePtr navmap = NULL;
    for (xmlNodePtr n = root ? root->children : NULL; n; n = n->next) {
        if (n->type == XML_ELEMENT_NODE && strcmp((const char *)n->name, "navMap") == 0) {
            navmap = n;
            break;
        }
    }

    if (navmap) {
        for (xmlNodePtr np = navmap->children; np; np = np->next) {
            if (np->type != XML_ELEMENT_NODE) continue;
            if (strcmp((const char *)np->name, "navPoint") != 0) continue;

            char *label = NULL, *href = NULL;
            for (xmlNodePtr c = np->children; c; c = c->next) {
                if (c->type != XML_ELEMENT_NODE) continue;
                if (strcmp((const char *)c->name, "navLabel") == 0) {
                    for (xmlNodePtr t = c->children; t; t = t->next) {
                        if (t->type == XML_ELEMENT_NODE &&
                            strcmp((const char *)t->name, "text") == 0) {
                            label = epub_xml_node_text(t);
                            break;
                        }
                    }
                } else if (strcmp((const char *)c->name, "content") == 0) {
                    const char *src = epub_xml_attr(c, "src");
                    href = epub_strdup(src);
                }
            }

            epub_err_t add_err = EPUB_OK;
            epub_nav_add_point(nav, label ? label : "", href ? href : "", NULL, &add_err);
            free(label);
            free(href);
        }
    }

    epub->nav = nav;
    xmlFreeDoc(doc);
    return EPUB_OK;
}

static epub_t *epub_alloc(void) {
    return calloc(1, sizeof(epub_t));
}

epub_t *epub_open(const char *path, epub_err_t *err) {
    epub_err_t local_err = EPUB_OK;
    if (!err) err = &local_err;

    if (!path) { *err = EPUB_ERR_NULL_ARG; epub_set_last_error(*err); return NULL; }

    epub_t *epub = epub_alloc();
    if (!epub) { *err = EPUB_ERR_OUT_OF_MEMORY; epub_set_last_error(*err); return NULL; }

    epub->path = epub_strdup(path);
    if (!epub->path) {
        free(epub);
        *err = EPUB_ERR_OUT_OF_MEMORY;
        epub_set_last_error(*err);
        return NULL;
    }

    *err = parse_container(epub);
    if (*err != EPUB_OK) { epub_set_last_error(*err); epub_close(epub); return NULL; }

    *err = parse_opf(epub);
    if (*err != EPUB_OK) { epub_set_last_error(*err); epub_close(epub); return NULL; }

    if (epub->version == EPUB_VERSION_2) {
        char ncx_path[2048];
        const char *sl = strrchr(epub->opf_path, '/');
        if (sl) {
            size_t dir_len = (size_t)(sl - epub->opf_path) + 1;
            snprintf(ncx_path, sizeof(ncx_path), "%.*s%s",
                     (int)dir_len, epub->opf_path, "toc.ncx");
        } else {
            snprintf(ncx_path, sizeof(ncx_path), "toc.ncx");
        }
        parse_ncx_nav(epub, ncx_path);
    }

    *err = EPUB_OK;
    epub_set_last_error(EPUB_OK);
    return epub;
}

epub_t *epub_open_memory(const uint8_t *data, size_t len, epub_err_t *err) {
    epub_err_t local_err = EPUB_OK;
    if (!err) err = &local_err;

    if (!data || len == 0) { *err = EPUB_ERR_NULL_ARG; epub_set_last_error(*err); return NULL; }

    char tmp_path[] = "/tmp/libepub_XXXXXX.epub";
    int fd = mkstemps(tmp_path, 5);
    if (fd < 0) { *err = EPUB_ERR_IO; epub_set_last_error(*err); return NULL; }

    size_t written = 0;
    while (written < len) {
        ssize_t n = write(fd, data + written, len - written);
        if (n <= 0) {
            close(fd);
            remove(tmp_path);
            *err = EPUB_ERR_IO;
            epub_set_last_error(*err);
            return NULL;
        }
        written += (size_t)n;
    }
    close(fd);

    epub_t *epub = epub_open(tmp_path, err);
    if (!epub) { remove(tmp_path); return NULL; }

    epub->is_temp = 1;
    return epub;
}

void epub_close(epub_t *epub) {
    if (!epub) return;
    if (epub->is_temp && epub->path)
        remove(epub->path);
    free(epub->path);
    free(epub->opf_path);
    free(epub->title);
    for (size_t i = 0; i < epub->author_count; i++) free(epub->authors[i]);
    free(epub->authors);
    free(epub->publisher);
    free(epub->language);
    free(epub->identifier);
    free(epub->date);
    free(epub->description);
    free(epub->rights);
    for (size_t i = 0; i < epub->subject_count; i++) free(epub->subjects[i]);
    free(epub->subjects);
    epub_spine_free(epub->spine);
    epub_nav_free(epub->nav);
    free(epub);
}

epub_err_t epub_save(epub_t *epub, const char *path) {
    if (!epub || !path) return EPUB_ERR_NULL_ARG;
    (void)path;
    return EPUB_ERR_UNSUPPORTED;
}

epub_err_t epub_list_entries(const epub_t *epub, char ***out_names, size_t *out_count) {
    if (!epub || !out_names || !out_count) return EPUB_ERR_NULL_ARG;
    return epub_zip_list_entries(epub->path, out_names, out_count);
}

uint8_t *epub_read_entry(const epub_t *epub, const char *entry_path, size_t *out_size) {
    if (!epub || !entry_path || !out_size) { if (out_size) *out_size = 0; return NULL; }
    char *buf = NULL;
    epub_err_t err = epub_zip_read_file(epub->path, entry_path, &buf, out_size);
    if (err != EPUB_OK) return NULL;
    return (uint8_t *)buf;
}

xmlDoc *epub_spine_item_get_xmldoc(const epub_t *epub, const epub_spine_item_t *item) {
    if (!epub || !item) return NULL;
    epub_spine_item_t *mi = (epub_spine_item_t *)item;
    if (mi->xmldoc) return mi->xmldoc;

    size_t sz = 0;
    char *buf = NULL;
    epub_err_t err = epub_zip_read_file(epub->path, item->href, &buf, &sz);
    if (err != EPUB_OK) return NULL;

    mi->xmldoc = xmlReadMemory(buf, (int)sz, item->href, NULL, 0);
    free(buf);
    return mi->xmldoc;
}
