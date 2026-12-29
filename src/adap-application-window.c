/*
 * Copyright (C) 2020 Alice Mikhaylenko <alicem@gnome.org>
 * Copyright (C) 2023 Purism SPC
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 */

#include "config.h"

#include "adap-application-window.h"

#include "adap-adaptive-preview-private.h"
#include "adap-breakpoint-bin-private.h"
#include "adap-dialog-host-private.h"
#include "adap-dialog-private.h"
#include "adap-gizmo-private.h"
#include "adap-gtkbuilder-utils-private.h"
#include "adap-main-private.h"
#include "adap-widget-utils-private.h"

/**
 * AdapApplicationWindow:
 *
 * A freeform application window.
 *
 * <picture>
 *   <source srcset="application-window-dark.png" media="(prefers-color-scheme: dark)">
 *   <img src="application-window.png" alt="application-window">
 * </picture>
 *
 * `AdapApplicationWindow` is a [class@Gtk.ApplicationWindow] subclass providing
 * the same features as [class@Window].
 *
 * See [class@Window] for details.
 *
 * Example of an `AdapApplicationWindow` UI definition:
 *
 * ```xml
 * <object class="AdapApplicationWindow">
 *   <property name="content">
 *     <object class="AdapToolbarView">
 *       <child type="top">
 *         <object class="AdapHeaderBar"/>
 *       </child>
 *       <property name="content">
 *         <!-- put your content here -->
 *       </property>
 *     </object>
 *   </property>
 * </object>
 * ```
 *
 * Using [property@Gtk.Application:menubar] is not supported and may result in
 * visual glitches.
 */

typedef struct
{
  GtkWidget *titlebar;
  GtkWidget *bin;
  GtkWidget *dialog_host;
  GtkWidget *adaptive_preview;
} AdapApplicationWindowPrivate;

static void adap_application_window_buildable_init (GtkBuildableIface *iface);

G_DEFINE_TYPE_WITH_CODE (AdapApplicationWindow, adap_application_window, GTK_TYPE_APPLICATION_WINDOW,
                         G_ADD_PRIVATE (AdapApplicationWindow)
                         G_IMPLEMENT_INTERFACE (GTK_TYPE_BUILDABLE, adap_application_window_buildable_init))

static GtkBuildableIface *parent_buildable_iface;

enum {
  PROP_0,
  PROP_CONTENT,
  PROP_CURRENT_BREAKPOINT,
  PROP_DIALOGS,
  PROP_VISIBLE_DIALOG,
  PROP_ADAPTIVE_PREVIEW,
  LAST_PROP,
};

static GParamSpec *props[LAST_PROP];

static void
notify_current_breakpoint_cb (AdapApplicationWindow *self)
{
  g_object_notify_by_pspec (G_OBJECT (self), props[PROP_CURRENT_BREAKPOINT]);
}

static void
notify_visible_dialog_cb (AdapApplicationWindow *self)
{
  g_object_notify_by_pspec (G_OBJECT (self), props[PROP_VISIBLE_DIALOG]);
}

static void
adaptive_preview_exit_cb (AdapApplicationWindow *self)
{
  adap_application_window_set_adaptive_preview (self, FALSE);
}

static gboolean
toggle_adaptive_preview_cb (AdapApplicationWindow *self)
{
  if (!adap_get_inspector_keybinding_enabled ())
    return GDK_EVENT_PROPAGATE;

  gboolean open = adap_application_window_get_adaptive_preview (self);

  adap_application_window_set_adaptive_preview (self, !open);

  return GDK_EVENT_STOP;
}

static void
adap_application_window_size_allocate (GtkWidget *widget,
                                      int        width,
                                      int        height,
                                      int        baseline)
{
  AdapApplicationWindow *self = ADAP_APPLICATION_WINDOW (widget);
  AdapApplicationWindowPrivate *priv = adap_application_window_get_instance_private (self);
  GtkWidget *child;

  /* We don't want to allow any other titlebar */
  if (gtk_window_get_titlebar (GTK_WINDOW (self)) != priv->titlebar)
    g_error ("gtk_window_set_titlebar() is not supported for AdapApplicationWindow");

  child = gtk_window_get_child (GTK_WINDOW (self));
  if (child != priv->dialog_host && child != priv->adaptive_preview)
    g_error ("gtk_window_set_child() is not supported for AdapApplicationWindow");

  GTK_WIDGET_CLASS (adap_application_window_parent_class)->size_allocate (widget,
                                                                         width,
                                                                         height,
                                                                         baseline);
}

