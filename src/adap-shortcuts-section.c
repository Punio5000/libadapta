/*
 * Copyright (C) 2025 GNOME Foundation Inc.
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * Author: Alice Mikhaylenko <alicem@gnome.org>
 */

#include "config.h"

#include "adap-shortcuts-section.h"

#include <glib/gi18n.h>

/**
 * AdapShortcutsSection:
 *
 * An object representing a section in [class@ShortcutsDialog].
 *
 * It contains [class@ShortcutsItem] objects, use [method@ShortcutsSection.add] to
 * add them.
 *
 * `AdapShortcutsSection` implements the [iface@Gio.ListModel] interface and
 * allows to access the added shortcut items through it.
 *
 * ## `AdapShortcutsSection` as `GtkBuildable`
 *
 * `AdapShortcutsSection` allows adding `AdapShortcutsItem` objects as children.
 *
 * Since: 1.8
 */

struct _AdapShortcutsSection
{
  GObject parent_instance;

  char *title;
  GPtrArray *items;
};

static void adap_shortcuts_section_buildable_init (GtkBuildableIface *iface);
static void adap_shortcuts_section_list_model_init (GListModelInterface *iface);

G_DEFINE_FINAL_TYPE_WITH_CODE (AdapShortcutsSection, adap_shortcuts_section, G_TYPE_OBJECT,
                               G_IMPLEMENT_INTERFACE (GTK_TYPE_BUILDABLE, adap_shortcuts_section_buildable_init)
                               G_IMPLEMENT_INTERFACE (G_TYPE_LIST_MODEL, adap_shortcuts_section_list_model_init))

enum {
  PROP_0,
  PROP_TITLE,
  PROP_ITEM_TYPE,
  PROP_N_ITEMS,
  LAST_PROP
};

static GParamSpec *props[LAST_PROP];

static void
adap_shortcuts_section_dispose (GObject *object)
{
  AdapShortcutsSection *self = ADAP_SHORTCUTS_SECTION (object);

  g_clear_pointer (&self->items, g_ptr_array_unref);
  g_free (self->title);

  G_OBJECT_CLASS (adap_shortcuts_section_parent_class)->dispose (object);
}

static void
adap_shortcuts_section_get_property (GObject    *object,
                                    guint       prop_id,
                                    GValue     *value,
                                    GParamSpec *pspec)
{
  AdapShortcutsSection *self = ADAP_SHORTCUTS_SECTION (object);

  switch (prop_id) {
  case PROP_TITLE:
    g_value_set_string (value, adap_shortcuts_section_get_title (self));
    break;
  case PROP_ITEM_TYPE:
    g_value_set_gtype (value, ADAP_TYPE_SHORTCUTS_ITEM);
    break;
  case PROP_N_ITEMS:
    g_value_set_uint (value, g_list_model_get_n_items (G_LIST_MODEL (self)));
    break;
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
  }
}

static void
adap_shortcuts_section_set_property (GObject      *object,
                                    guint         prop_id,
                                    const GValue *value,
                                    GParamSpec   *pspec)
{
  AdapShortcutsSection *self = ADAP_SHORTCUTS_SECTION (object);

  switch (prop_id) {
  case PROP_TITLE:
    adap_shortcuts_section_set_title (self, g_value_get_string (value));
    break;
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
  }
}

static void
adap_shortcuts_section_class_init (AdapShortcutsSectionClass *klass)
{
  GObjectClass *object_class = G_OBJECT_CLASS (klass);

  object_class->dispose = adap_shortcuts_section_dispose;
  object_class->get_property = adap_shortcuts_section_get_property;
  object_class->set_property = adap_shortcuts_section_set_property;

  /**
   * AdapShortcutsSection:title:
   *
   * The title of the section, can be `NULL`.
   *
   * Since: 1.8
   */
  props[PROP_TITLE] =
    g_param_spec_string ("title", NULL, NULL,
                         NULL,
                         G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY);

  /**
   * AdapShortcutsSection:item-type:
   *
   * The type of the items. See [method@Gio.ListModel.get_item_type].
   *
   * Since: 1.9
   */
  props[PROP_ITEM_TYPE] =
    g_param_spec_gtype ("item-type", NULL, NULL,
                        ADAP_TYPE_SHORTCUTS_ITEM,
                        G_PARAM_READABLE | G_PARAM_STATIC_STRINGS);

  /**
   * AdapShortcutsSection:n-items:
   *
   * The number of items. See [method@Gio.ListModel.get_n_items].
   *
   * Since: 1.9
   */
  props[PROP_N_ITEMS] =
    g_param_spec_uint ("n-items", NULL, NULL,
                       0, G_MAXUINT, 0,
                       G_PARAM_READABLE | G_PARAM_STATIC_STRINGS);

  g_object_class_install_properties (object_class, LAST_PROP, props);
}

