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

#include "adap-sidebar.h"
#include "adap-view-stack.h"

G_BEGIN_DECLS

#define ADAP_TYPE_VIEW_SWITCHER_SIDEBAR (adap_view_switcher_sidebar_get_type())

ADAP_AVAILABLE_IN_1_9
G_DECLARE_FINAL_TYPE (AdapViewSwitcherSidebar, adap_view_switcher_sidebar, ADAP, VIEW_SWITCHER_SIDEBAR, GtkWidget)

ADAP_AVAILABLE_IN_1_9
GtkWidget *adap_view_switcher_sidebar_new (void) G_GNUC_WARN_UNUSED_RESULT;

ADAP_AVAILABLE_IN_1_9
AdapViewStack *adap_view_switcher_sidebar_get_stack (AdapViewSwitcherSidebar *self);
ADAP_AVAILABLE_IN_1_9
void          adap_view_switcher_sidebar_set_stack (AdapViewSwitcherSidebar *self,
                                                   AdapViewStack           *stack);

ADAP_AVAILABLE_IN_1_9
AdapSidebarMode adap_view_switcher_sidebar_get_mode (AdapViewSwitcherSidebar *self);
ADAP_AVAILABLE_IN_1_9
void           adap_view_switcher_sidebar_set_mode (AdapViewSwitcherSidebar *self,
                                                   AdapSidebarMode          mode);

ADAP_AVAILABLE_IN_1_9
GtkFilter *adap_view_switcher_sidebar_get_filter (AdapViewSwitcherSidebar *self);
ADAP_AVAILABLE_IN_1_9
void       adap_view_switcher_sidebar_set_filter (AdapViewSwitcherSidebar *self,
                                                 GtkFilter              *filter);

ADAP_AVAILABLE_IN_1_9
GtkWidget *adap_view_switcher_sidebar_get_placeholder (AdapViewSwitcherSidebar *self);
ADAP_AVAILABLE_IN_1_9
void       adap_view_switcher_sidebar_set_placeholder (AdapViewSwitcherSidebar *self,
                                                      GtkWidget              *placeholder);

ADAP_AVAILABLE_IN_1_10
GtkWidget *adap_view_switcher_sidebar_get_prefix (AdapViewSwitcherSidebar *self);
ADAP_AVAILABLE_IN_1_10
void       adap_view_switcher_sidebar_set_prefix (AdapViewSwitcherSidebar *self,
                                                 GtkWidget              *prefix);

ADAP_AVAILABLE_IN_1_10
GtkWidget *adap_view_switcher_sidebar_get_suffix (AdapViewSwitcherSidebar *self);
ADAP_AVAILABLE_IN_1_10
void       adap_view_switcher_sidebar_set_suffix (AdapViewSwitcherSidebar *self,
                                                 GtkWidget              *suffix);

G_END_DECLS
