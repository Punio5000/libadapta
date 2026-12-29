/*
 * Copyright (C) 2023 Purism SPC
 * Copyright (C) 2024 GNOME Foundation Inc.
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * Author: Alice Mikhaylenko <alice.mikhaylenko@puri.sm>
 */

#pragma once

#if !defined(_ADAPTA_INSIDE) && !defined(ADAPTA_COMPILATION)
#error "Only <adapta.h> can be included directly."
#endif

#include "adap-version.h"

#include <gtk/gtk.h>

#include "adap-layout.h"

G_BEGIN_DECLS

#define ADAP_TYPE_MULTI_LAYOUT_VIEW (adap_multi_layout_view_get_type())

ADAP_AVAILABLE_IN_1_6
G_DECLARE_FINAL_TYPE (AdapMultiLayoutView, adap_multi_layout_view, ADAP, MULTI_LAYOUT_VIEW, GtkWidget)

ADAP_AVAILABLE_IN_1_6
GtkWidget *adap_multi_layout_view_new (void) G_GNUC_WARN_UNUSED_RESULT;

ADAP_AVAILABLE_IN_1_6
AdapLayout *adap_multi_layout_view_get_layout (AdapMultiLayoutView *self);
ADAP_AVAILABLE_IN_1_6
void       adap_multi_layout_view_set_layout (AdapMultiLayoutView *self,
                                             AdapLayout          *layout);

ADAP_AVAILABLE_IN_1_6
const char *adap_multi_layout_view_get_layout_name (AdapMultiLayoutView *self);
ADAP_AVAILABLE_IN_1_6
void        adap_multi_layout_view_set_layout_name (AdapMultiLayoutView *self,
                                                   const char         *name);

ADAP_AVAILABLE_IN_1_6
void adap_multi_layout_view_add_layout (AdapMultiLayoutView *self,
                                       AdapLayout          *layout);

ADAP_AVAILABLE_IN_1_6
void adap_multi_layout_view_remove_layout (AdapMultiLayoutView *self,
                                          AdapLayout          *layout);
ADAP_AVAILABLE_IN_1_6
AdapLayout *adap_multi_layout_view_get_layout_by_name (AdapMultiLayoutView *self,
                                                     const char         *name);

ADAP_AVAILABLE_IN_1_6
GtkWidget *adap_multi_layout_view_get_child (AdapMultiLayoutView *self,
                                            const char         *id);
ADAP_AVAILABLE_IN_1_6
void       adap_multi_layout_view_set_child (AdapMultiLayoutView *self,
                                            const char         *id,
                                            GtkWidget          *child);

G_END_DECLS
