/*
 * Copyright (C) 2023 Purism SPC
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * Author: Alice Mikhaylenko <alice.mikhaylenko@puri.sm>
 */

#include "config.h"

#include "adap-settings-impl-private.h"

#include "adap-marshalers.h"

typedef struct
{
  gboolean has_color_scheme;
  gboolean has_high_contrast;
  gboolean has_accent_colors;
  gboolean has_document_font_name;
  gboolean has_monospace_font_name;
  gboolean has_theme_name;

  AdapSystemColorScheme color_scheme;
  gboolean high_contrast;
  GdkRGBA accent_color;
  char *document_font_name;
  char *monospace_font_name;
  char *theme_name;
} AdapSettingsImplPrivate;

G_DEFINE_ABSTRACT_TYPE_WITH_PRIVATE (AdapSettingsImpl, adap_settings_impl, G_TYPE_OBJECT)

enum {
  SIGNAL_PREPARE,
  SIGNAL_COLOR_SCHEME_CHANGED,
  SIGNAL_HIGH_CONTRAST_CHANGED,
  SIGNAL_ACCENT_COLOR_CHANGED,
  SIGNAL_DOCUMENT_FONT_NAME_CHANGED,
  SIGNAL_MONOSPACE_FONT_NAME_CHANGED,
  SIGNAL_THEME_NAME_CHANGED,
  SIGNAL_LAST_SIGNAL,
};

static guint signals[SIGNAL_LAST_SIGNAL];

static GdkRGBA fallback_accent_rgba;

static void
adap_settings_impl_dispose (GObject *object)
{
  AdapSettingsImpl *self = ADAP_SETTINGS_IMPL (object);
  AdapSettingsImplPrivate *priv = adap_settings_impl_get_instance_private (self);

  g_clear_pointer (&priv->document_font_name, g_free);
  g_clear_pointer (&priv->monospace_font_name, g_free);
  g_clear_pointer (&priv->theme_name, g_free);

  G_OBJECT_CLASS (adap_settings_impl_parent_class)->dispose (object);
}

static void
adap_settings_impl_class_init (AdapSettingsImplClass *klass)
{
  GObjectClass *object_class = G_OBJECT_CLASS (klass);

  object_class->dispose = adap_settings_impl_dispose;

  signals[SIGNAL_COLOR_SCHEME_CHANGED] =
    g_signal_new ("color-scheme-changed",
                  G_TYPE_FROM_CLASS (klass),
                  G_SIGNAL_RUN_FIRST,
                  0,
                  NULL, NULL,
                  adap_marshal_VOID__ENUM,
                  G_TYPE_NONE,
                  1,
                  ADAP_TYPE_SYSTEM_COLOR_SCHEME);
  g_signal_set_va_marshaller (signals[SIGNAL_COLOR_SCHEME_CHANGED],
                              G_TYPE_FROM_CLASS (klass),
                              adap_marshal_VOID__ENUMv);

  signals[SIGNAL_HIGH_CONTRAST_CHANGED] =
    g_signal_new ("high-contrast-changed",
                  G_TYPE_FROM_CLASS (klass),
                  G_SIGNAL_RUN_FIRST,
                  0,
                  NULL, NULL,
                  adap_marshal_VOID__BOOLEAN,
                  G_TYPE_NONE,
                  1,
                  G_TYPE_BOOLEAN);
  g_signal_set_va_marshaller (signals[SIGNAL_HIGH_CONTRAST_CHANGED],
                              G_TYPE_FROM_CLASS (klass),
                              adap_marshal_VOID__BOOLEANv);

  signals[SIGNAL_ACCENT_COLOR_CHANGED] =
    g_signal_new ("accent-color-changed",
                  G_TYPE_FROM_CLASS (klass),
                  G_SIGNAL_RUN_FIRST,
                  0,
                  NULL, NULL,
                  adap_marshal_VOID__BOXED,
                  G_TYPE_NONE,
                  1,
                  GDK_TYPE_RGBA);
  g_signal_set_va_marshaller (signals[SIGNAL_ACCENT_COLOR_CHANGED],
                              G_TYPE_FROM_CLASS (klass),
                              adap_marshal_VOID__BOXEDv);

  signals[SIGNAL_DOCUMENT_FONT_NAME_CHANGED] =
    g_signal_new ("document-font-name-changed",
                  G_TYPE_FROM_CLASS (klass),
                  G_SIGNAL_RUN_FIRST,
                  0,
                  NULL, NULL,
                  adap_marshal_VOID__STRING,
                  G_TYPE_NONE,
                  1,
                  G_TYPE_STRING);
  g_signal_set_va_marshaller (signals[SIGNAL_DOCUMENT_FONT_NAME_CHANGED],
                              G_TYPE_FROM_CLASS (klass),
                              adap_marshal_VOID__STRINGv);

  signals[SIGNAL_MONOSPACE_FONT_NAME_CHANGED] =
    g_signal_new ("monospace-font-name-changed",
                  G_TYPE_FROM_CLASS (klass),
                  G_SIGNAL_RUN_FIRST,
                  0,
                  NULL, NULL,
                  adap_marshal_VOID__STRING,
                  G_TYPE_NONE,
                  1,
                  G_TYPE_STRING);
  g_signal_set_va_marshaller (signals[SIGNAL_MONOSPACE_FONT_NAME_CHANGED],
                              G_TYPE_FROM_CLASS (klass),
                              adap_marshal_VOID__STRINGv);

  signals[SIGNAL_THEME_NAME_CHANGED] =
    g_signal_new ("theme-name-changed",
                  G_TYPE_FROM_CLASS (klass),
                  G_SIGNAL_RUN_FIRST,
                  0,
                  NULL, NULL,
                  adap_marshal_VOID__STRING,
                  G_TYPE_NONE,
                  1,
                  G_TYPE_STRING);
  g_signal_set_va_marshaller (signals[SIGNAL_THEME_NAME_CHANGED],
                              G_TYPE_FROM_CLASS (klass),
                              adap_marshal_VOID__STRINGv);

  adap_accent_color_to_rgba (ADAP_ACCENT_COLOR_BLUE, &fallback_accent_rgba);
}

