/*
 * Copyright (C) 2020 Purism SPC
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 */

#pragma once

#if !defined(_ADAPTA_INSIDE) && !defined(ADAPTA_COMPILATION)
#error "Only <adapta.h> can be included directly."
#endif

#include "adap-version.h"

#include <glib-object.h>

G_BEGIN_DECLS

#define ADAP_TYPE_ENUM_LIST_ITEM (adap_enum_list_item_get_type())

ADAP_DEPRECATED_IN_1_10_FOR(GtkEnumListItem)
G_DECLARE_FINAL_TYPE (AdapEnumListItem, adap_enum_list_item, ADAP, ENUM_LIST_ITEM, GObject)

ADAP_DEPRECATED_IN_1_10_FOR(gtk_enum_list_item_get_value)
int adap_enum_list_item_get_value (AdapEnumListItem *self);

ADAP_DEPRECATED_IN_1_10_FOR(gtk_enum_list_item_get_name)
const char *adap_enum_list_item_get_name (AdapEnumListItem *self);

ADAP_DEPRECATED_IN_1_10_FOR(gtk_enum_list_item_get_nick)
const char *adap_enum_list_item_get_nick (AdapEnumListItem *self);

#define ADAP_TYPE_ENUM_LIST_MODEL (adap_enum_list_model_get_type())

ADAP_DEPRECATED_IN_1_10_FOR(GtkEnumList)
G_DECLARE_FINAL_TYPE (AdapEnumListModel, adap_enum_list_model, ADAP, ENUM_LIST_MODEL, GObject)

ADAP_DEPRECATED_IN_1_10_FOR(gtk_enum_list_new)
AdapEnumListModel *adap_enum_list_model_new (GType enum_type) G_GNUC_WARN_UNUSED_RESULT;

ADAP_DEPRECATED_IN_1_10_FOR(gtk_enum_list_get_enum_type)
GType adap_enum_list_model_get_enum_type (AdapEnumListModel *self);

ADAP_DEPRECATED_IN_1_10_FOR(gtk_enum_list_find)
guint adap_enum_list_model_find_position (AdapEnumListModel *self,
                                         int               value);

G_END_DECLS
