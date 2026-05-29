/*
 * SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: AGPL-3.0-or-later
 */

#ifndef EPUB_XML_H
#define EPUB_XML_H

#include <libxml/tree.h>
#include "epub_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Escape-hatch: get the parsed libxml2 document for a spine item.
 *
 * The document is parsed and cached on first call. Ownership stays with the
 * epub_spine_item_t — do NOT call xmlFreeDoc() on the returned pointer.
 * The document is freed when epub_close() is called.
 *
 * @param epub  Opened EPUB handle (needed to read from ZIP on first access).
 * @param item  Spine item whose XML document to obtain.
 * @return Pointer to xmlDoc, or NULL on parse failure.
 * @note This header requires libxml2 to be available to the caller.
 */
xmlDoc *epub_spine_item_get_xmldoc(const epub_t *epub, const epub_spine_item_t *item);

#ifdef __cplusplus
}
#endif

#endif /* EPUB_XML_H */