static void
adap_application_window_get_property (GObject    *object,
                                     guint       prop_id,
                                     GValue     *value,
                                     GParamSpec *pspec)
{
  AdapApplicationWindow *self = ADAP_APPLICATION_WINDOW (object);

  switch (prop_id) {
  case PROP_CONTENT:
    g_value_set_object (value, adap_application_window_get_content (self));
    break;
  case PROP_CURRENT_BREAKPOINT:
    g_value_set_object (value, adap_application_window_get_current_breakpoint (self));
    break;
  case PROP_DIALOGS:
    g_value_take_object (value, adap_application_window_get_dialogs (self));
    break;
  case PROP_VISIBLE_DIALOG:
    g_value_set_object (value, adap_application_window_get_visible_dialog (self));
    break;
  case PROP_ADAPTIVE_PREVIEW:
    g_value_set_boolean (value, adap_application_window_get_adaptive_preview (self));
    break;
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
  }
}

static void
adap_application_window_set_property (GObject      *object,
                                     guint         prop_id,
                                     const GValue *value,
                                     GParamSpec   *pspec)
{
  AdapApplicationWindow *self = ADAP_APPLICATION_WINDOW (object);

  switch (prop_id) {
  case PROP_CONTENT:
    adap_application_window_set_content (self, g_value_get_object (value));
    break;
  case PROP_ADAPTIVE_PREVIEW:
    adap_application_window_set_adaptive_preview (self, g_value_get_boolean (value));
    break;
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
  }
}

static void
adap_application_window_class_init (AdapApplicationWindowClass *klass)
{
  GObjectClass *object_class = G_OBJECT_CLASS (klass);
  GtkWidgetClass *widget_class = GTK_WIDGET_CLASS (klass);

  object_class->get_property = adap_application_window_get_property;
  object_class->set_property = adap_application_window_set_property;
  widget_class->size_allocate = adap_application_window_size_allocate;

  /**
   * AdapApplicationWindow:content:
   *
   * The content widget.
   *
   * This property should always be used instead of [property@Gtk.Window:child].
   */
  props[PROP_CONTENT] =
    g_param_spec_object ("content", NULL, NULL,
                         GTK_TYPE_WIDGET,
                         G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY);

  /**
   * AdapApplicationWindow:current-breakpoint:
   *
   * The current breakpoint.
   *
   * Since: 1.4
   */
  props[PROP_CURRENT_BREAKPOINT] =
    g_param_spec_object ("current-breakpoint", NULL, NULL,
                         ADAP_TYPE_BREAKPOINT,
                         G_PARAM_READABLE | G_PARAM_STATIC_STRINGS);

  /**
   * AdapApplicationWindow:dialogs:
   *
   * The open dialogs.
   *
   * Since: 1.5
   */
  props[PROP_DIALOGS] =
    g_param_spec_object ("dialogs", NULL, NULL,
                         G_TYPE_LIST_MODEL,
                         G_PARAM_READABLE | G_PARAM_STATIC_STRINGS);

  /**
   * AdapApplicationWindow:visible-dialog:
   *
   * The currently visible dialog
   *
   * Since: 1.5
   */
  props[PROP_VISIBLE_DIALOG] =
    g_param_spec_object ("visible-dialog", NULL, NULL,
                         ADAP_TYPE_DIALOG,
                         G_PARAM_READABLE | G_PARAM_STATIC_STRINGS);

  /**
   * AdapApplicationWindow:adaptive-preview:
   *
   * Whether adaptive preview is currently open.
   *
   * Adaptive preview is a debugging tool used for testing the window
   * contents at specific screen sizes, simulating mobile environment.
   *
   * Adaptive preview can always be accessed from inspector. This function
   * allows applications to open it manually.
   *
   * Most applications should not use this property.
   *
   * Since: 1.7
   */
  props[PROP_ADAPTIVE_PREVIEW] =
    g_param_spec_boolean ("adaptive-preview", NULL, NULL,
                          FALSE,
                          G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY);

  g_object_class_install_properties (object_class, LAST_PROP, props);
}

