/*
 * Copyright (C) 2023 Purism SPC
 * Copyright (C) 2024 GNOME Foundation Inc.
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * Author: Alice Mikhaylenko <alice.mikhaylenko@puri.sm>
 */

#include "config.h"

#include "adap-layout-slot.h"

#include "adap-multi-layout-view-private.h"
#include "adap-widget-utils-private.h"

/**
 * AdapLayoutSlot:
 *
 * A child slot within [class@Layout].
 *
 * While it contains a layout child, the [property@Gtk.Widget:visible] property
 * of the slot is updated to match that of the layout child.
 *
 * See [class@MultiLayoutView].
 *
 * Since: 1.6
 */

struct _AdapLayoutSlot
{
  GtkWidget parent_instance;

  char *id;
};

G_DEFINE_FINAL_TYPE (AdapLayoutSlot, adap_layout_slot, GTK_TYPE_WIDGET)

enum {
  PROP_0,
  PROP_ID,
  LAST_PROP
};

static GParamSpec *props[LAST_PROP];

static void
adap_layout_slot_root (GtkWidget *widget)
{
  AdapLayoutSlot *self = ADAP_LAYOUT_SLOT (widget);
  GtkWidget *view;

  GTK_WIDGET_CLASS (adap_layout_slot_parent_class)->root (widget);

  view = gtk_widget_get_ancestor (widget, ADAP_TYPE_MULTI_LAYOUT_VIEW);

  if (view)
    adap_multi_layout_view_register_slot (ADAP_MULTI_LAYOUT_VIEW (view), self->id, widget);
}

static void
adap_layout_slot_constructed (GObject *object)
{
  AdapLayoutSlot *self = ADAP_LAYOUT_SLOT (object);

  G_OBJECT_CLASS (adap_layout_slot_parent_class)->constructed (object);

  if (!self->id)
    g_error ("AdapLayoutSlot %p created without an ID", self);
}

static void
adap_layout_slot_finalize (GObject *object)
{
  AdapLayoutSlot *self = ADAP_LAYOUT_SLOT (object);

  g_free (self->id);

  G_OBJECT_CLASS (adap_layout_slot_parent_class)->finalize (object);
}

static void
adap_layout_slot_get_property (GObject    *object,
                              guint       prop_id,
                              GValue     *value,
                              GParamSpec *pspec)
{
  AdapLayoutSlot *self = ADAP_LAYOUT_SLOT (object);

  switch (prop_id) {
  case PROP_ID:
    g_value_set_string (value, adap_layout_slot_get_slot_id (self));
    break;
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
  }
}

static void
adap_layout_slot_set_property (GObject      *object,
                              guint         prop_id,
                              const GValue *value,
                              GParamSpec   *pspec)
{
  AdapLayoutSlot *self = ADAP_LAYOUT_SLOT (object);

  switch (prop_id) {
  case PROP_ID:
    g_set_str (&self->id, g_value_get_string (value));
    break;
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
  }
}

static void
adap_layout_slot_class_init (AdapLayoutSlotClass *klass)
{
  GObjectClass *object_class = G_OBJECT_CLASS (klass);
  GtkWidgetClass *widget_class = GTK_WIDGET_CLASS (klass);

  object_class->constructed = adap_layout_slot_constructed;
  object_class->finalize = adap_layout_slot_finalize;
  object_class->get_property = adap_layout_slot_get_property;
  object_class->set_property = adap_layout_slot_set_property;

  widget_class->root = adap_layout_slot_root;
  widget_class->compute_expand = adap_widget_compute_expand;

  gtk_widget_class_set_layout_manager_type (widget_class, GTK_TYPE_BIN_LAYOUT);
  gtk_widget_class_set_accessible_role (widget_class, GTK_ACCESSIBLE_ROLE_GROUP);

  /**
   * AdapLayoutSlot:id: (getter get_slot_id)
   *
   * The slot ID.
   *
   * See [method@MultiLayoutView.set_child].
   *
   * Since: 1.6
   */
  props[PROP_ID] =
    g_param_spec_string ("id", NULL, NULL,
                         NULL,
                         G_PARAM_READWRITE | G_PARAM_CONSTRUCT_ONLY | G_PARAM_STATIC_STRINGS);

  g_object_class_install_properties (object_class, LAST_PROP, props);
}

static void
adap_layout_slot_init (AdapLayoutSlot *self)
{
}

/**
 * adap_layout_slot_new:
 * @id: the slot ID
 *
 * Creates a new `AdapLayoutSlot` with its ID set to @id.
 *
 * Returns: a new `AdapLayoutSlot`
 *
 * Since: 1.6
 */
GtkWidget *
adap_layout_slot_new (const char *id)
{
  g_return_val_if_fail (id != NULL, NULL);

  return g_object_new (ADAP_TYPE_LAYOUT_SLOT, "id", id, NULL);
}

/**
 * adap_layout_slot_get_slot_id: (get-property id)
 * @self: a layout slot
 *
 * Gets the slot id of @self.
 *
 * Returns: the slot ID
 *
 * Since: 1.6
 */
const char *
adap_layout_slot_get_slot_id (AdapLayoutSlot *self)
{
  g_return_val_if_fail (ADAP_IS_LAYOUT_SLOT (self), NULL);

  return self->id;
}
