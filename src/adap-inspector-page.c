/*
 * Copyright (C) 2021 Purism SPC
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * Author: Alice Mikhaylenko <alice.mikhaylenko@puri.sm>
 */

#include "config.h"
#include <glib/gi18n.h>

#include "adap-inspector-page-private.h"

#include <adapta.h>
#include "adap-gizmo-private.h"
#include "adap-preferences-group.h"
#include "adap-settings-private.h"

struct _AdapInspectorPage
{
  AdapBin parent_instance;

  AdapSettings *settings;

  AdapSwitchRow *support_color_schemes_row;
  AdapComboRow *color_scheme_row;
  AdapSwitchRow *high_contrast_row;
  AdapSwitchRow *support_accent_colors_row;
  AdapComboRow *accent_color_row;
  AdapPreferencesGroup *adaptive_preview_group;

  GObject *object;

  gboolean realized;
};

G_DEFINE_FINAL_TYPE (AdapInspectorPage, adap_inspector_page, ADAP_TYPE_BIN)

enum {
  PROP_0,
  PROP_TITLE,
  PROP_OBJECT,
  LAST_PROP,
};

static GParamSpec *props[LAST_PROP];

static gboolean
is_window_compatible (GObject *item)
{
  return ADAP_IS_WINDOW (item) || ADAP_IS_APPLICATION_WINDOW (item);
}

static GtkWidget *
create_window_row_cb (GtkWindow        *window,
                      AdapInspectorPage *self)
{
  GtkWidget *row, *btn;

  row = adap_action_row_new ();
  adap_preferences_row_set_use_markup (ADAP_PREFERENCES_ROW (row), FALSE);
  g_object_bind_property (window, "title", row, "title", G_BINDING_SYNC_CREATE);
  adap_action_row_set_subtitle (ADAP_ACTION_ROW (row), G_OBJECT_TYPE_NAME (window));

  btn = gtk_toggle_button_new ();
  gtk_button_set_icon_name (GTK_BUTTON (btn), "adap-adaptive-preview-symbolic");
  /* Translators: tooltip of the buttons in each row in the adaptive preview section */
  gtk_widget_set_tooltip_text (btn, _("Adaptive Preview"));
  gtk_widget_set_valign (btn, GTK_ALIGN_CENTER);
  gtk_widget_add_css_class (btn, "flat");
  g_object_bind_property (window, "adaptive-preview", btn, "active",
                          G_BINDING_SYNC_CREATE | G_BINDING_BIDIRECTIONAL);
  adap_action_row_add_suffix (ADAP_ACTION_ROW (row), btn);

  return row;
}

static void
color_scheme_changed_cb (AdapInspectorPage *self)
{
  GtkEnumListItem *item = adap_combo_row_get_selected_item (self->color_scheme_row);
  AdapSystemColorScheme color_scheme = gtk_enum_list_item_get_value (item);

  adap_settings_override_color_scheme (self->settings, color_scheme);
}

static void
support_color_schemes_changed_cb (AdapInspectorPage *self)
{
  gboolean supports = adap_switch_row_get_active (self->support_color_schemes_row);

  adap_settings_override_system_supports_color_schemes (self->settings, supports);

  if (supports)
    color_scheme_changed_cb (self);
}

static void
high_contrast_changed_cb (AdapInspectorPage *self)
{
  gboolean hc = adap_switch_row_get_active (self->high_contrast_row);

  adap_settings_override_high_contrast (self->settings, hc);
}

static void
accent_color_changed_cb (AdapInspectorPage *self)
{
  GdkRGBA accent_rgba;

  GtkEnumListItem *item = adap_combo_row_get_selected_item (self->accent_color_row);
  AdapAccentColor accent_color = gtk_enum_list_item_get_value (item);

  adap_accent_color_to_rgba (accent_color, &accent_rgba);
  adap_settings_override_accent_color (self->settings, accent_rgba);
}

static void
support_accent_colors_changed_cb (AdapInspectorPage *self)
{
  gboolean supports = adap_switch_row_get_active (self->support_accent_colors_row);

  adap_settings_override_system_supports_accent_colors (self->settings, supports);

  if (supports)
    accent_color_changed_cb (self);
}

