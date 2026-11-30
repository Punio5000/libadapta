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

#define ADAP_TYPE_SHORTCUTS_ITEM (adap_shortcuts_item_get_type())

ADAP_AVAILABLE_IN_1_8
G_DECLARE_FINAL_TYPE (AdapShortcutsItem, adap_shortcuts_item, ADAP, SHORTCUTS_ITEM, GObject)

ADAP_AVAILABLE_IN_1_8
AdapShortcutsItem *adap_shortcuts_item_new (const char *title,
                                          const char *accelerator) G_GNUC_WARN_UNUSED_RESULT;

ADAP_AVAILABLE_IN_1_8
AdapShortcutsItem *adap_shortcuts_item_new_from_action (const char *title,
                                                      const char *action_name) G_GNUC_WARN_UNUSED_RESULT;

ADAP_AVAILABLE_IN_1_8
const char *adap_shortcuts_item_get_title (AdapShortcutsItem *self);
ADAP_AVAILABLE_IN_1_8
void        adap_shortcuts_item_set_title (AdapShortcutsItem *self,
                                          const char       *title);

ADAP_AVAILABLE_IN_1_8
const char *adap_shortcuts_item_get_subtitle (AdapShortcutsItem *self);
ADAP_AVAILABLE_IN_1_8
void        adap_shortcuts_item_set_subtitle (AdapShortcutsItem *self,
                                             const char       *subtitle);

ADAP_AVAILABLE_IN_1_8
const char *adap_shortcuts_item_get_accelerator (AdapShortcutsItem *self);
ADAP_AVAILABLE_IN_1_8
void        adap_shortcuts_item_set_accelerator (AdapShortcutsItem *self,
                                                const char       *accelerator);

ADAP_AVAILABLE_IN_1_8
const char *adap_shortcuts_item_get_action_name (AdapShortcutsItem *self);
ADAP_AVAILABLE_IN_1_8
void        adap_shortcuts_item_set_action_name (AdapShortcutsItem *self,
                                                const char       *action_name);

ADAP_AVAILABLE_IN_1_8
GtkTextDirection adap_shortcuts_item_get_direction (AdapShortcutsItem  *self);
ADAP_AVAILABLE_IN_1_8
void             adap_shortcuts_item_set_direction (AdapShortcutsItem  *self,
                                                   GtkTextDirection   direction);

G_END_DECLS
