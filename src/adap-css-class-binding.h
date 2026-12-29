/*
 * Copyright (C) 2026 Jamie Murphy <jmurphy@gnome.org>
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 */

#pragma once

#if !defined(_ADAPTA_INSIDE) && !defined(ADAPTA_COMPILATION)
#error "Only <adapta.h> can be included directly."
#endif

#include "adap-version.h"

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define ADAP_TYPE_CSS_CLASS_BINDING (adap_css_class_binding_get_type())

ADAP_AVAILABLE_IN_1_10
G_DECLARE_FINAL_TYPE (AdapCssClassBinding, adap_css_class_binding, ADAP, CSS_CLASS_BINDING, GObject)

/**
 * AdapCssClassBindingMapToClassFunc:
 * @self: The binding class
 * @property_value: the source property value
 * @user_data: (nullable): The user data provided when creating the binding
 *
 * Prototype for mapping properties to CSS classes for a [class@CssClassBinding].
 *
 * Returns: whether to apply the target CSS class
 *
 * Since: 1.10
 */
typedef gboolean (* AdapCssClassBindingMapToClassFunc) (AdapCssClassBinding *self,
                                                       const GValue       *property_value,
                                                       gpointer            user_data);

/**
 * AdapCssClassBindingMapToPropertyFunc:
 * @self: The binding class
 * @class_applied: whether the target CSS class is applied
 * @property_value: The value to use for the source property
 * @user_data: (nullable): The user data provided when creating the binding
 *
 * Prototype for mapping CSS classes to properties for a [class@CssClassBinding].
 *
 * Since: 1.10
 */
typedef void (* AdapCssClassBindingMapToPropertyFunc) (AdapCssClassBinding *self,
                                                      gboolean            class_applied,
                                                      GValue             *property_value,
                                                      gpointer            user_data);

ADAP_AVAILABLE_IN_1_10
GBindingFlags adap_css_class_binding_get_flags (AdapCssClassBinding *self);

ADAP_AVAILABLE_IN_1_10
GObject *adap_css_class_binding_get_source (AdapCssClassBinding *self);

ADAP_AVAILABLE_IN_1_10
GtkWidget *adap_css_class_binding_get_target (AdapCssClassBinding *self);

ADAP_AVAILABLE_IN_1_10
const char  *adap_css_class_binding_get_source_property (AdapCssClassBinding *self);

ADAP_AVAILABLE_IN_1_10
const char  *adap_css_class_binding_get_target_css_class (AdapCssClassBinding *self);

ADAP_AVAILABLE_IN_1_10
void adap_css_class_binding_unbind (AdapCssClassBinding *self);

ADAP_AVAILABLE_IN_1_10
AdapCssClassBinding  *adap_bind_property_to_css_class (gpointer       source,
                                                     const char    *source_property,
                                                     GtkWidget     *target,
                                                     const char    *target_css_class,
                                                     GBindingFlags  flags);

ADAP_AVAILABLE_IN_1_10
AdapCssClassBinding  *adap_bind_property_to_css_class_full (gpointer                             source,
                                                          const char                          *source_property,
                                                          GtkWidget                           *target,
                                                          const char                          *target_css_class,
                                                          GBindingFlags                        flags,
                                                          AdapCssClassBindingMapToClassFunc     map_to_class,
                                                          AdapCssClassBindingMapToPropertyFunc  map_to_property,
                                                          gpointer                             user_data,
                                                          GDestroyNotify                       notify);

ADAP_AVAILABLE_IN_1_10
AdapCssClassBinding * adap_bind_property_to_css_class_with_closures (gpointer       source,
                                                                   const char    *source_property,
                                                                   GtkWidget     *target,
                                                                   const char    *target_css_class,
                                                                   GBindingFlags  flags,
                                                                   GClosure      *map_to_class,
                                                                   GClosure      *map_to_property);
G_END_DECLS