static char *
get_system_color_scheme_name (GtkEnumListItem *item,
                              gpointer         user_data)
{
  switch (gtk_enum_list_item_get_value (item)) {
  case ADAP_SYSTEM_COLOR_SCHEME_DEFAULT:
    /* Translators: one of the color scheme dropdown options in inspector.
       No preference here means that the system doesn't care if the app is
       light or dark. */
    return g_strdup (_("No Preference"));
  case ADAP_SYSTEM_COLOR_SCHEME_PREFER_DARK:
    /* Translators: one of the color scheme dropdown options in inspector.
       The system prefers apps to be dark. */
    return g_strdup (_("Prefer Dark"));
  case ADAP_SYSTEM_COLOR_SCHEME_PREFER_LIGHT:
    /* Translators: one of the color scheme dropdown options in inspector.
       The system prefers apps to be light. */
    return g_strdup (_("Prefer Light"));
  default:
    return NULL;
  }
  return "";
}

static char *
get_accent_color_name (GtkEnumListItem *item,
                       gpointer         user_data)
{
  switch (gtk_enum_list_item_get_value (item)) {
  case ADAP_ACCENT_COLOR_BLUE:
    /* Translators: one of the accent color dropdown options in inspector */
    return g_strdup (_("Blue"));
  case ADAP_ACCENT_COLOR_TEAL:
    /* Translators: one of the accent color dropdown options in inspector */
    return g_strdup (_("Teal"));
  case ADAP_ACCENT_COLOR_GREEN:
    /* Translators: one of the accent color dropdown options in inspector */
    return g_strdup (_("Green"));
  case ADAP_ACCENT_COLOR_YELLOW:
    /* Translators: one of the accent color dropdown options in inspector */
    return g_strdup (_("Yellow"));
  case ADAP_ACCENT_COLOR_ORANGE:
    /* Translators: one of the accent color dropdown options in inspector */
    return g_strdup (_("Orange"));
  case ADAP_ACCENT_COLOR_RED:
    /* Translators: one of the accent color dropdown options in inspector */
    return g_strdup (_("Red"));
  case ADAP_ACCENT_COLOR_PINK:
    /* Translators: one of the accent color dropdown options in inspector */
    return g_strdup (_("Pink"));
  case ADAP_ACCENT_COLOR_PURPLE:
    /* Translators: one of the accent color dropdown options in inspector */
    return g_strdup (_("Purple"));
  case ADAP_ACCENT_COLOR_SLATE:
    /* Translators: one of the accent color dropdown options in inspector */
    return g_strdup (_("Slate"));
  default:
    g_assert_not_reached ();
  }
}

static void
selected_item_changed (AdapComboRow *row,
                       GParamSpec  *pspec,
                       GtkListItem *item)
{
  GtkWidget *checkmark = g_object_get_data (G_OBJECT (item), "checkmark");

  if (adap_combo_row_get_selected_item (row) == gtk_list_item_get_item (item))
    gtk_widget_set_opacity (checkmark, 1);
  else
    gtk_widget_set_opacity (checkmark, 0);
}

static void
color_snapshot_cb (AdapGizmo    *color,
                   GtkSnapshot *snapshot)
{
  GtkListItem *item = g_object_get_data (G_OBJECT (color), "item");
  GtkEnumListItem *enum_list_item;
  AdapAccentColor accent;
  GdkRGBA rgba;
  int w, h;

  w = gtk_widget_get_width (GTK_WIDGET (color));
  h = gtk_widget_get_height (GTK_WIDGET (color));

  enum_list_item = GTK_ENUM_LIST_ITEM (gtk_list_item_get_item (item));
  accent = gtk_enum_list_item_get_value (enum_list_item);

  adap_accent_color_to_rgba (accent, &rgba);

  gtk_snapshot_append_color (snapshot, &rgba, &GRAPHENE_RECT_INIT (0, 0, w, h));
}

