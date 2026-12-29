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

#include <glib-object.h>

#include "adap-sidebar.h"
#include "adap-sidebar-item.h"

G_BEGIN_DECLS

typedef struct _AdapSidebar AdapSidebar;
typedef struct _AdapSidebarItem AdapSidebarItem;

/**
 * AdapSidebarSectionCreateItemFunc:
 * @item: (type GObject): the item from the model for which to create an item for
 * @user_data: (closure): user data
 *
 * Called for sidebars that are bound to a [iface@Gio.ListModel] with
 * [method@SidebarSection.bind_model] for each
 * item that gets added to the model.
 *
 * Returns: (transfer full): an `AdapSidebarItem` that represents @item
 *
 * Since: 1.9
 */
typedef AdapSidebarItem * (*AdapSidebarSectionCreateItemFunc) (gpointer item,
                                                             gpointer user_data);

#define ADAP_TYPE_SIDEBAR_SECTION (adap_sidebar_section_get_type ())

ADAP_AVAILABLE_IN_1_9
G_DECLARE_FINAL_TYPE (AdapSidebarSection, adap_sidebar_section, ADAP, SIDEBAR_SECTION, GObject)

ADAP_AVAILABLE_IN_1_9
AdapSidebarSection *adap_sidebar_section_new (void) G_GNUC_WARN_UNUSED_RESULT;

ADAP_AVAILABLE_IN_1_9
const char *adap_sidebar_section_get_title (AdapSidebarSection *self);
ADAP_AVAILABLE_IN_1_9
void        adap_sidebar_section_set_title (AdapSidebarSection *self,
                                           const char        *title);

ADAP_AVAILABLE_IN_1_10
GtkWidget *adap_sidebar_section_get_suffix (AdapSidebarSection *self);
ADAP_AVAILABLE_IN_1_10
void       adap_sidebar_section_set_suffix (AdapSidebarSection *self,
                                           GtkWidget         *suffix);

ADAP_AVAILABLE_IN_1_9
GMenuModel *adap_sidebar_section_get_menu_model (AdapSidebarSection *self);
ADAP_AVAILABLE_IN_1_9
void        adap_sidebar_section_set_menu_model (AdapSidebarSection *self,
                                                GMenuModel        *menu_model);

ADAP_AVAILABLE_IN_1_9
GListModel *adap_sidebar_section_get_items (AdapSidebarSection *self) G_GNUC_WARN_UNUSED_RESULT;

ADAP_AVAILABLE_IN_1_9
AdapSidebarItem *adap_sidebar_section_get_item (AdapSidebarSection *self,
                                              guint              index);

ADAP_AVAILABLE_IN_1_9
void adap_sidebar_section_append  (AdapSidebarSection *self,
                                  AdapSidebarItem    *item);
ADAP_AVAILABLE_IN_1_9
void adap_sidebar_section_prepend (AdapSidebarSection *self,
                                  AdapSidebarItem    *item);
ADAP_AVAILABLE_IN_1_9
void adap_sidebar_section_insert  (AdapSidebarSection *self,
                                  AdapSidebarItem    *item,
                                  int                position);

ADAP_AVAILABLE_IN_1_9
void adap_sidebar_section_remove (AdapSidebarSection *self,
                                 AdapSidebarItem    *item);

ADAP_AVAILABLE_IN_1_9
void adap_sidebar_section_remove_all (AdapSidebarSection *self);

ADAP_AVAILABLE_IN_1_9
void adap_sidebar_section_bind_model (AdapSidebarSection               *self,
                                     GListModel                      *model,
                                     AdapSidebarSectionCreateItemFunc  create_item_func,
                                     gpointer                         user_data,
                                     GDestroyNotify                   user_data_free_func);

ADAP_AVAILABLE_IN_1_9
AdapSidebar *adap_sidebar_section_get_sidebar (AdapSidebarSection *self);

G_END_DECLS
