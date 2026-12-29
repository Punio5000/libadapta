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

#define ADAP_TYPE_LAYOUT_SLOT (adap_layout_slot_get_type())

ADAP_AVAILABLE_IN_1_6
G_DECLARE_FINAL_TYPE (AdapLayoutSlot, adap_layout_slot, ADAP, LAYOUT_SLOT, GtkWidget)

ADAP_AVAILABLE_IN_1_6
GtkWidget *adap_layout_slot_new (const char *id);

ADAP_AVAILABLE_IN_1_6
const char *adap_layout_slot_get_slot_id (AdapLayoutSlot *self);

G_END_DECLS