static void
adap_application_window_init (AdapApplicationWindow *self)
{
  AdapApplicationWindowPrivate *priv = adap_application_window_get_instance_private (self);
  GtkEventController *shortcut_controller;
  GtkShortcut *shortcut;

  priv->titlebar = adap_gizmo_new_with_role ("nothing", GTK_ACCESSIBLE_ROLE_PRESENTATION,
                                            NULL, NULL, NULL, NULL, NULL, NULL);
  gtk_widget_set_visible (priv->titlebar, FALSE);
  gtk_window_set_titlebar (GTK_WINDOW (self), priv->titlebar);

  priv->dialog_host = adap_dialog_host_new ();
  gtk_window_set_child (GTK_WINDOW (self), priv->dialog_host);
  adap_dialog_host_set_proxy (ADAP_DIALOG_HOST (priv->dialog_host), GTK_WIDGET (self));

  priv->bin = adap_breakpoint_bin_new ();
  adap_breakpoint_bin_set_warning_widget (ADAP_BREAKPOINT_BIN (priv->bin),
                                         GTK_WIDGET (self));
  adap_dialog_host_set_child (ADAP_DIALOG_HOST (priv->dialog_host), priv->bin);

  g_signal_connect_swapped (priv->bin, "notify::current-breakpoint",
                            G_CALLBACK (notify_current_breakpoint_cb), self);
  g_signal_connect_swapped (priv->dialog_host, "notify::visible-dialog",
                            G_CALLBACK (notify_visible_dialog_cb), self);

  gtk_widget_set_size_request (GTK_WIDGET (self), 360, 200);

  gtk_application_window_set_show_menubar (GTK_APPLICATION_WINDOW (self), FALSE);

  if (adap_is_adaptive_preview ())
    adap_application_window_set_adaptive_preview (self, TRUE);

  shortcut = gtk_shortcut_new (gtk_keyval_trigger_new (GDK_KEY_M, GDK_CONTROL_MASK | GDK_SHIFT_MASK),
                               gtk_callback_action_new ((GtkShortcutFunc) toggle_adaptive_preview_cb, self, NULL));

  shortcut_controller = gtk_shortcut_controller_new ();
  gtk_shortcut_controller_set_scope (GTK_SHORTCUT_CONTROLLER (shortcut_controller), GTK_SHORTCUT_SCOPE_GLOBAL);
  gtk_shortcut_controller_add_shortcut (GTK_SHORTCUT_CONTROLLER (shortcut_controller), shortcut);
  gtk_widget_add_controller (GTK_WIDGET (self), shortcut_controller);
}

static void
adap_application_window_buildable_add_child (GtkBuildable *buildable,
                                            GtkBuilder   *builder,
                                            GObject      *child,
                                            const char   *type)
{
  if (!g_strcmp0 (type, "titlebar")) {
    GTK_BUILDER_WARN_INVALID_CHILD_TYPE (buildable, type);
  } else if (GTK_IS_WIDGET (child)) {
    gtk_buildable_child_deprecation_warning (buildable, builder, NULL, "content");
    adap_application_window_set_content (ADAP_APPLICATION_WINDOW (buildable), GTK_WIDGET (child));
  } else if (ADAP_IS_BREAKPOINT (child)) {
    adap_application_window_add_breakpoint (ADAP_APPLICATION_WINDOW (buildable),
                                           g_object_ref (ADAP_BREAKPOINT (child)));
  } else {
    parent_buildable_iface->add_child (buildable, builder, child, type);
  }
}

static void
adap_application_window_buildable_init (GtkBuildableIface *iface)
{
  parent_buildable_iface = g_type_interface_peek_parent (iface);

  iface->add_child = adap_application_window_buildable_add_child;
}

