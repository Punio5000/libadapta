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

#include "adap-dialog.h"
#include "adap-shortcuts-section.h"

G_BEGIN_DECLS

#define ADAP_TYPE_SHORTCUTS_DIALOG (adap_shortcuts_dialog_get_type())

ADAP_AVAILABLE_IN_1_8
G_DECLARE_FINAL_TYPE (AdapShortcutsDialog, adap_shortcuts_dialog, ADAP, SHORTCUTS_DIALOG, AdapDialog)

ADAP_AVAILABLE_IN_1_8
AdapDialog *adap_shortcuts_dialog_new (void) G_GNUC_WARN_UNUSED_RESULT;

ADAP_AVAILABLE_IN_1_8
void adap_shortcuts_dialog_add (AdapShortcutsDialog  *self,
                               AdapShortcutsSection *section);

G_END_DECLS
