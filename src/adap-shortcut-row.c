/*
 * Copyright (C) 2025 GNOME Foundation Inc.
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * Author: Alice Mikhaylenko <alicem@gnome.org>
 */

#include "config.h"

#include "adap-shortcut-row-private.h"

#include "adap-shortcut-label-private.h"
#include "adap-preferences-group.h"
#include "adap-preferences-page.h"
#include "adap-preferences-row.h"
#include "adap-view-stack.h"
#include "adap-widget-utils-private.h"
#include "adap-wrap-box.h"

#include <glib/gi18n.h>

struct _AdapShortcutRow
{
  AdapPreferencesRow parent_instance;

  AdapShortcutsItem *item;

  GtkWidget *title;
  GtkWidget *subtitle;
  GtkWidget *accel_label;
};

G_DEFINE_FINAL_TYPE (AdapShortcutRow, adap_shortcut_row, ADAP_TYPE_PREFERENCES_ROW)

enum {
  PROP_0,
  PROP_ITEM,
  LAST_PROP
};

static GParamSpec *props[LAST_PROP];

static gboolean
string_is_not_empty (GBinding     *binding,
                     const GValue *input,
                     GValue       *output,
                     gpointer      user_data)
{
  const char *str = g_value_get_string (input);

  g_value_set_boolean (output, str && str[0]);

  return TRUE;
}

static void
update_accel (AdapShortcutRow *self)
{
  const char *accel = adap_shortcuts_item_get_accelerator (self->item);
  const char *action_name = adap_shortcuts_item_get_action_name (self->item);
  char *action_accel = NULL;

  if (action_name && *action_name) {
    GtkRoot *root = gtk_widget_get_root (GTK_WIDGET (self));

    if (GTK_IS_WINDOW (root)) {
      GtkApplication *app = gtk_window_get_application (GTK_WINDOW (root));

      if (!GTK_IS_APPLICATION (app)) {
        GtkWindow *transient_for = gtk_window_get_transient_for (GTK_WINDOW (root));

        if (GTK_IS_WINDOW (transient_for))
          app = gtk_window_get_application (GTK_WINDOW (transient_for));
      }

      if (GTK_IS_APPLICATION (app)) {
        char **action_accels = gtk_application_get_accels_for_action (app, action_name);
        char *new_action_accels = g_strjoinv (" ", action_accels);

        g_free (action_accel);
        action_accel = new_action_accels;

        g_strfreev (action_accels);
      }
    }
  }

  if (action_accel && *action_accel)
    adap_shortcut_label_set_accelerator (ADAP_SHORTCUT_LABEL (self->accel_label), action_accel);
  else
    adap_shortcut_label_set_accelerator (ADAP_SHORTCUT_LABEL (self->accel_label), accel);

  g_free (action_accel);
}

static void
adap_shortcut_row_root (GtkWidget *widget)
{
  AdapShortcutRow *self = ADAP_SHORTCUT_ROW (widget);
  GtkRoot *root;

  GTK_WIDGET_CLASS (adap_shortcut_row_parent_class)->root (widget);

  root = gtk_widget_get_root (widget);

  if (GTK_IS_WINDOW (root)) {
    g_signal_connect_swapped (root, "keys-changed", G_CALLBACK (update_accel), self);

    update_accel (self);
  }
}

static void
adap_shortcut_row_unroot (GtkWidget *widget)
{
  AdapShortcutRow *self = ADAP_SHORTCUT_ROW (widget);
  GtkRoot *root = gtk_widget_get_root (widget);

  if (GTK_IS_WINDOW (root))
    g_signal_handlers_disconnect_by_func (root, update_accel, self);

  GTK_WIDGET_CLASS (adap_shortcut_row_parent_class)->unroot (widget);
}

static void
adap_shortcut_row_constructed (GObject *object)
{
  AdapShortcutRow *self = ADAP_SHORTCUT_ROW (object);

  G_OBJECT_CLASS (adap_shortcut_row_parent_class)->constructed (object);

  g_object_bind_property (self->item, "title", self, "title", G_BINDING_SYNC_CREATE);
  g_object_bind_property (self->item, "title", self->title, "label", G_BINDING_SYNC_CREATE);

  g_object_bind_property (self->item, "subtitle", self->subtitle, "label", G_BINDING_SYNC_CREATE);
  g_object_bind_property_full (self->item, "subtitle", self->subtitle, "visible",
                               G_BINDING_SYNC_CREATE,
                               string_is_not_empty, NULL, NULL, NULL);

  g_signal_connect_object (self->item, "notify::accelerator",
                           G_CALLBACK (update_accel), self, G_CONNECT_SWAPPED);
  g_signal_connect_object (self->item, "notify::action-name",
                           G_CALLBACK (update_accel), self, G_CONNECT_SWAPPED);
}

static void
adap_shortcut_row_dispose (GObject *object)
{
  AdapShortcutRow *self = ADAP_SHORTCUT_ROW (object);

  g_clear_object (&self->item);

  self->title = NULL;
  self->subtitle = NULL;
  self->accel_label = NULL;

  G_OBJECT_CLASS (adap_shortcut_row_parent_class)->dispose (object);
}

