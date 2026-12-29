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

#include "adap-sidebar-section.h"

G_BEGIN_DECLS

typedef struct _AdapSidebarSection AdapSidebarSection;

#define ADAP_TYPE_SIDEBAR_ITEM (adap_sidebar_item_get_type ())

ADAP_AVAILABLE_IN_1_9
G_DECLARE_DERIVABLE_TYPE (AdapSidebarItem, adap_sidebar_item, ADAP, SIDEBAR_ITEM, GObject)

/**
 * AdapSidebarItemClass:
 * @parent_class: The parent class
 */
struct _AdapSidebarItemClass
{
  GObjectClass parent_class;

  /*< private >*/
  gpointer padding[4];
};

ADAP_AVAILABLE_IN_1_9
AdapSidebarItem *adap_sidebar_item_new (const char *title) G_GNUC_WARN_UNUSED_RESULT;

ADAP_AVAILABLE_IN_1_9
const char *adap_sidebar_item_get_title (AdapSidebarItem *self);
ADAP_AVAILABLE_IN_1_9
void        adap_sidebar_item_set_title (AdapSidebarItem *self,
                                        const char     *title);

ADAP_AVAILABLE_IN_1_9
const char *adap_sidebar_item_get_subtitle (AdapSidebarItem *self);
ADAP_AVAILABLE_IN_1_9
void        adap_sidebar_item_set_subtitle (AdapSidebarItem *self,
                                           const char     *subtitle);

ADAP_AVAILABLE_IN_1_9
gboolean adap_sidebar_item_get_use_underline (AdapSidebarItem *self);
ADAP_AVAILABLE_IN_1_9
void     adap_sidebar_item_set_use_underline (AdapSidebarItem *self,
                                             gboolean        use_underline);

ADAP_AVAILABLE_IN_1_9
const char *adap_sidebar_item_get_icon_name (AdapSidebarItem *self);
ADAP_AVAILABLE_IN_1_9
void        adap_sidebar_item_set_icon_name (AdapSidebarItem *self,
                                            const char     *icon_name);

ADAP_AVAILABLE_IN_1_9
GdkPaintable *adap_sidebar_item_get_icon_paintable (AdapSidebarItem *self);
ADAP_AVAILABLE_IN_1_9
void          adap_sidebar_item_set_icon_paintable (AdapSidebarItem *self,
                                                   GdkPaintable   *paintable);

ADAP_AVAILABLE_IN_1_9
const char *adap_sidebar_item_get_tooltip (AdapSidebarItem *self);
ADAP_AVAILABLE_IN_1_9
void        adap_sidebar_item_set_tooltip (AdapSidebarItem *self,
                                          const char     *tooltip);

ADAP_AVAILABLE_IN_1_10
GtkWidget *adap_sidebar_item_get_prefix (AdapSidebarItem *self);
ADAP_AVAILABLE_IN_1_10
void       adap_sidebar_item_set_prefix (AdapSidebarItem *self,
                                        GtkWidget      *prefix);

ADAP_AVAILABLE_IN_1_9
GtkWidget *adap_sidebar_item_get_suffix (AdapSidebarItem *self);
ADAP_AVAILABLE_IN_1_9
void       adap_sidebar_item_set_suffix (AdapSidebarItem *self,
                                        GtkWidget      *suffix);

ADAP_AVAILABLE_IN_1_9
gboolean adap_sidebar_item_get_visible (AdapSidebarItem *self);
ADAP_AVAILABLE_IN_1_9
void     adap_sidebar_item_set_visible (AdapSidebarItem *self,
                                       gboolean        visible);

ADAP_AVAILABLE_IN_1_9
gboolean adap_sidebar_item_get_enabled (AdapSidebarItem *self);
ADAP_AVAILABLE_IN_1_9
void     adap_sidebar_item_set_enabled (AdapSidebarItem *self,
                                       gboolean        enabled);

ADAP_AVAILABLE_IN_1_9
gboolean adap_sidebar_item_get_drag_motion_activate (AdapSidebarItem *self);
ADAP_AVAILABLE_IN_1_9
void     adap_sidebar_item_set_drag_motion_activate (AdapSidebarItem *self,
                                                    gboolean        drag_motion_activate);

ADAP_AVAILABLE_IN_1_9
AdapSidebarSection *adap_sidebar_item_get_section (AdapSidebarItem *self);

ADAP_AVAILABLE_IN_1_9
guint adap_sidebar_item_get_index (AdapSidebarItem *self);

ADAP_AVAILABLE_IN_1_9
guint adap_sidebar_item_get_section_index (AdapSidebarItem *self);

G_END_DECLS
