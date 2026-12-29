/*
 * Copyright (C) 2025 GNOME Foundation Inc.
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * Author: Alice Mikhaylenko <alicem@gnome.org>
 */

#include <adapta.h>

static void
increment (int *data)
{
  (*data)++;
}

static void
test_adap_shortcut_label_accelerator (void)
{
  AdapShortcutLabel *label = g_object_ref_sink (ADAP_SHORTCUT_LABEL (adap_shortcut_label_new ("<Control>C")));
  char *accel;
  int notified = 0;

  g_assert_nonnull (label);

  g_signal_connect_swapped (label, "notify::accelerator", G_CALLBACK (increment), &notified);

  g_object_get (label, "accelerator", &accel, NULL);
  g_assert_cmpstr (accel, ==, "<Control>C");
  g_assert_cmpint (notified, ==, 0);

  adap_shortcut_label_set_accelerator (label, "<Control>X");
  g_assert_cmpstr (adap_shortcut_label_get_accelerator (label), ==, "<Control>X");
  g_assert_cmpint (notified, ==, 1);

  g_object_set (label, "accelerator", "<Control>C", NULL);
  g_assert_cmpstr (adap_shortcut_label_get_accelerator (label), ==, "<Control>C");
  g_assert_cmpint (notified, ==, 2);

  g_free (accel);
  g_assert_finalize_object (label);
}

static void
test_adap_shortcut_label_disabled_text (void)
{
  AdapShortcutLabel *label = g_object_ref_sink (ADAP_SHORTCUT_LABEL (adap_shortcut_label_new ("<Control>C")));
  char *accel;
  int notified = 0;

  g_assert_nonnull (label);

  g_signal_connect_swapped (label, "notify::disabled-text", G_CALLBACK (increment), &notified);

  g_object_get (label, "disabled-text", &accel, NULL);
  g_assert_cmpstr (accel, ==, "");
  g_assert_cmpint (notified, ==, 0);

  adap_shortcut_label_set_disabled_text (label, "No Shortcut");
  g_assert_cmpstr (adap_shortcut_label_get_disabled_text (label), ==, "No Shortcut");
  g_assert_cmpint (notified, ==, 1);

  g_object_set (label, "disabled-text", "Disabled", NULL);
  g_assert_cmpstr (adap_shortcut_label_get_disabled_text (label), ==, "Disabled");
  g_assert_cmpint (notified, ==, 2);

  g_free (accel);
  g_assert_finalize_object (label);
}

int
main (int   argc,
      char *argv[])
{
  gtk_test_init (&argc, &argv, NULL);
  adap_init ();

  g_test_add_func("/Adapta/ShortcutLabel/accelerator", test_adap_shortcut_label_accelerator);
  g_test_add_func("/Adapta/ShortcutLabel/disabled_text", test_adap_shortcut_label_disabled_text);

  return g_test_run();
}
