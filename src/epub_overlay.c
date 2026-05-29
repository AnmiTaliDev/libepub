/*
 * SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: AGPL-3.0-or-later
 */

#include <stdlib.h>
#include "epub_internal.h"

void epub_overlay_free(epub_overlay_t *overlay) {
    if (!overlay) return;
    free(overlay->smil_path);
    for (size_t i = 0; i < overlay->sync_count; i++) {
        free(overlay->audio_clips[i]);
        free(overlay->text_srcs[i]);
    }
    free(overlay->audio_clips);
    free(overlay->text_srcs);
    free(overlay);
}
