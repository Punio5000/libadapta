/*
 * Copyright (C) 2024 Alice Mikhaylenko <alicem@gnome.org>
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

#define ADAP_TYPE_SPINNER_PAINTABLE (adap_spinner_paintable_get_type ())

ADAP_AVAILABLE_IN_1_6
G_DECLARE_FINAL_TYPE (AdapSpinnerPaintable, adap_spinner_paintable, ADAP, SPINNER_PAINTABLE, GObject)

ADAP_AVAILABLE_IN_1_6
AdapSpinnerPaintable *adap_spinner_paintable_new (GtkWidget *widget) G_GNUC_WARN_UNUSED_RESULT;

ADAP_AVAILABLE_IN_1_6
GtkWidget *adap_spinner_paintable_get_widget (AdapSpinnerPaintable *self);
ADAP_AVAILABLE_IN_1_6
void       adap_spinner_paintable_set_widget (AdapSpinnerPaintable *self,
                                             GtkWidget           *widget);

G_END_DECLS
