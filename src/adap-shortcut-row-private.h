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

#include "adap-preferences-row.h"
#include "adap-shortcuts-item.h"

G_BEGIN_DECLS

#define ADAP_TYPE_SHORTCUT_ROW (adap_shortcut_row_get_type())

G_DECLARE_FINAL_TYPE (AdapShortcutRow, adap_shortcut_row, ADAP, SHORTCUT_ROW, AdapPreferencesRow)

GtkWidget *adap_shortcut_row_new (AdapShortcutsItem *item) G_GNUC_WARN_UNUSED_RESULT;

AdapShortcutsItem *adap_shortcut_row_get_item (AdapShortcutRow *self);

G_END_DECLS
