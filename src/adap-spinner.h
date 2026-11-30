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

#define ADAP_TYPE_SPINNER (adap_spinner_get_type ())

ADAP_AVAILABLE_IN_1_6
G_DECLARE_FINAL_TYPE (AdapSpinner, adap_spinner, ADAP, SPINNER, GtkWidget)

ADAP_AVAILABLE_IN_1_6
GtkWidget *adap_spinner_new (void) G_GNUC_WARN_UNUSED_RESULT;

G_END_DECLS
