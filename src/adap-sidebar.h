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

#include "adap-enums.h"
#include "adap-sidebar-section.h"

G_BEGIN_DECLS

typedef struct _AdapSidebarItem AdapSidebarItem;
typedef struct _AdapSidebarSection AdapSidebarSection;

typedef enum {
  ADAP_SIDEBAR_MODE_SIDEBAR,
  ADAP_SIDEBAR_MODE_PAGE,
} AdapSidebarMode;

#define ADAP_TYPE_SIDEBAR (adap_sidebar_get_type ())

ADAP_AVAILABLE_IN_1_9
G_DECLARE_FINAL_TYPE (AdapSidebar, adap_sidebar, ADAP, SIDEBAR, GtkWidget)

ADAP_AVAILABLE_IN_1_9
GtkWidget *adap_sidebar_new (void) G_GNUC_WARN_UNUSED_RESULT;

ADAP_AVAILABLE_IN_1_9
AdapSidebarMode adap_sidebar_get_mode (AdapSidebar     *self);
ADAP_AVAILABLE_IN_1_9
void           adap_sidebar_set_mode (AdapSidebar     *self,
                                     AdapSidebarMode  mode);

ADAP_AVAILABLE_IN_1_9
guint adap_sidebar_get_selected (AdapSidebar *self);
ADAP_AVAILABLE_IN_1_9
void  adap_sidebar_set_selected (AdapSidebar *self,
                                guint       selected);

ADAP_AVAILABLE_IN_1_9
AdapSidebarItem *adap_sidebar_get_selected_item (AdapSidebar *self);

ADAP_AVAILABLE_IN_1_9
GtkFilter *adap_sidebar_get_filter (AdapSidebar *self);
ADAP_AVAILABLE_IN_1_9
void       adap_sidebar_set_filter (AdapSidebar *self,
                                   GtkFilter  *filter);

ADAP_AVAILABLE_IN_1_9
GtkWidget *adap_sidebar_get_placeholder (AdapSidebar *self);
ADAP_AVAILABLE_IN_1_9
void       adap_sidebar_set_placeholder (AdapSidebar *self,
                                        GtkWidget  *placeholder);

ADAP_AVAILABLE_IN_1_9
GtkSelectionModel *adap_sidebar_get_items    (AdapSidebar *self);
ADAP_AVAILABLE_IN_1_9
GListModel        *adap_sidebar_get_sections (AdapSidebar *self);

ADAP_AVAILABLE_IN_1_9
AdapSidebarItem *adap_sidebar_get_item (AdapSidebar *self,
                                      guint       index);

ADAP_AVAILABLE_IN_1_9
AdapSidebarSection *adap_sidebar_get_section (AdapSidebar *self,
                                            guint       index);

ADAP_AVAILABLE_IN_1_9
void adap_sidebar_append  (AdapSidebar        *self,
                          AdapSidebarSection *section);
ADAP_AVAILABLE_IN_1_9
void adap_sidebar_prepend (AdapSidebar        *self,
                          AdapSidebarSection *section);
ADAP_AVAILABLE_IN_1_9
void adap_sidebar_insert  (AdapSidebar        *self,
                          AdapSidebarSection *section,
                          int                position);

ADAP_AVAILABLE_IN_1_9
void adap_sidebar_remove (AdapSidebar        *self,
                         AdapSidebarSection *section);

ADAP_AVAILABLE_IN_1_9
void adap_sidebar_remove_all (AdapSidebar *self);

ADAP_AVAILABLE_IN_1_9
void adap_sidebar_setup_drop_target (AdapSidebar    *self,
                                    GdkDragAction  actions,
                                    GType         *types,
                                    gsize          n_types);

ADAP_AVAILABLE_IN_1_9
gboolean adap_sidebar_get_drop_preload (AdapSidebar *self);
ADAP_AVAILABLE_IN_1_9
void     adap_sidebar_set_drop_preload (AdapSidebar *self,
                                       gboolean    preload);

ADAP_AVAILABLE_IN_1_9
GMenuModel *adap_sidebar_get_menu_model (AdapSidebar *self);
ADAP_AVAILABLE_IN_1_9
void        adap_sidebar_set_menu_model (AdapSidebar *self,
                                        GMenuModel *menu_model);

ADAP_AVAILABLE_IN_1_10
GtkWidget *adap_sidebar_get_prefix (AdapSidebar *self);
ADAP_AVAILABLE_IN_1_10
void       adap_sidebar_set_prefix (AdapSidebar *self,
                                   GtkWidget  *prefix);

ADAP_AVAILABLE_IN_1_10
GtkWidget *adap_sidebar_get_suffix (AdapSidebar *self);
ADAP_AVAILABLE_IN_1_10
void       adap_sidebar_set_suffix (AdapSidebar *self,
                                   GtkWidget  *suffix);

G_END_DECLS
