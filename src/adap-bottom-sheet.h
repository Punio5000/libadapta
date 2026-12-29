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

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define ADAP_TYPE_BOTTOM_SHEET (adap_bottom_sheet_get_type())

ADAP_AVAILABLE_IN_1_6
G_DECLARE_FINAL_TYPE (AdapBottomSheet, adap_bottom_sheet, ADAP, BOTTOM_SHEET, GtkWidget)

ADAP_AVAILABLE_IN_1_6
GtkWidget *adap_bottom_sheet_new (void);

ADAP_AVAILABLE_IN_1_6
GtkWidget *adap_bottom_sheet_get_content (AdapBottomSheet *self);
ADAP_AVAILABLE_IN_1_6
void       adap_bottom_sheet_set_content (AdapBottomSheet *self,
                                         GtkWidget      *content);

ADAP_AVAILABLE_IN_1_6
GtkWidget *adap_bottom_sheet_get_sheet (AdapBottomSheet *self);
ADAP_AVAILABLE_IN_1_6
void       adap_bottom_sheet_set_sheet (AdapBottomSheet *self,
                                       GtkWidget      *sheet);

ADAP_AVAILABLE_IN_1_6
GtkWidget *adap_bottom_sheet_get_bottom_bar (AdapBottomSheet *self);
ADAP_AVAILABLE_IN_1_6
void       adap_bottom_sheet_set_bottom_bar (AdapBottomSheet *self,
                                            GtkWidget      *bottom_bar);

ADAP_AVAILABLE_IN_1_6
gboolean adap_bottom_sheet_get_open (AdapBottomSheet *self);
ADAP_AVAILABLE_IN_1_6
void     adap_bottom_sheet_set_open (AdapBottomSheet *self,
                                    gboolean        open);

ADAP_AVAILABLE_IN_1_6
float adap_bottom_sheet_get_align (AdapBottomSheet *self);
ADAP_AVAILABLE_IN_1_6
void  adap_bottom_sheet_set_align (AdapBottomSheet *self,
                                  float           align);

ADAP_AVAILABLE_IN_1_6
gboolean adap_bottom_sheet_get_full_width (AdapBottomSheet *self);
ADAP_AVAILABLE_IN_1_6
void     adap_bottom_sheet_set_full_width (AdapBottomSheet *self,
                                          gboolean        full_width);

ADAP_AVAILABLE_IN_1_6
gboolean adap_bottom_sheet_get_show_drag_handle (AdapBottomSheet *self);
ADAP_AVAILABLE_IN_1_6
void     adap_bottom_sheet_set_show_drag_handle (AdapBottomSheet *self,
                                                gboolean        show_drag_handle);

ADAP_AVAILABLE_IN_1_6
gboolean adap_bottom_sheet_get_modal (AdapBottomSheet *self);
ADAP_AVAILABLE_IN_1_6
void     adap_bottom_sheet_set_modal (AdapBottomSheet *self,
                                     gboolean        modal);

ADAP_AVAILABLE_IN_1_6
gboolean adap_bottom_sheet_get_can_open (AdapBottomSheet *self);
ADAP_AVAILABLE_IN_1_6
void     adap_bottom_sheet_set_can_open (AdapBottomSheet *self,
                                        gboolean        can_open);

ADAP_AVAILABLE_IN_1_6
gboolean adap_bottom_sheet_get_can_close (AdapBottomSheet *self);
ADAP_AVAILABLE_IN_1_6
void     adap_bottom_sheet_set_can_close (AdapBottomSheet *self,
                                         gboolean        can_close);

ADAP_AVAILABLE_IN_1_6
int adap_bottom_sheet_get_sheet_height (AdapBottomSheet *self);
ADAP_AVAILABLE_IN_1_6
int adap_bottom_sheet_get_bottom_bar_height (AdapBottomSheet *self);

ADAP_AVAILABLE_IN_1_7
gboolean adap_bottom_sheet_get_reveal_bottom_bar (AdapBottomSheet *self);
ADAP_AVAILABLE_IN_1_7
void     adap_bottom_sheet_set_reveal_bottom_bar (AdapBottomSheet *self,
                                                 gboolean        reveal);

G_END_DECLS