static void
accent_color_item_setup_cb (GtkSignalListItemFactory *factory,
                            GtkListItem              *item)
{
  GtkWidget *box, *color, *title, *checkmark;

  box = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 0);

  color = adap_gizmo_new_with_role ("color",
                                   GTK_ACCESSIBLE_ROLE_PRESENTATION,
                                   NULL, NULL,
                                   color_snapshot_cb,
                                   NULL, NULL, NULL);
  gtk_widget_set_valign (color, GTK_ALIGN_CENTER);
  gtk_widget_set_overflow (color, GTK_OVERFLOW_HIDDEN);
  gtk_box_append (GTK_BOX (box), color);

  title = gtk_label_new (NULL);
  gtk_label_set_xalign (GTK_LABEL (title), 0.0);
  gtk_label_set_ellipsize (GTK_LABEL (title), PANGO_ELLIPSIZE_END);
  gtk_label_set_max_width_chars (GTK_LABEL (title), 20);
  gtk_widget_set_valign (title, GTK_ALIGN_CENTER);
  gtk_box_append (GTK_BOX (box), title);

  checkmark = g_object_new (GTK_TYPE_IMAGE,
                            "accessible-role", GTK_ACCESSIBLE_ROLE_PRESENTATION,
                            "icon-name", "object-select-symbolic",
                            NULL);
  gtk_box_append (GTK_BOX (box), checkmark);

  g_object_set_data (G_OBJECT (item), "box", box);
  g_object_set_data (G_OBJECT (item), "color", color);
  g_object_set_data (G_OBJECT (item), "title", title);
  g_object_set_data (G_OBJECT (item), "checkmark", checkmark);

  g_object_set_data (G_OBJECT (color), "item", item);

  gtk_list_item_set_child (item, box);
}

static void
accent_color_item_bind_cb (GtkSignalListItemFactory *factory,
                           GtkListItem              *item,
                           AdapInspectorPage         *self)
{
  AdapComboRow *row = self->accent_color_row;
  GtkWidget *box, *color, *title, *checkmark;
  GtkEnumListItem *enum_list_item;
  char *accent_name;
  GtkWidget *popup;

  enum_list_item = GTK_ENUM_LIST_ITEM (gtk_list_item_get_item (item));
  accent_name = get_accent_color_name (enum_list_item, NULL);

  box = g_object_get_data (G_OBJECT (item), "box");
  color = g_object_get_data (G_OBJECT (item), "color");
  title = g_object_get_data (G_OBJECT (item), "title");
  checkmark = g_object_get_data (G_OBJECT (item), "checkmark");

  gtk_label_set_label (GTK_LABEL (title), accent_name);

  gtk_widget_queue_draw (color);

  popup = gtk_widget_get_ancestor (title, GTK_TYPE_POPOVER);
  if (popup && gtk_widget_is_ancestor (popup, GTK_WIDGET (row))) {
    gtk_box_set_spacing (GTK_BOX (box), 0);
    gtk_widget_set_visible (checkmark, TRUE);
    g_signal_connect (row, "notify::selected-item",
                      G_CALLBACK (selected_item_changed), item);
    selected_item_changed (row, NULL, item);
  } else {
    gtk_box_set_spacing (GTK_BOX (box), 6);
    gtk_widget_set_visible (checkmark, FALSE);
  }

  g_free (accent_name);
}

static void
accent_color_item_unbind_cb (GtkSignalListItemFactory *factory,
                             GtkListItem              *item,
                             AdapInspectorPage         *self)
{
  AdapComboRow *row = self->accent_color_row;

  g_signal_handlers_disconnect_by_func (row, selected_item_changed, item);
}

static void
adap_inspector_page_get_property (GObject    *object,
                                 guint       prop_id,
                                 GValue     *value,
                                 GParamSpec *pspec)
{
  AdapInspectorPage *self = ADAP_INSPECTOR_PAGE (object);

  switch (prop_id) {
  case PROP_TITLE:
    /* Translators: the name of the library, not the stylesheet */
    g_value_set_string (value, _("Adapta"));
    break;
  case PROP_OBJECT:
    g_value_set_object (value, self->object);
    break;
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
  }
}

static void
adap_inspector_page_set_property (GObject      *object,
                                 guint         prop_id,
                                 const GValue *value,
                                 GParamSpec   *pspec)
{
  AdapInspectorPage *self = ADAP_INSPECTOR_PAGE (object);

  switch (prop_id) {
  case PROP_OBJECT:
    g_set_object (&self->object, g_value_get_object (value));
    break;
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
  }
}

static void
adap_inspector_page_dispose (GObject *object)
{
  AdapInspectorPage *self = ADAP_INSPECTOR_PAGE (object);

  if (self->settings) {
    adap_settings_end_override (self->settings);
    self->settings = NULL;
  }

  g_clear_object (&self->object);

  G_OBJECT_CLASS (adap_inspector_page_parent_class)->dispose (object);
}

static void
adap_inspector_page_realize (GtkWidget *widget)
{
  AdapInspectorPage *self = ADAP_INSPECTOR_PAGE (widget);

  GTK_WIDGET_CLASS (adap_inspector_page_parent_class)->realize (widget);

  if (!self->realized) {
    gtk_icon_theme_add_resource_path (gtk_icon_theme_get_for_display (gtk_widget_get_display (GTK_WIDGET (self))),
                                    "/org/gnome/Adapta/icons");
    self->realized = TRUE;
  }
}

