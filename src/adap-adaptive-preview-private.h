/*
 * Copyright (C) 2024 GNOME Foundation Inc.
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * Author: Alice Mikhaylenko <alicem@gnome.org>
 */

#pragma once

#if !defined(_ADAPTA_INSIDE) && !defined(ADAPTA_COMPILATION)
#error "Only <adapta.h> can be included directly."
#endif

#include "adap-version.h"

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define ADAP_TYPE_ADAPTIVE_PREVIEW (adap_adaptive_preview_get_type())

G_DECLARE_FINAL_TYPE (AdapAdaptivePreview, adap_adaptive_preview, ADAP, ADAPTIVE_PREVIEW, GtkWidget)

GtkWidget *adap_adaptive_preview_new (void) G_GNUC_WARN_UNUSED_RESULT;

GtkWidget *adap_adaptive_preview_get_child (AdapAdaptivePreview *self);
void       adap_adaptive_preview_set_child (AdapAdaptivePreview *self,
                                           GtkWidget          *child);

gboolean adap_adaptive_preview_get_window_controls (AdapAdaptivePreview *self);
void     adap_adaptive_preview_set_window_controls (AdapAdaptivePreview *self,
                                                   gboolean            window_controls);

gboolean adap_adaptive_preview_get_scale_to_fit (AdapAdaptivePreview *self);
void     adap_adaptive_preview_set_scale_to_fit (AdapAdaptivePreview *self,
                                                gboolean            scale_to_fit);

gboolean adap_adaptive_preview_get_highlight_bezel (AdapAdaptivePreview *self);
void     adap_adaptive_preview_set_highlight_bezel (AdapAdaptivePreview *self,
                                                   gboolean            highlight_bezel);

GtkWidget *adap_adaptive_preview_get_screen (AdapAdaptivePreview *self);

G_END_DECLS