/**
 * adap_application_window_new:
 * @app: an application instance
 *
 * Creates a new `AdapApplicationWindow` for @app.
 *
 * Returns: the newly created `AdapApplicationWindow`
 */
GtkWidget *
adap_application_window_new (GtkApplication *app)
{
  return g_object_new (ADAP_TYPE_APPLICATION_WINDOW,
                       "application", app,
                       NULL);
}

/**
 * adap_application_window_set_content:
 * @self: an application window
 * @content: (nullable): the content widget
 *
 * Sets the content widget of @self.
 *
 * This method should always be used instead of [method@Gtk.Window.set_child].
 */
void
adap_application_window_set_content (AdapApplicationWindow *self,
                                    GtkWidget            *content)
{
  AdapApplicationWindowPrivate *priv;

  g_return_if_fail (ADAP_IS_APPLICATION_WINDOW (self));
  g_return_if_fail (content == NULL || GTK_IS_WIDGET (content));

  priv = adap_application_window_get_instance_private (self);

  if (adap_application_window_get_content (self) == content)
    return;

  if (content)
    g_return_if_fail (gtk_widget_get_parent (content) == NULL);

  adap_breakpoint_bin_set_child (ADAP_BREAKPOINT_BIN (priv->bin), content);

  g_object_notify_by_pspec (G_OBJECT (self), props[PROP_CONTENT]);
}

/**
 * adap_application_window_get_content:
 * @self: an application window
 *
 * Gets the content widget of @self.
 *
 * This method should always be used instead of [method@Gtk.Window.get_child].
 *
 * Returns: (nullable) (transfer none): the content widget of @self
 */
GtkWidget *
adap_application_window_get_content (AdapApplicationWindow *self)
{
  AdapApplicationWindowPrivate *priv;

  g_return_val_if_fail (ADAP_IS_APPLICATION_WINDOW (self), NULL);

  priv = adap_application_window_get_instance_private (self);

  return adap_breakpoint_bin_get_child (ADAP_BREAKPOINT_BIN (priv->bin));
}

/**
 * adap_application_window_add_breakpoint:
 * @self: an application window
 * @breakpoint: (transfer full): the breakpoint to add
 *
 * Adds @breakpoint to @self.
 *
 * Since: 1.4
 */
void
adap_application_window_add_breakpoint (AdapApplicationWindow *self,
                                       AdapBreakpoint        *breakpoint)
{
  AdapApplicationWindowPrivate *priv;

  g_return_if_fail (ADAP_IS_APPLICATION_WINDOW (self));
  g_return_if_fail (ADAP_IS_BREAKPOINT (breakpoint));

  priv = adap_application_window_get_instance_private (self);

  adap_breakpoint_bin_add_breakpoint (ADAP_BREAKPOINT_BIN (priv->bin), breakpoint);
}

/**
 * adap_application_window_get_current_breakpoint:
 * @self: an application window
 *
 * Gets the current breakpoint.
 *
 * Returns: (nullable) (transfer none): the current breakpoint
 *
 * Since: 1.4
 */
AdapBreakpoint *
adap_application_window_get_current_breakpoint (AdapApplicationWindow *self)
{
  AdapApplicationWindowPrivate *priv;

  g_return_val_if_fail (ADAP_IS_APPLICATION_WINDOW (self), NULL);

  priv = adap_application_window_get_instance_private (self);

  return adap_breakpoint_bin_get_current_breakpoint (ADAP_BREAKPOINT_BIN (priv->bin));
}

/**
 * adap_application_window_get_dialogs:
 * @self: an application window
 *
 * Returns a [iface@Gio.ListModel] that contains the open dialogs of @self.
 *
 * This can be used to keep an up-to-date view.
 *
 * Returns: (transfer full): a list model for the dialogs of @self
 *
 * Since: 1.5
 */
GListModel *
adap_application_window_get_dialogs (AdapApplicationWindow *self)
{
  AdapApplicationWindowPrivate *priv;

  g_return_val_if_fail (ADAP_IS_APPLICATION_WINDOW (self), NULL);

  priv = adap_application_window_get_instance_private (self);

  return adap_dialog_host_get_dialogs (ADAP_DIALOG_HOST (priv->dialog_host));
}

