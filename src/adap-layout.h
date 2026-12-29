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

G_BEGIN_DECLS

#define ADAP_TYPE_LAYOUT (adap_layout_get_type())

ADAP_AVAILABLE_IN_1_6
G_DECLARE_FINAL_TYPE (AdapLayout, adap_layout, ADAP, LAYOUT, GObject)

ADAP_AVAILABLE_IN_1_6
AdapLayout *adap_layout_new (GtkWidget *content) G_GNUC_WARN_UNUSED_RESULT;

ADAP_AVAILABLE_IN_1_6
GtkWidget *adap_layout_get_content (AdapLayout *self);

ADAP_AVAILABLE_IN_1_6
const char *adap_layout_get_name (AdapLayout *self);
ADAP_AVAILABLE_IN_1_6
void        adap_layout_set_name (AdapLayout  *self,
                                 const char *name);

G_END_DECLS
