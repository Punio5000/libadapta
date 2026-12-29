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

#include "adap-length-unit.h"

G_BEGIN_DECLS

#define ADAP_TYPE_WRAP_LAYOUT (adap_wrap_layout_get_type())

ADAP_AVAILABLE_IN_1_7
G_DECLARE_FINAL_TYPE (AdapWrapLayout, adap_wrap_layout, ADAP, WRAP_LAYOUT, GtkLayoutManager)

typedef enum {
  ADAP_JUSTIFY_NONE,
  ADAP_JUSTIFY_FILL,
  ADAP_JUSTIFY_SPREAD,
} AdapJustifyMode;

typedef enum {
  ADAP_PACK_START_TO_END,
  ADAP_PACK_END_TO_START,
} AdapPackDirection;

typedef enum {
  ADAP_WRAP_MINIMUM,
  ADAP_WRAP_NATURAL,
} AdapWrapPolicy;

ADAP_AVAILABLE_IN_1_7
GtkLayoutManager *adap_wrap_layout_new (void) G_GNUC_WARN_UNUSED_RESULT;

ADAP_AVAILABLE_IN_1_7
int  adap_wrap_layout_get_child_spacing (AdapWrapLayout *self);
ADAP_AVAILABLE_IN_1_7
void adap_wrap_layout_set_child_spacing (AdapWrapLayout *self,
                                        int            child_spacing);

ADAP_AVAILABLE_IN_1_7
AdapLengthUnit adap_wrap_layout_get_child_spacing_unit (AdapWrapLayout *self);
ADAP_AVAILABLE_IN_1_7
void          adap_wrap_layout_set_child_spacing_unit (AdapWrapLayout *self,
                                                      AdapLengthUnit  unit);

ADAP_AVAILABLE_IN_1_7
AdapPackDirection adap_wrap_layout_get_pack_direction (AdapWrapLayout    *self);
ADAP_AVAILABLE_IN_1_7
void             adap_wrap_layout_set_pack_direction (AdapWrapLayout    *self,
                                                     AdapPackDirection  pack_direction);

ADAP_AVAILABLE_IN_1_7
float adap_wrap_layout_get_align (AdapWrapLayout *self);
ADAP_AVAILABLE_IN_1_7
void  adap_wrap_layout_set_align (AdapWrapLayout *self,
                                 float          align);

ADAP_AVAILABLE_IN_1_7
AdapJustifyMode adap_wrap_layout_get_justify (AdapWrapLayout  *self);
ADAP_AVAILABLE_IN_1_7
void           adap_wrap_layout_set_justify (AdapWrapLayout  *self,
                                            AdapJustifyMode  justify);

ADAP_AVAILABLE_IN_1_7
gboolean adap_wrap_layout_get_justify_last_line (AdapWrapLayout *self);
ADAP_AVAILABLE_IN_1_7
void     adap_wrap_layout_set_justify_last_line (AdapWrapLayout *self,
                                                gboolean       justify_last_line);

ADAP_AVAILABLE_IN_1_7
int  adap_wrap_layout_get_line_spacing (AdapWrapLayout *self);
ADAP_AVAILABLE_IN_1_7
void adap_wrap_layout_set_line_spacing (AdapWrapLayout *self,
                                       int            line_spacing);

ADAP_AVAILABLE_IN_1_7
AdapLengthUnit adap_wrap_layout_get_line_spacing_unit (AdapWrapLayout *self);
ADAP_AVAILABLE_IN_1_7
void          adap_wrap_layout_set_line_spacing_unit (AdapWrapLayout *self,
                                                     AdapLengthUnit  unit);

ADAP_AVAILABLE_IN_1_7
gboolean adap_wrap_layout_get_line_homogeneous (AdapWrapLayout *self);
ADAP_AVAILABLE_IN_1_7
void     adap_wrap_layout_set_line_homogeneous (AdapWrapLayout *self,
                                               gboolean       homogeneous);

ADAP_AVAILABLE_IN_1_7
int  adap_wrap_layout_get_natural_line_length (AdapWrapLayout *self);
ADAP_AVAILABLE_IN_1_7
void adap_wrap_layout_set_natural_line_length (AdapWrapLayout *self,
                                              int            natural_line_length);

ADAP_AVAILABLE_IN_1_7
AdapLengthUnit adap_wrap_layout_get_natural_line_length_unit (AdapWrapLayout *self);
ADAP_AVAILABLE_IN_1_7
void          adap_wrap_layout_set_natural_line_length_unit (AdapWrapLayout *self,
                                                            AdapLengthUnit  unit);

ADAP_AVAILABLE_IN_1_7
gboolean adap_wrap_layout_get_wrap_reverse (AdapWrapLayout *self);
ADAP_AVAILABLE_IN_1_7
void     adap_wrap_layout_set_wrap_reverse (AdapWrapLayout *self,
                                           gboolean       wrap_reverse);

ADAP_AVAILABLE_IN_1_7
AdapWrapPolicy adap_wrap_layout_get_wrap_policy (AdapWrapLayout *self);
ADAP_AVAILABLE_IN_1_7
void          adap_wrap_layout_set_wrap_policy (AdapWrapLayout *self,
                                               AdapWrapPolicy  wrap_policy);

G_END_DECLS