/**
 * adap_application_window_get_visible_dialog:
 * @self: an application window
 *
 * Returns the currently visible dialog in @self, if there's one.
 *
 * Returns: (transfer none) (nullable): the visible dialog
 *
 * Since: 1.5
 */
AdapDialog *
adap_application_window_get_visible_dialog (AdapApplicationWindow *self)
{
  AdapApplicationWindowPrivate *priv;

  g_return_val_if_fail (ADAP_IS_APPLICATION_WINDOW (self), NULL);

  priv = adap_application_window_get_instance_private (self);

  return adap_dialog_host_get_visible_dialog (ADAP_DIALOG_HOST (priv->dialog_host));
}

/**
 * adap_application_window_get_adaptive_preview:
 * @self: an application window
 *
 * Gets whether adaptive preview for @self is currently open.
 *
 * Returns: whether adaptive preview is open.
 *
 * Since: 1.7
 */
gboolean
adap_application_window_get_adaptive_preview (AdapApplicationWindow *self)
{
  AdapApplicationWindowPrivate *priv;

  g_return_val_if_fail (ADAP_IS_APPLICATION_WINDOW (self), FALSE);

  priv = adap_application_window_get_instance_private (self);

  return priv->adaptive_preview != NULL;
}

/**
 * adap_application_window_set_adaptive_preview:
 * @self: an application window
 * @adaptive_preview: whether to open adaptive preview
 *
 * Sets whether adaptive preview for @self is currently open.
 *
 * Adaptive preview is a debugging tool used for testing the window
 * contents at specific screen sizes, simulating mobile environment.
 *
 * Adaptive preview can always be accessed from inspector. This function
 * allows applications to open it manually.
 *
 * Most applications should not use this function.
 *
 * Since: 1.7
 */
void
adap_application_window_set_adaptive_preview (AdapApplicationWindow *self,
                                             gboolean              adaptive_preview)
{
  AdapApplicationWindowPrivate *priv;

  g_return_if_fail (ADAP_IS_APPLICATION_WINDOW (self));

  priv = adap_application_window_get_instance_private (self);

  if (adaptive_preview == adap_application_window_get_adaptive_preview (self))
    return;

  g_object_ref (priv->dialog_host);

  if (adaptive_preview) {
    GtkWidget *screen;

    priv->adaptive_preview = adap_adaptive_preview_new ();
    gtk_window_set_child (GTK_WINDOW (self), priv->adaptive_preview);
    g_signal_connect_swapped (priv->adaptive_preview, "exit",
                              G_CALLBACK (adaptive_preview_exit_cb), self);

    screen = adap_adaptive_preview_get_screen (ADAP_ADAPTIVE_PREVIEW (priv->adaptive_preview));

    adap_breakpoint_bin_set_warning_widget (ADAP_BREAKPOINT_BIN (priv->bin), screen);
    adap_breakpoint_bin_set_warnings (ADAP_BREAKPOINT_BIN (priv->bin), FALSE, TRUE);

    adap_adaptive_preview_set_child (ADAP_ADAPTIVE_PREVIEW (priv->adaptive_preview),
                                    priv->dialog_host);
  } else {
    adap_adaptive_preview_set_child (ADAP_ADAPTIVE_PREVIEW (priv->adaptive_preview),
                                    NULL);
    adap_breakpoint_bin_set_warning_widget (ADAP_BREAKPOINT_BIN (priv->bin),
                                           GTK_WIDGET (self));
    adap_breakpoint_bin_set_warnings (ADAP_BREAKPOINT_BIN (priv->bin), TRUE, TRUE);

    gtk_window_set_child (GTK_WINDOW (self), priv->dialog_host);
    priv->adaptive_preview = NULL;
  }

  g_object_unref (priv->dialog_host);

  g_object_notify_by_pspec (G_OBJECT (self), props[PROP_ADAPTIVE_PREVIEW]);
}
