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

#include "adap-bottom-sheet.h"

G_BEGIN_DECLS

void adap_bottom_sheet_set_handle_focus (AdapBottomSheet *self,
                                        gboolean        handle_focus);

void adap_bottom_sheet_set_min_natural_width (AdapBottomSheet *self,
                                             int             min_natural_width);

GtkWidget *adap_bottom_sheet_get_sheet_bin (AdapBottomSheet *self);

void adap_bottom_sheet_set_callbacks (AdapBottomSheet *self,
                                     GFunc           closing_callback,
                                     GFunc           closed_callback,
                                     gpointer        user_data);

G_END_DECLS
