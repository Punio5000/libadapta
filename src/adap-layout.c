/*
 * Copyright (C) 2024 GNOME Foundation Inc.
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * Author: Alice Mikhaylenko <alicem@gnome.org>
 */

#include "config.h"

#include "adap-layout-private.h"

#include "adap-gtkbuilder-utils-private.h"
#include "adap-multi-layout-view.h"

/**
 * AdapLayout:
 *
 * An individual layout in [class@MultiLayoutView].
 *
 * Since: 1.6
 */

struct _AdapLayout
{
  GObject parent_instance;

  AdapMultiLayoutView *view;

  GtkWidget *content;

  char *name;
};

static void adap_layout_buildable_init (GtkBuildableIface *iface);

G_DEFINE_FINAL_TYPE_WITH_CODE (AdapLayout, adap_layout, G_TYPE_OBJECT,
                               G_IMPLEMENT_INTERFACE (GTK_TYPE_BUILDABLE, adap_layout_buildable_init))

static GtkBuildableIface *parent_buildable_iface;

enum {
  PROP_0,
  PROP_CONTENT,
  PROP_NAME,
  LAST_PROP
};

static GParamSpec *props[LAST_PROP];

static void
set_content (AdapLayout *self,
             GtkWidget *content)
{
  if (content == NULL)
    return;

  if (self->content)
    g_object_unref (self->content);

  self->content = g_object_ref_sink (content);
}

static void
adap_layout_dispose (GObject *object)
{
  AdapLayout *self = ADAP_LAYOUT (object);

  g_clear_object (&self->content);

  G_OBJECT_CLASS (adap_layout_parent_class)->dispose (object);
}

static void
adap_layout_finalize (GObject *object)
{
  AdapLayout *self = ADAP_LAYOUT (object);

  g_free (self->name);

  G_OBJECT_CLASS (adap_layout_parent_class)->finalize (object);
}

static void
adap_layout_get_property (GObject    *object,
                         guint       prop_id,
                         GValue     *value,
                         GParamSpec *pspec)
{
  AdapLayout *self = ADAP_LAYOUT (object);

  switch (prop_id) {
  case PROP_CONTENT:
    g_value_set_object (value, adap_layout_get_content (self));
    break;
  case PROP_NAME:
    g_value_set_string (value, adap_layout_get_name (self));
    break;
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
  }
}

static void
adap_layout_set_property (GObject      *object,
                         guint         prop_id,
                         const GValue *value,
                         GParamSpec   *pspec)
{
  AdapLayout *self = ADAP_LAYOUT (object);

  switch (prop_id) {
  case PROP_CONTENT:
    set_content (self, g_value_get_object (value));
    break;
  case PROP_NAME:
    adap_layout_set_name (self, g_value_get_string (value));
    break;
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
  }
}

static void
adap_layout_class_init (AdapLayoutClass *klass)
{
  GObjectClass *object_class = G_OBJECT_CLASS (klass);

  object_class->dispose = adap_layout_dispose;
  object_class->finalize = adap_layout_finalize;
  object_class->get_property = adap_layout_get_property;
  object_class->set_property = adap_layout_set_property;

  /**
   * AdapLayout:content:
   *
   * The content widget.
   *
   * Since: 1.6
   */
  props[PROP_CONTENT] =
    g_param_spec_object ("content", NULL, NULL,
                         GTK_TYPE_WIDGET,
                         G_PARAM_READWRITE | G_PARAM_CONSTRUCT_ONLY | G_PARAM_STATIC_STRINGS);

  /**
   * AdapLayout:name:
   *
   * The name of the layout.
   *
   * Since: 1.6
   */
  props[PROP_NAME] =
    g_param_spec_string ("name", NULL, NULL,
                         NULL,
                         G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY);

  g_object_class_install_properties (object_class, LAST_PROP, props);
}

static void
adap_layout_init (AdapLayout *self)
{
}

static void
adap_layout_buildable_add_child (GtkBuildable *buildable,
                                GtkBuilder   *builder,
                                GObject      *child,
                                const char   *type)
{
  if (GTK_IS_WIDGET (child)) {
    gtk_buildable_child_deprecation_warning (buildable, builder, NULL, "content");
    set_content (ADAP_LAYOUT (buildable), GTK_WIDGET (child));
  } else {
    parent_buildable_iface->add_child (buildable, builder, child, type);
  }
}

static void
adap_layout_buildable_init (GtkBuildableIface *iface)
{
  parent_buildable_iface = g_type_interface_peek_parent (iface);

  iface->add_child = adap_layout_buildable_add_child;
}

/**
 * adap_layout_new:
 * @content: the content widget to use
 *
 * Creates a new `AdapLayout` that contains @content.
 *
 * Returns: a new `AdapLayout`
 *
 * Since: 1.6
 */
AdapLayout *
adap_layout_new (GtkWidget *content)
{
  g_return_val_if_fail (GTK_IS_WIDGET (content), NULL);

  return g_object_new (ADAP_TYPE_LAYOUT, "content", content, NULL);
}

/**
 * adap_layout_get_content:
 * @self: a layout
 *
 * Gets the content widget.
 *
 * Returns: (transfer none): The content
 *
 * Since: 1.6
 */
GtkWidget *
adap_layout_get_content (AdapLayout *self)
{
  g_return_val_if_fail (ADAP_IS_LAYOUT (self), NULL);

  return self->content;
}

/**
 * adap_layout_get_name:
 * @self: a layout
 *
 * Gets the name of the layout.
 *
 * Returns: (nullable): the name of the layout
 *
 * Since: 1.6
 */
const char *
adap_layout_get_name (AdapLayout *self)
{
  g_return_val_if_fail (ADAP_IS_LAYOUT (self), NULL);

  return self->name;
}

/**
 * adap_layout_set_name:
 * @self: a layout
 * @name: (nullable): the layout name
 *
 * Sets the name of the layout.
 *
 * Since: 1.6
 */
void
adap_layout_set_name (AdapLayout  *self,
                     const char *name)
{
  g_return_if_fail (ADAP_IS_LAYOUT (self));

  if (self->view) {
    AdapLayout *other_layout = adap_multi_layout_view_get_layout_by_name (self->view, name);

    if (other_layout && other_layout != self)
      g_warning ("Duplicate layout name in AdapMultiLayoutView: %s", name);
  }

  if (!g_set_str (&self->name, name))
    return;

  g_object_notify_by_pspec (G_OBJECT (self), props[PROP_NAME]);

  if (self->view && adap_multi_layout_view_get_layout (self->view) == self)
    g_object_notify (G_OBJECT (self->view), "layout-name");
}

void
adap_layout_set_view (AdapLayout          *self,
                     AdapMultiLayoutView *view)
{
  self->view = view;
}