static void
adap_settings_impl_init (AdapSettingsImpl *self)
{
}

gboolean
adap_settings_impl_get_has_color_scheme (AdapSettingsImpl *self)
{
  AdapSettingsImplPrivate *priv = adap_settings_impl_get_instance_private (self);

  g_return_val_if_fail (ADAP_IS_SETTINGS_IMPL (self), FALSE);

  return priv->has_color_scheme;
}

gboolean
adap_settings_impl_get_has_high_contrast (AdapSettingsImpl *self)
{
  AdapSettingsImplPrivate *priv = adap_settings_impl_get_instance_private (self);

  g_return_val_if_fail (ADAP_IS_SETTINGS_IMPL (self), FALSE);

  return priv->has_high_contrast;
}

gboolean
adap_settings_impl_get_has_accent_colors (AdapSettingsImpl *self)
{
  AdapSettingsImplPrivate *priv = adap_settings_impl_get_instance_private (self);

  g_return_val_if_fail (ADAP_IS_SETTINGS_IMPL (self), FALSE);

  return priv->has_accent_colors;
}

gboolean
adap_settings_impl_get_has_document_font_name (AdapSettingsImpl *self)
{
  AdapSettingsImplPrivate *priv = adap_settings_impl_get_instance_private (self);

  g_return_val_if_fail (ADAP_IS_SETTINGS_IMPL (self), FALSE);

  return priv->has_document_font_name;
}

gboolean
adap_settings_impl_get_has_monospace_font_name (AdapSettingsImpl *self)
{
  AdapSettingsImplPrivate *priv = adap_settings_impl_get_instance_private (self);

  g_return_val_if_fail (ADAP_IS_SETTINGS_IMPL (self), FALSE);

  return priv->has_monospace_font_name;
}

gboolean
adap_settings_impl_get_has_theme_name (AdapSettingsImpl *self)
{
  AdapSettingsImplPrivate *priv = adap_settings_impl_get_instance_private (self);

  g_return_val_if_fail (ADAP_IS_SETTINGS_IMPL (self), FALSE);

  return priv->has_theme_name;
}

void
adap_settings_impl_set_features (AdapSettingsImpl *self,
                                gboolean         has_color_scheme,
                                gboolean         has_high_contrast,
                                gboolean         has_accent_colors,
                                gboolean         has_document_font_name,
                                gboolean         has_monospace_font_name,
                                gboolean         has_theme_name)
{
  AdapSettingsImplPrivate *priv = adap_settings_impl_get_instance_private (self);

  g_return_if_fail (ADAP_IS_SETTINGS_IMPL (self));

  priv->has_color_scheme = !!has_color_scheme;
  priv->has_high_contrast = !!has_high_contrast;
  priv->has_accent_colors = !!has_accent_colors;
  priv->has_document_font_name = !!has_document_font_name;
  priv->has_monospace_font_name = !!has_monospace_font_name;
  priv->has_theme_name = !!has_theme_name;
}

AdapSystemColorScheme
adap_settings_impl_get_color_scheme (AdapSettingsImpl *self)
{
  AdapSettingsImplPrivate *priv = adap_settings_impl_get_instance_private (self);

  g_return_val_if_fail (ADAP_IS_SETTINGS_IMPL (self), ADAP_SYSTEM_COLOR_SCHEME_DEFAULT);

  return priv->color_scheme;
}

void
adap_settings_impl_set_color_scheme (AdapSettingsImpl      *self,
                                    AdapSystemColorScheme  color_scheme)
{
  AdapSettingsImplPrivate *priv = adap_settings_impl_get_instance_private (self);

  g_return_if_fail (ADAP_IS_SETTINGS_IMPL (self));

  if (priv->color_scheme == color_scheme)
    return;

  priv->color_scheme = color_scheme;

  if (priv->has_color_scheme)
    g_signal_emit (G_OBJECT (self), signals[SIGNAL_COLOR_SCHEME_CHANGED], 0, color_scheme);
}

