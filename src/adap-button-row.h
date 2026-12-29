/*
 * Copyright (C) 2023-2024 GNOME Foundation Inc.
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

#include "adap-preferences-row.h"

G_BEGIN_DECLS

#define ADAP_TYPE_BUTTON_ROW (adap_button_row_get_type())

ADAP_AVAILABLE_IN_1_6
G_DECLARE_FINAL_TYPE (AdapButtonRow, adap_button_row, ADAP, BUTTON_ROW, AdapPreferencesRow)

ADAP_AVAILABLE_IN_1_6
GtkWidget *adap_button_row_new (void) G_GNUC_WARN_UNUSED_RESULT;

ADAP_AVAILABLE_IN_1_6
const char *adap_button_row_get_start_icon_name (AdapButtonRow *self);
ADAP_AVAILABLE_IN_1_6
void        adap_button_row_set_start_icon_name (AdapButtonRow *self,
                                                const char   *icon_name);

ADAP_AVAILABLE_IN_1_6
const char *adap_button_row_get_end_icon_name (AdapButtonRow *self);
ADAP_AVAILABLE_IN_1_6
void        adap_button_row_set_end_icon_name (AdapButtonRow *self,
                                              const char   *icon_name);

G_END_DECLS
