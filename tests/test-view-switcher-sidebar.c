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
test_adap_view_switcher_sidebar_stack (void)
{
  AdapViewSwitcherSidebar *sidebar = g_object_ref_sink (ADAP_VIEW_SWITCHER_SIDEBAR (adap_view_switcher_sidebar_new ()));
  AdapViewStack *stack = g_object_ref_sink (ADAP_VIEW_STACK (adap_view_stack_new ()));
  int notified = 0;

  g_assert_nonnull (sidebar);
  g_assert_nonnull (stack);

  g_signal_connect_swapped (sidebar, "notify::stack", G_CALLBACK (increment), &notified);

  g_assert_null (adap_view_switcher_sidebar_get_stack (sidebar));

  adap_view_switcher_sidebar_set_stack (sidebar, stack);
  g_assert (adap_view_switcher_sidebar_get_stack (sidebar) == stack);
  g_assert_cmpint (notified, ==, 1);

  g_object_set (sidebar, "stack", NULL, NULL);
  g_assert_null (adap_view_switcher_sidebar_get_stack (sidebar));
  g_assert_cmpint (notified, ==, 2);

  g_assert_finalize_object (sidebar);
  g_assert_finalize_object (stack);
}

static void
test_adap_view_switcher_sidebar_mode (void)
{
  AdapViewSwitcherSidebar *sidebar = g_object_ref_sink (ADAP_VIEW_SWITCHER_SIDEBAR (adap_view_switcher_sidebar_new ()));
  AdapSidebarMode mode;
  int notified = 0;

  g_assert_nonnull (sidebar);

  g_signal_connect_swapped (sidebar, "notify::mode", G_CALLBACK (increment), &notified);

  g_object_get (sidebar, "mode", &mode, NULL);
  g_assert_cmpint (mode, ==, ADAP_SIDEBAR_MODE_SIDEBAR);

  adap_view_switcher_sidebar_set_mode (sidebar, ADAP_SIDEBAR_MODE_PAGE);
  g_assert_cmpint (adap_view_switcher_sidebar_get_mode (sidebar), ==, ADAP_SIDEBAR_MODE_PAGE);
  g_assert_cmpint (notified, ==, 1);

  g_object_set (sidebar, "mode", ADAP_SIDEBAR_MODE_SIDEBAR, NULL);
  g_assert_cmpint (adap_view_switcher_sidebar_get_mode (sidebar), ==, ADAP_SIDEBAR_MODE_SIDEBAR);
  g_assert_cmpint (notified, ==, 2);

  g_assert_finalize_object (sidebar);
}

static void
test_adap_view_switcher_sidebar_filter (void)
{
  AdapViewSwitcherSidebar *sidebar = g_object_ref_sink (ADAP_VIEW_SWITCHER_SIDEBAR (adap_view_switcher_sidebar_new ()));
  GtkFilter *filter = NULL;
  int notified = 0;

  g_assert_nonnull (sidebar);

  g_signal_connect_swapped (sidebar, "notify::filter", G_CALLBACK (increment), &notified);

  g_object_get (sidebar, "filter", &filter, NULL);
  g_assert_null (filter);

  adap_view_switcher_sidebar_set_filter (sidebar, NULL);
  g_assert_cmpint (notified, ==, 0);

  filter = GTK_FILTER (gtk_bool_filter_new (NULL));
  adap_view_switcher_sidebar_set_filter (sidebar, filter);
  g_assert_true (adap_view_switcher_sidebar_get_filter (sidebar) == filter);
  g_assert_cmpint (notified, ==, 1);

  g_object_set (sidebar, "filter", NULL, NULL);
  g_assert_null (adap_view_switcher_sidebar_get_filter (sidebar));
  g_assert_cmpint (notified, ==, 2);

  g_assert_finalize_object (sidebar);
  g_assert_finalize_object (filter);
}

static void
test_adap_view_switcher_sidebar_placeholder (void)
{
  AdapViewSwitcherSidebar *sidebar = g_object_ref_sink (ADAP_VIEW_SWITCHER_SIDEBAR (adap_view_switcher_sidebar_new ()));
  GtkWidget *placeholder = NULL;
  int notified = 0;

  g_assert_nonnull (sidebar);

  g_signal_connect_swapped (sidebar, "notify::placeholder", G_CALLBACK (increment), &notified);

  g_object_get (sidebar, "placeholder", &placeholder, NULL);
  g_assert_null (placeholder);

  adap_view_switcher_sidebar_set_placeholder (sidebar, NULL);
  g_assert_cmpint (notified, ==, 0);

  placeholder = gtk_button_new ();
  adap_view_switcher_sidebar_set_placeholder (sidebar, placeholder);
  g_assert_true (adap_view_switcher_sidebar_get_placeholder (sidebar) == placeholder);
  g_assert_cmpint (notified, ==, 1);

  g_object_set (sidebar, "placeholder", NULL, NULL);
  g_assert_null (adap_view_switcher_sidebar_get_placeholder (sidebar));
  g_assert_cmpint (notified, ==, 2);

  g_assert_finalize_object (sidebar);
}