static void
adap_shortcuts_section_init (AdapShortcutsSection *self)
{
  self->items = g_ptr_array_new_full (0, g_object_unref);
}

static void
adap_shortcuts_section_add_child (GtkBuildable *buildable,
                                 GtkBuilder   *builder,
                                 GObject      *child,
                                 const char   *type)
{
  AdapShortcutsSection *self = ADAP_SHORTCUTS_SECTION (buildable);

  if (ADAP_IS_SHORTCUTS_ITEM (child)) {
    adap_shortcuts_section_add (self, g_object_ref (ADAP_SHORTCUTS_ITEM (child)));
  } else {
    g_warning ("Cannot add an object of type %s to AdapShortcutsSection",
               g_type_name (G_OBJECT_TYPE (child)));
  }
}

static void
adap_shortcuts_section_buildable_init (GtkBuildableIface *iface)
{
  iface->add_child = adap_shortcuts_section_add_child;
}

static GType
adap_shortcuts_section_get_item_type (GListModel *model)
{
  return ADAP_TYPE_SHORTCUTS_ITEM;
}

static guint
adap_shortcuts_section_get_n_items (GListModel *model)
{
  AdapShortcutsSection *self = ADAP_SHORTCUTS_SECTION (model);

  return self->items->len;
}

static gpointer
adap_shortcuts_section_get_item (GListModel *model,
                                guint       position)
{
  AdapShortcutsSection *self = ADAP_SHORTCUTS_SECTION (model);

  if (position >= self->items->len)
    return NULL;

  return g_object_ref (g_ptr_array_index (self->items, position));
}

static void
adap_shortcuts_section_list_model_init (GListModelInterface *iface)
{
  iface->get_item_type = adap_shortcuts_section_get_item_type;
  iface->get_n_items = adap_shortcuts_section_get_n_items;
  iface->get_item = adap_shortcuts_section_get_item;
}

/**
 * adap_shortcuts_section_new:
 * @title: (nullable): the section title
 *
 * Creates a new `AdapShortcutsSection` with @title as its title if provided.
 *
 * Returns: the newly created `AdapShortcutsSection`
 *
 * Since: 1.8
 */
AdapShortcutsSection *
adap_shortcuts_section_new (const char *title)
{
  return g_object_new (ADAP_TYPE_SHORTCUTS_SECTION,
                       "title", title,
                       NULL);
}

/**
 * adap_shortcuts_section_get_title:
 * @self: a shortcuts section
 *
 * Gets the title of @self.
 *
 * Returns: (nullable): the title
 *
 * Since: 1.8
 */
const char *
adap_shortcuts_section_get_title (AdapShortcutsSection *self)
{
  g_return_val_if_fail (ADAP_IS_SHORTCUTS_SECTION (self), NULL);

  return self->title;
}

/**
 * adap_shortcuts_section_set_title:
 * @self: a shortcuts section
 * @title: (nullable): the title to use
 *
 * Sets the title of @self.
 *
 * Since: 1.8
 */
void
adap_shortcuts_section_set_title (AdapShortcutsSection *self,
                                 const char          *title)
{
  g_return_if_fail (ADAP_IS_SHORTCUTS_SECTION (self));

  if (!g_set_str (&self->title, title))
    return;

  g_object_notify_by_pspec (G_OBJECT (self), props[PROP_TITLE]);
}

/**
 * adap_shortcuts_section_add:
 * @self: a shortcuts section
 * @item: (transfer full): the item to add
 *
 * Adds @item to @self.
 *
 * Since: 1.8
 */
void
adap_shortcuts_section_add (AdapShortcutsSection *self,
                           AdapShortcutsItem    *item)
{
  g_return_if_fail (ADAP_IS_SHORTCUTS_SECTION (self));
  g_return_if_fail (ADAP_IS_SHORTCUTS_ITEM (item));

  g_ptr_array_add (self->items, item);

  g_list_model_items_changed (G_LIST_MODEL (self), self->items->len - 1, 0, 1);
  g_object_notify_by_pspec (G_OBJECT (self), props[PROP_N_ITEMS]);
}
