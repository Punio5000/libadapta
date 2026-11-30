/*
 * Copyright (C) 2023-2024 GNOME Foundation Inc.
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * Author: Alice Mikhaylenko <alicem@gnome.org>
 */

#include <adapta.h>

static void
test_adap_button_row_start_icon_name (void)
{
  AdapButtonRow *row = g_object_ref_sink (ADAP_BUTTON_ROW (adap_button_row_new ()));
  g_assert_nonnull (row);

  g_assert_cmpstr (adap_button_row_get_start_icon_name (row), ==, "");

  adap_button_row_set_start_icon_name (row, "list-add-symbolic");
  g_assert_cmpstr (adap_button_row_get_start_icon_name (row), ==, "list-add-symbolic");

  g_assert_finalize_object (row);
}

static void
test_adap_button_row_end_icon_name (void)
{
  AdapButtonRow *row = g_object_ref_sink (ADAP_BUTTON_ROW (adap_button_row_new ()));
  g_assert_nonnull (row);

  g_assert_cmpstr (adap_button_row_get_end_icon_name (row), ==, "");

  adap_button_row_set_end_icon_name (row, "list-add-symbolic");
  g_assert_cmpstr (adap_button_row_get_end_icon_name (row), ==, "list-add-symbolic");

  g_assert_finalize_object (row);
}

int
main (int   argc,
      char *argv[])
{
  gtk_test_init (&argc, &argv, NULL);
  adap_init ();

  g_test_add_func("/Adapta/ButtonRow/start_icon_name", test_adap_button_row_start_icon_name);
  g_test_add_func("/Adapta/ButtonRow/end_icon_name", test_adap_button_row_end_icon_name);

  return g_test_run();
}