static void
adap_shortcut_row_get_property (GObject    *object,
                               guint       prop_id,
                               GValue     *value,
                               GParamSpec *pspec)
{
  AdapShortcutRow *self = ADAP_SHORTCUT_ROW (object);

  switch (prop_id) {
  case PROP_ITEM:
    g_value_set_object (value, self->item);
    break;
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
  }
}

static void
adap_shortcut_row_set_property (GObject      *object,
                               guint         prop_id,
                               const GValue *value,
                               GParamSpec   *pspec)
{
  AdapShortcutRow *self = ADAP_SHORTCUT_ROW (object);

  switch (prop_id) {
  case PROP_ITEM:
    g_set_object (&self->item, g_value_get_object (value));
    break;
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
  }
}

static void
adap_shortcut_row_class_init (AdapShortcutRowClass *klass)
{
  GObjectClass *object_class = G_OBJECT_CLASS (klass);
  GtkWidgetClass *widget_class = GTK_WIDGET_CLASS (klass);

  object_class->constructed = adap_shortcut_row_constructed;
  object_class->dispose = adap_shortcut_row_dispose;
  object_class->get_property = adap_shortcut_row_get_property;
  object_class->set_property = adap_shortcut_row_set_property;

  widget_class->root = adap_shortcut_row_root;
  widget_class->unroot = adap_shortcut_row_unroot;

  props[PROP_ITEM] =
    g_param_spec_object ("item", NULL, NULL,
                         ADAP_TYPE_SHORTCUTS_ITEM,
                         G_PARAM_READWRITE | G_PARAM_CONSTRUCT_ONLY | G_PARAM_STATIC_STRINGS);

  g_object_class_install_properties (object_class, LAST_PROP, props);
}

static void
adap_shortcut_row_init (AdapShortcutRow *self)
{
  GtkWidget *box, *title_box;

  gtk_widget_add_css_class (GTK_WIDGET (self), "shortcut-row");

  box = adap_wrap_box_new ();
  adap_wrap_box_set_child_spacing (ADAP_WRAP_BOX (box), 9);
  adap_wrap_box_set_line_spacing (ADAP_WRAP_BOX (box), 6);
  gtk_widget_set_valign (box, GTK_ALIGN_CENTER);
  gtk_list_box_row_set_child (GTK_LIST_BOX_ROW (self), box);

  title_box = gtk_box_new (GTK_ORIENTATION_VERTICAL, 0);
  gtk_widget_add_css_class (title_box, "title-box");
  gtk_widget_set_valign (title_box, GTK_ALIGN_CENTER);
  adap_wrap_box_append (ADAP_WRAP_BOX (box), title_box);

  self->title = gtk_label_new (NULL);
  gtk_widget_add_css_class (self->title, "title");
  gtk_widget_set_hexpand (self->title, TRUE);
  gtk_widget_set_valign (self->title, GTK_ALIGN_BASELINE_FILL);
  gtk_label_set_xalign (GTK_LABEL (self->title), 0);
  gtk_label_set_width_chars (GTK_LABEL (self->title), 10);
  gtk_label_set_wrap (GTK_LABEL (self->title), TRUE);
  gtk_label_set_wrap_mode (GTK_LABEL (self->title), PANGO_WRAP_WORD_CHAR);
  gtk_box_append (GTK_BOX (title_box), self->title);

  self->subtitle = gtk_label_new (NULL);
  gtk_widget_add_css_class (self->subtitle, "subtitle");
  gtk_widget_set_hexpand (self->subtitle, TRUE);
  gtk_widget_set_valign (self->subtitle, GTK_ALIGN_BASELINE_FILL);
  gtk_label_set_xalign (GTK_LABEL (self->subtitle), 0);
  gtk_label_set_width_chars (GTK_LABEL (self->subtitle), 10);
  gtk_label_set_wrap (GTK_LABEL (self->subtitle), TRUE);
  gtk_label_set_wrap_mode (GTK_LABEL (self->subtitle), PANGO_WRAP_WORD_CHAR);
  gtk_box_append (GTK_BOX (title_box), self->subtitle);

  self->accel_label = adap_shortcut_label_new ("");
  gtk_widget_set_valign (self->accel_label, GTK_ALIGN_CENTER);
  /* Translators: shown in shortcuts dialog, when an action is listed, but
     doesn't actually have a shortcut */
  adap_shortcut_label_set_disabled_text (ADAP_SHORTCUT_LABEL (self->accel_label), _("No Shortcut"));
  adap_shortcut_label_set_wrap (ADAP_SHORTCUT_LABEL (self->accel_label), TRUE);
  adap_wrap_box_append (ADAP_WRAP_BOX (box), self->accel_label);
}

GtkWidget *
adap_shortcut_row_new (AdapShortcutsItem *item)
{
  g_return_val_if_fail (ADAP_IS_SHORTCUTS_ITEM (item), NULL);

  return g_object_new (ADAP_TYPE_SHORTCUT_ROW, "item", item, NULL);
}

AdapShortcutsItem *
adap_shortcut_row_get_item (AdapShortcutRow *self)
{
  g_return_val_if_fail (ADAP_IS_SHORTCUT_ROW (self), NULL);

  return self->item;
}
