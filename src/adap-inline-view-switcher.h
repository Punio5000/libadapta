/*
 * Copyright (C) 2023 Maximiliano Sandoval <msandova@gnome.org>
 * Copyright (C) 2024 GNOME Foundation Inc.
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 */

#pragma once

#if !defined(_ADAPTA_INSIDE) && !defined(ADAPTA_COMPILATION)
#error "Only <adapta.h> can be included directly."
#endif

#include "adap-version.h"

#include <gtk/gtk.h>

#include "adap-enums.h"
#include "adap-view-stack.h"

G_BEGIN_DECLS

typedef enum {
  ADAP_INLINE_VIEW_SWITCHER_LABELS,
  ADAP_INLINE_VIEW_SWITCHER_ICONS,
  ADAP_INLINE_VIEW_SWITCHER_BOTH,
} AdapInlineViewSwitcherDisplayMode;

#define ADAP_TYPE_INLINE_VIEW_SWITCHER (adap_inline_view_switcher_get_type ())

ADAP_AVAILABLE_IN_1_7
G_DECLARE_FINAL_TYPE (AdapInlineViewSwitcher, adap_inline_view_switcher, ADAP, INLINE_VIEW_SWITCHER, GtkWidget)

ADAP_AVAILABLE_IN_1_7
GtkWidget *adap_inline_view_switcher_new (void) G_GNUC_WARN_UNUSED_RESULT;

ADAP_AVAILABLE_IN_1_7
AdapViewStack *adap_inline_view_switcher_get_stack (AdapInlineViewSwitcher *self);
ADAP_AVAILABLE_IN_1_7
void          adap_inline_view_switcher_set_stack (AdapInlineViewSwitcher *self,
                                                  AdapViewStack          *stack);

ADAP_AVAILABLE_IN_1_7
AdapInlineViewSwitcherDisplayMode adap_inline_view_switcher_get_display_mode (AdapInlineViewSwitcher            *self);
ADAP_AVAILABLE_IN_1_7
void                             adap_inline_view_switcher_set_display_mode (AdapInlineViewSwitcher            *self,
                                                                            AdapInlineViewSwitcherDisplayMode  mode);

ADAP_AVAILABLE_IN_1_7
gboolean adap_inline_view_switcher_get_homogeneous (AdapInlineViewSwitcher *self);
ADAP_AVAILABLE_IN_1_7
void     adap_inline_view_switcher_set_homogeneous (AdapInlineViewSwitcher *self,
                                                   gboolean               homogeneous);

ADAP_AVAILABLE_IN_1_7
gboolean adap_inline_view_switcher_get_can_shrink (AdapInlineViewSwitcher *self);
ADAP_AVAILABLE_IN_1_7
void     adap_inline_view_switcher_set_can_shrink (AdapInlineViewSwitcher *self,
                                                  gboolean               can_shrink);

G_END_DECLS
