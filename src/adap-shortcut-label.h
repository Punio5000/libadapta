/*
 * Copyright (C) 2025 GNOME Foundation Inc.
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

#define ADAP_TYPE_SHORTCUT_LABEL (adap_shortcut_label_get_type())

ADAP_AVAILABLE_IN_1_8
G_DECLARE_FINAL_TYPE (AdapShortcutLabel, adap_shortcut_label, ADAP, SHORTCUT_LABEL, GtkWidget)

ADAP_AVAILABLE_IN_1_8
GtkWidget *adap_shortcut_label_new (const char *accelerator) G_GNUC_WARN_UNUSED_RESULT;

ADAP_AVAILABLE_IN_1_8
const char *adap_shortcut_label_get_accelerator (AdapShortcutLabel *self);
ADAP_AVAILABLE_IN_1_8
void        adap_shortcut_label_set_accelerator (AdapShortcutLabel *self,
                                                const char       *accelerator);

ADAP_AVAILABLE_IN_1_8
const char *adap_shortcut_label_get_disabled_text (AdapShortcutLabel *self);
ADAP_AVAILABLE_IN_1_8
void        adap_shortcut_label_set_disabled_text (AdapShortcutLabel *self,
                                                  const char       *disabled_text);

G_END_DECLS