static void
test_adap_view_switcher_sidebar_prefix (void)
{
  AdapViewSwitcherSidebar *sidebar = g_object_ref_sink (ADAP_VIEW_SWITCHER_SIDEBAR (adap_view_switcher_sidebar_new ()));
  GtkWidget *prefix1 = g_object_ref_sink (gtk_button_new ());
  GtkWidget *prefix2 = g_object_ref_sink (gtk_button_new ());
  GtkWidget *prefix;
  int notified = 0;

  g_assert_nonnull (sidebar);

  g_signal_connect_swapped (sidebar, "notify::prefix", G_CALLBACK (increment), &notified);

  g_object_get (sidebar, "prefix", &prefix, NULL);
  g_assert_null (prefix);

  adap_view_switcher_sidebar_set_prefix (sidebar, NULL);
  g_assert_cmpint (notified, ==, 0);

  adap_view_switcher_sidebar_set_prefix (sidebar, prefix1);
  g_assert_true (adap_view_switcher_sidebar_get_prefix (sidebar) == prefix1);
  g_assert_cmpint (notified, ==, 1);

  adap_view_switcher_sidebar_set_mode (sidebar, ADAP_SIDEBAR_MODE_PAGE);

  g_object_set (sidebar, "prefix", NULL, NULL);
  g_assert_null (adap_view_switcher_sidebar_get_prefix (sidebar));
  g_assert_cmpint (notified, ==, 2);

  adap_view_switcher_sidebar_set_prefix (sidebar, prefix2);
  g_assert_true (adap_view_switcher_sidebar_get_prefix (sidebar) == prefix2);
  g_assert_cmpint (notified, ==, 3);

  adap_view_switcher_sidebar_set_mode (sidebar, ADAP_SIDEBAR_MODE_SIDEBAR);

  g_assert_finalize_object (sidebar);
  g_assert_finalize_object (prefix1);
  g_assert_finalize_object (prefix2);
}

static void
test_adap_view_switcher_sidebar_suffix (void)
{
  AdapViewSwitcherSidebar *sidebar = g_object_ref_sink (ADAP_VIEW_SWITCHER_SIDEBAR (adap_view_switcher_sidebar_new ()));
  GtkWidget *suffix1 = g_object_ref_sink (gtk_button_new ());
  GtkWidget *suffix2 = g_object_ref_sink (gtk_button_new ());
  GtkWidget *suffix;
  int notified = 0;

  g_assert_nonnull (sidebar);

  g_signal_connect_swapped (sidebar, "notify::suffix", G_CALLBACK (increment), &notified);

  g_object_get (sidebar, "suffix", &suffix, NULL);
  g_assert_null (suffix);

  adap_view_switcher_sidebar_set_suffix (sidebar, NULL);
  g_assert_cmpint (notified, ==, 0);

  adap_view_switcher_sidebar_set_suffix (sidebar, suffix1);
  g_assert_true (adap_view_switcher_sidebar_get_suffix (sidebar) == suffix1);
  g_assert_cmpint (notified, ==, 1);

  adap_view_switcher_sidebar_set_mode (sidebar, ADAP_SIDEBAR_MODE_PAGE);

  g_object_set (sidebar, "suffix", NULL, NULL);
  g_assert_null (adap_view_switcher_sidebar_get_suffix (sidebar));
  g_assert_cmpint (notified, ==, 2);

  adap_view_switcher_sidebar_set_suffix (sidebar, suffix2);
  g_assert_true (adap_view_switcher_sidebar_get_suffix (sidebar) == suffix2);
  g_assert_cmpint (notified, ==, 3);

  adap_view_switcher_sidebar_set_mode (sidebar, ADAP_SIDEBAR_MODE_SIDEBAR);

  g_assert_finalize_object (sidebar);
  g_assert_finalize_object (suffix1);
  g_assert_finalize_object (suffix2);
}

int
main (int   argc,
      char *argv[])
{
  gtk_test_init (&argc, &argv, NULL);
  adap_init ();

  g_test_add_func("/Adapta/ViewSwitcherSidebar/stack", test_adap_view_switcher_sidebar_stack);
  g_test_add_func("/Adapta/ViewSwitcherSidebar/mode", test_adap_view_switcher_sidebar_mode);
  g_test_add_func("/Adapta/ViewSwitcherSidebar/filter", test_adap_view_switcher_sidebar_filter);
  g_test_add_func("/Adapta/ViewSwitcherSidebar/placeholder", test_adap_view_switcher_sidebar_placeholder);
  g_test_add_func("/Adapta/ViewSwitcherSidebar/prefix", test_adap_view_switcher_sidebar_prefix);
  g_test_add_func("/Adapta/ViewSwitcherSidebar/suffix", test_adap_view_switcher_sidebar_suffix);

  return g_test_run();
}