static void
adap_inspector_page_class_init (AdapInspectorPageClass *klass)
{
  GObjectClass *object_class = G_OBJECT_CLASS (klass);
  GtkWidgetClass *widget_class = GTK_WIDGET_CLASS (klass);

  object_class->get_property = adap_inspector_page_get_property;
  object_class->set_property = adap_inspector_page_set_property;
  object_class->dispose = adap_inspector_page_dispose;

  widget_class->realize = adap_inspector_page_realize;

  props[PROP_TITLE] =
    g_param_spec_string ("title", NULL, NULL,
                         "Libadapta",
                         G_PARAM_READABLE | G_PARAM_STATIC_STRINGS);

  props[PROP_OBJECT] =
    g_param_spec_object ("object", NULL, NULL,
                         G_TYPE_OBJECT,
                         G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS);

  g_object_class_install_properties (object_class, LAST_PROP, props);

  gtk_widget_class_set_template_from_resource (widget_class,
                                               "/org/gnome/Adapta/ui/adap-inspector-page.ui");

  gtk_widget_class_bind_template_child (widget_class, AdapInspectorPage, support_color_schemes_row);
  gtk_widget_class_bind_template_child (widget_class, AdapInspectorPage, color_scheme_row);
  gtk_widget_class_bind_template_child (widget_class, AdapInspectorPage, high_contrast_row);
  gtk_widget_class_bind_template_child (widget_class, AdapInspectorPage, support_accent_colors_row);
  gtk_widget_class_bind_template_child (widget_class, AdapInspectorPage, accent_color_row);
  gtk_widget_class_bind_template_child (widget_class, AdapInspectorPage, adaptive_preview_group);

  gtk_widget_class_bind_template_callback (widget_class, get_system_color_scheme_name);
  gtk_widget_class_bind_template_callback (widget_class, get_accent_color_name);
  gtk_widget_class_bind_template_callback (widget_class, accent_color_item_setup_cb);
  gtk_widget_class_bind_template_callback (widget_class, accent_color_item_bind_cb);
  gtk_widget_class_bind_template_callback (widget_class, accent_color_item_unbind_cb);
  gtk_widget_class_bind_template_callback (widget_class, support_color_schemes_changed_cb);
  gtk_widget_class_bind_template_callback (widget_class, support_accent_colors_changed_cb);
  gtk_widget_class_bind_template_callback (widget_class, color_scheme_changed_cb);
  gtk_widget_class_bind_template_callback (widget_class, high_contrast_changed_cb);
  gtk_widget_class_bind_template_callback (widget_class, accent_color_changed_cb);
}

static void
adap_inspector_page_init (AdapInspectorPage *self)
{
  AdapSystemColorScheme color_scheme;
  GdkRGBA accent_rgba;
  gboolean supports, hc;
  GtkFilter *filter;
  GtkFilterListModel *windows;

  self->settings = adap_settings_get_default ();

  gtk_widget_init_template (GTK_WIDGET (self));

  adap_settings_start_override (self->settings);

  color_scheme = adap_settings_get_color_scheme (self->settings);
  adap_combo_row_set_selected (self->color_scheme_row, color_scheme);

  supports = adap_settings_get_system_supports_color_schemes (self->settings);
  adap_switch_row_set_active (self->support_color_schemes_row, supports);

  hc = adap_settings_get_high_contrast (self->settings);
  adap_switch_row_set_active (self->high_contrast_row, hc);

  accent_rgba = adap_settings_get_accent_color (self->settings);
  adap_combo_row_set_selected (self->accent_color_row, adap_accent_color_nearest_from_rgba (&accent_rgba));

  supports = adap_settings_get_system_supports_accent_colors (self->settings);
  adap_switch_row_set_active (self->support_accent_colors_row, supports);

  filter = GTK_FILTER (gtk_custom_filter_new ((GtkCustomFilterFunc) is_window_compatible, NULL, NULL));
  windows = gtk_filter_list_model_new (g_object_ref (gtk_window_get_toplevels ()), filter);

  adap_preferences_group_bind_model (self->adaptive_preview_group,
                                    G_LIST_MODEL (windows),
                                    (GtkListBoxCreateWidgetFunc) create_window_row_cb,
                                    self,
                                    NULL);

  g_object_unref (windows);
}
