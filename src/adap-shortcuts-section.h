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

#include "adap-shortcuts-item.h"

#include <glib-object.h>

G_BEGIN_DECLS

#define ADAP_TYPE_SHORTCUTS_SECTION (adap_shortcuts_section_get_type())

ADAP_AVAILABLE_IN_1_8
G_DECLARE_FINAL_TYPE (AdapShortcutsSection, adap_shortcuts_section, ADAP, SHORTCUTS_SECTION, GObject)

ADAP_AVAILABLE_IN_1_8
AdapShortcutsSection *adap_shortcuts_section_new (const char *title) G_GNUC_WARN_UNUSED_RESULT;

ADAP_AVAILABLE_IN_1_8
const char *adap_shortcuts_section_get_title (AdapShortcutsSection *self);
ADAP_AVAILABLE_IN_1_8
void        adap_shortcuts_section_set_title (AdapShortcutsSection *self,
                                             const char          *title);

ADAP_AVAILABLE_IN_1_8
void adap_shortcuts_section_add (AdapShortcutsSection *self,
                                AdapShortcutsItem    *item);

G_END_DECLS
