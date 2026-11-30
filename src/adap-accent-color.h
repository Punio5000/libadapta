/*
 * Copyright (C) 2023 Christopher Davis <christopherdavis@gnome.org>
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 */

#pragma once

#if !defined(_ADAPTA_INSIDE) && !defined(ADAPTA_COMPILATION)
#error "Only <adapta.h> can be included directly."
#endif

#include "adap-version.h"

#include <gtk/gtk.h>

G_BEGIN_DECLS

typedef enum {
  ADAP_ACCENT_COLOR_BLUE,
  ADAP_ACCENT_COLOR_TEAL,
  ADAP_ACCENT_COLOR_GREEN,
  ADAP_ACCENT_COLOR_YELLOW,
  ADAP_ACCENT_COLOR_ORANGE,
  ADAP_ACCENT_COLOR_RED,
  ADAP_ACCENT_COLOR_PINK,
  ADAP_ACCENT_COLOR_PURPLE,
  ADAP_ACCENT_COLOR_SLATE,
} AdapAccentColor;

ADAP_AVAILABLE_IN_1_6
void adap_accent_color_to_rgba (AdapAccentColor  self,
                               GdkRGBA        *rgba);

ADAP_AVAILABLE_IN_1_6
void adap_accent_color_to_standalone_rgba (AdapAccentColor  self,
                                          gboolean        dark,
                                          GdkRGBA        *rgba);

ADAP_AVAILABLE_IN_1_6
void adap_rgba_to_standalone (const GdkRGBA *rgba,
                             gboolean       dark,
                             GdkRGBA       *standalone_rgba);

G_END_DECLS