gboolean
adap_settings_impl_get_high_contrast (AdapSettingsImpl *self)
{
  AdapSettingsImplPrivate *priv = adap_settings_impl_get_instance_private (self);

  g_return_val_if_fail (ADAP_IS_SETTINGS_IMPL (self), FALSE);

  return priv->high_contrast;
}

void
adap_settings_impl_set_high_contrast (AdapSettingsImpl *self,
                                     gboolean         high_contrast)
{
  AdapSettingsImplPrivate *priv = adap_settings_impl_get_instance_private (self);

  g_return_if_fail (ADAP_IS_SETTINGS_IMPL (self));

  high_contrast = !!high_contrast;

  if (priv->high_contrast == high_contrast)
    return;

  priv->high_contrast = high_contrast;

  if (priv->has_high_contrast)
    g_signal_emit (G_OBJECT (self), signals[SIGNAL_HIGH_CONTRAST_CHANGED], 0, high_contrast);
}

GdkRGBA
adap_settings_impl_get_accent_color (AdapSettingsImpl *self)
{
  g_return_val_if_fail (ADAP_IS_SETTINGS_IMPL (self), fallback_accent_rgba);

  AdapSettingsImplPrivate *priv  = adap_settings_impl_get_instance_private (self);

  return priv->accent_color;
}

void
adap_settings_impl_set_accent_color (AdapSettingsImpl *self,
                                    GdkRGBA          accent_rgba)
{
  AdapSettingsImplPrivate *priv = adap_settings_impl_get_instance_private (self);

  g_return_if_fail (ADAP_IS_SETTINGS_IMPL (self));

  if (gdk_rgba_equal (&priv->accent_color, &accent_rgba))
    return;

  priv->accent_color = accent_rgba;
  priv->accent_color.alpha = 1.0;

  if (priv->has_accent_colors)
    g_signal_emit (G_OBJECT (self), signals[SIGNAL_ACCENT_COLOR_CHANGED], 0, &priv->accent_color);
}

const char *
adap_settings_impl_get_document_font_name (AdapSettingsImpl *self)
{
  AdapSettingsImplPrivate *priv  = adap_settings_impl_get_instance_private (self);

  g_return_val_if_fail (ADAP_IS_SETTINGS_IMPL (self), NULL);

  return priv->document_font_name;
}

void
adap_settings_impl_set_document_font_name (AdapSettingsImpl *self,
                                          const char      *font_name)
{
  AdapSettingsImplPrivate *priv = adap_settings_impl_get_instance_private (self);

  g_return_if_fail (ADAP_IS_SETTINGS_IMPL (self));

  if (!g_set_str (&priv->document_font_name, font_name))
    return;

  if (priv->has_document_font_name)
    g_signal_emit (G_OBJECT (self), signals[SIGNAL_DOCUMENT_FONT_NAME_CHANGED], 0, font_name);
}

const char *
adap_settings_impl_get_monospace_font_name (AdapSettingsImpl *self)
{
  AdapSettingsImplPrivate *priv  = adap_settings_impl_get_instance_private (self);

  g_return_val_if_fail (ADAP_IS_SETTINGS_IMPL (self), NULL);

  return priv->monospace_font_name;
}

void
adap_settings_impl_set_monospace_font_name (AdapSettingsImpl *self,
                                           const char      *font_name)
{
  AdapSettingsImplPrivate *priv = adap_settings_impl_get_instance_private (self);

  g_return_if_fail (ADAP_IS_SETTINGS_IMPL (self));

  if (!g_set_str (&priv->monospace_font_name, font_name))
    return;

  if (priv->has_monospace_font_name)
    g_signal_emit (G_OBJECT (self), signals[SIGNAL_MONOSPACE_FONT_NAME_CHANGED], 0, font_name);
}

const gchar *
adap_settings_impl_get_theme_name (AdapSettingsImpl *self)
{
  AdapSettingsImplPrivate *priv = adap_settings_impl_get_instance_private (self);

  g_return_val_if_fail (ADAP_IS_SETTINGS_IMPL (self), NULL);

  return priv->theme_name;
}

void
adap_settings_impl_set_theme_name (AdapSettingsImpl *self,
                                  const gchar     *theme_name)
{
  AdapSettingsImplPrivate *priv = adap_settings_impl_get_instance_private (self);

  g_return_if_fail (ADAP_IS_SETTINGS_IMPL (self));

  if (g_strcmp0 (theme_name, priv->theme_name) == 0)
    return;

  g_free (priv->theme_name);
  priv->theme_name = g_strdup (theme_name);

  if (priv->has_theme_name)
    g_signal_emit (G_OBJECT (self), signals[SIGNAL_THEME_NAME_CHANGED], 0, theme_name);
}

gboolean
adap_get_disable_portal (void)
{
  const char *disable_portal = g_getenv ("ADAP_DISABLE_PORTAL");

  return disable_portal && disable_portal[0] == '1';
}
