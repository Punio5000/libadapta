/*
 * Copyright (C) 2021 Purism SPC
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

#include "adap-wrap-layout.h"
#include "adap-length-unit.h"

G_BEGIN_DECLS

#define ADAP_TYPE_WRAP_BOX (adap_wrap_box_get_type())

ADAP_AVAILABLE_IN_1_7
G_DECLARE_FINAL_TYPE (AdapWrapBox, adap_wrap_box, ADAP, WRAP_BOX, GtkWidget)

ADAP_AVAILABLE_IN_1_7
GtkWidget *adap_wrap_box_new (void) G_GNUC_WARN_UNUSED_RESULT;

ADAP_AVAILABLE_IN_1_7
int  adap_wrap_box_get_child_spacing (AdapWrapBox *self);
ADAP_AVAILABLE_IN_1_7
void adap_wrap_box_set_child_spacing (AdapWrapBox *self,
                                     int         child_spacing);

ADAP_AVAILABLE_IN_1_7
AdapLengthUnit adap_wrap_box_get_child_spacing_unit (AdapWrapBox    *self);
ADAP_AVAILABLE_IN_1_7
void          adap_wrap_box_set_child_spacing_unit (AdapWrapBox    *self,
                                                   AdapLengthUnit  unit);

ADAP_AVAILABLE_IN_1_7
AdapPackDirection adap_wrap_box_get_pack_direction (AdapWrapBox       *self);
ADAP_AVAILABLE_IN_1_7
void             adap_wrap_box_set_pack_direction (AdapWrapBox       *self,
                                                  AdapPackDirection  pack_direction);

ADAP_AVAILABLE_IN_1_7
float adap_wrap_box_get_align (AdapWrapBox *self);
ADAP_AVAILABLE_IN_1_7
void  adap_wrap_box_set_align (AdapWrapBox *self,
                              float       align);

ADAP_AVAILABLE_IN_1_7
AdapJustifyMode adap_wrap_box_get_justify (AdapWrapBox     *self);
ADAP_AVAILABLE_IN_1_7
void           adap_wrap_box_set_justify (AdapWrapBox     *self,
                                         AdapJustifyMode  justify);

ADAP_AVAILABLE_IN_1_7
gboolean adap_wrap_box_get_justify_last_line (AdapWrapBox *self);
ADAP_AVAILABLE_IN_1_7
void     adap_wrap_box_set_justify_last_line (AdapWrapBox *self,
                                             gboolean    justify_last_line);

ADAP_AVAILABLE_IN_1_7
int  adap_wrap_box_get_line_spacing (AdapWrapBox *self);
ADAP_AVAILABLE_IN_1_7
void adap_wrap_box_set_line_spacing (AdapWrapBox *self,
                                    int         line_spacing);

ADAP_AVAILABLE_IN_1_7
AdapLengthUnit adap_wrap_box_get_line_spacing_unit (AdapWrapBox    *self);
ADAP_AVAILABLE_IN_1_7
void          adap_wrap_box_set_line_spacing_unit (AdapWrapBox    *self,
                                                  AdapLengthUnit  unit);

ADAP_AVAILABLE_IN_1_7
gboolean adap_wrap_box_get_line_homogeneous (AdapWrapBox *self);
ADAP_AVAILABLE_IN_1_7
void     adap_wrap_box_set_line_homogeneous (AdapWrapBox *self,
                                            gboolean    homogeneous);

ADAP_AVAILABLE_IN_1_7
int  adap_wrap_box_get_natural_line_length (AdapWrapBox *self);
ADAP_AVAILABLE_IN_1_7
void adap_wrap_box_set_natural_line_length (AdapWrapBox *self,
                                           int         natural_line_length);

ADAP_AVAILABLE_IN_1_7
AdapLengthUnit adap_wrap_box_get_natural_line_length_unit (AdapWrapBox    *self);
ADAP_AVAILABLE_IN_1_7
void          adap_wrap_box_set_natural_line_length_unit (AdapWrapBox    *self,
                                                         AdapLengthUnit  unit);

ADAP_AVAILABLE_IN_1_7
gboolean adap_wrap_box_get_wrap_reverse (AdapWrapBox *self);
ADAP_AVAILABLE_IN_1_7
void     adap_wrap_box_set_wrap_reverse (AdapWrapBox *self,
                                        gboolean    wrap_reverse);

ADAP_AVAILABLE_IN_1_7
AdapWrapPolicy adap_wrap_box_get_wrap_policy (AdapWrapBox *self);
ADAP_AVAILABLE_IN_1_7
void          adap_wrap_box_set_wrap_policy (AdapWrapBox    *self,
                                            AdapWrapPolicy  wrap_policy);

ADAP_AVAILABLE_IN_1_7
void adap_wrap_box_insert_child_after  (AdapWrapBox *self,
                                       GtkWidget  *child,
                                       GtkWidget  *sibling);
ADAP_AVAILABLE_IN_1_7
void adap_wrap_box_reorder_child_after (AdapWrapBox *self,
                                       GtkWidget  *child,
                                       GtkWidget  *sibling);

ADAP_AVAILABLE_IN_1_7
void adap_wrap_box_append  (AdapWrapBox *self,
                           GtkWidget  *child);
ADAP_AVAILABLE_IN_1_7
void adap_wrap_box_prepend (AdapWrapBox *self,
                           GtkWidget  *child);
ADAP_AVAILABLE_IN_1_7
void adap_wrap_box_remove  (AdapWrapBox *self,
                           GtkWidget  *child);

ADAP_AVAILABLE_IN_1_8
void adap_wrap_box_remove_all (AdapWrapBox *self);

G_END_DECLS
