/*
 * Copyright (C) 2023 Maximiliano Sandoval <msandova@gnome.org>
 * Copyright (C) 2024 GNOME Foundation Inc.
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 */

#pragma once

#if !defined(_ADAPTA_INSIDE) && !defined(ADAPTA_COMPILATION)
#error "Only <adapta.h> can be included directly."
#endif

#include "adap-version.h"

#include <gtk/gtk.h>

#include "adap-button-content.h"

G_BEGIN_DECLS

#define ADAP_TYPE_TOGGLE (adap_toggle_get_type ())

ADAP_AVAILABLE_IN_1_7
G_DECLARE_FINAL_TYPE (AdapToggle, adap_toggle, ADAP, TOGGLE, GObject)

ADAP_AVAILABLE_IN_1_7
AdapToggle *adap_toggle_new (void) G_GNUC_WARN_UNUSED_RESULT;

ADAP_AVAILABLE_IN_1_7
const char *adap_toggle_get_name (AdapToggle  *self);
ADAP_AVAILABLE_IN_1_7
void        adap_toggle_set_name (AdapToggle  *self,
                                 const char *name);

ADAP_AVAILABLE_IN_1_7
const char *adap_toggle_get_label (AdapToggle  *self);
ADAP_AVAILABLE_IN_1_7
void        adap_toggle_set_label (AdapToggle  *self,
                                  const char *label);

ADAP_AVAILABLE_IN_1_7
gboolean adap_toggle_get_use_underline (AdapToggle *self);
ADAP_AVAILABLE_IN_1_7
void     adap_toggle_set_use_underline (AdapToggle *self,
                                       gboolean   use_underline);

ADAP_AVAILABLE_IN_1_7
const char *adap_toggle_get_icon_name (AdapToggle  *self);
ADAP_AVAILABLE_IN_1_7
void        adap_toggle_set_icon_name (AdapToggle  *self,
                                      const char *icon_name);

ADAP_AVAILABLE_IN_1_7
const char *adap_toggle_get_tooltip (AdapToggle  *self);
ADAP_AVAILABLE_IN_1_7
void        adap_toggle_set_tooltip (AdapToggle  *self,
                                    const char *tooltip);

ADAP_AVAILABLE_IN_1_9
const char *adap_toggle_get_description (AdapToggle  *self);
ADAP_AVAILABLE_IN_1_9
void        adap_toggle_set_description (AdapToggle  *self,
                                        const char *description);

ADAP_AVAILABLE_IN_1_7
GtkWidget *adap_toggle_get_child (AdapToggle *self);
ADAP_AVAILABLE_IN_1_7
void       adap_toggle_set_child (AdapToggle *self,
                                 GtkWidget *child);

ADAP_AVAILABLE_IN_1_7
gboolean adap_toggle_get_enabled (AdapToggle *self);
ADAP_AVAILABLE_IN_1_7
void     adap_toggle_set_enabled (AdapToggle *self,
                                 gboolean   enabled);

ADAP_AVAILABLE_IN_1_7
guint adap_toggle_get_index (AdapToggle *self);

#define ADAP_TYPE_TOGGLE_GROUP (adap_toggle_group_get_type ())

ADAP_AVAILABLE_IN_1_7
G_DECLARE_FINAL_TYPE (AdapToggleGroup, adap_toggle_group, ADAP, TOGGLE_GROUP, GtkWidget)

ADAP_AVAILABLE_IN_1_7
GtkWidget *adap_toggle_group_new (void) G_GNUC_WARN_UNUSED_RESULT;

ADAP_AVAILABLE_IN_1_7
void adap_toggle_group_add (AdapToggleGroup *self,
                           AdapToggle      *toggle);
ADAP_AVAILABLE_IN_1_7
void adap_toggle_group_remove (AdapToggleGroup *self,
                              AdapToggle      *toggle);

ADAP_AVAILABLE_IN_1_7
void adap_toggle_group_remove_all (AdapToggleGroup *self);

ADAP_AVAILABLE_IN_1_7
AdapToggle *adap_toggle_group_get_toggle         (AdapToggleGroup *self,
                                                guint           index);
ADAP_AVAILABLE_IN_1_7
AdapToggle *adap_toggle_group_get_toggle_by_name (AdapToggleGroup *self,
                                                const char     *name);

ADAP_AVAILABLE_IN_1_7
guint adap_toggle_group_get_n_toggles (AdapToggleGroup *self);

ADAP_AVAILABLE_IN_1_7
guint adap_toggle_group_get_active (AdapToggleGroup *self);
ADAP_AVAILABLE_IN_1_7
void  adap_toggle_group_set_active (AdapToggleGroup *self,
                                   guint           active);

ADAP_AVAILABLE_IN_1_7
const char *adap_toggle_group_get_active_name (AdapToggleGroup *self);
ADAP_AVAILABLE_IN_1_7
void        adap_toggle_group_set_active_name (AdapToggleGroup *self,
                                              const char     *name);

ADAP_AVAILABLE_IN_1_7
gboolean adap_toggle_group_get_homogeneous (AdapToggleGroup *self);
ADAP_AVAILABLE_IN_1_7
void     adap_toggle_group_set_homogeneous (AdapToggleGroup *self,
                                           gboolean        homogeneous);

ADAP_AVAILABLE_IN_1_7
gboolean adap_toggle_group_get_can_shrink (AdapToggleGroup *self);
ADAP_AVAILABLE_IN_1_7
void     adap_toggle_group_set_can_shrink (AdapToggleGroup *self,
                                          gboolean        can_shrink);

ADAP_AVAILABLE_IN_1_7
GtkSelectionModel *adap_toggle_group_get_toggles (AdapToggleGroup *self) G_GNUC_WARN_UNUSED_RESULT;

G_END_DECLS
