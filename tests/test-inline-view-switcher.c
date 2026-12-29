/*
 * Copyright (C) 2023 Maximiliano Sandoval <msandova@gnome.org>
 * Copyright (C) 2024 GNOME Foundation Inc.
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 */

#include <adapta.h>

static void
increment (int *data)
{
  (*data)++;
}

static void
test_adap_inline_view_switcher_stack (void)
{
  AdapInlineViewSwitcher *switcher = g_object_ref_sink (ADAP_INLINE_VIEW_SWITCHER (adap_inline_view_switcher_new ()));
  AdapViewStack *stack = g_object_ref_sink (ADAP_VIEW_STACK (adap_view_stack_new ()));
  int notified = 0;

  g_assert_nonnull (switcher);

  g_signal_connect_swapped (switcher, "notify::stack", G_CALLBACK (increment), &notified);

  adap_view_stack_add_titled (stack, adap_bin_new (), "first", "First");
  adap_view_stack_add_titled (stack, adap_bin_new (), "second", "Second");
  adap_view_stack_add_titled (stack, adap_bin_new (), "third", "Third");

  adap_view_stack_set_visible_child_name (stack, "first");

  adap_inline_view_switcher_set_stack (switcher, NULL);
  g_assert_null (adap_inline_view_switcher_get_stack (switcher));
  g_assert_cmpint (notified, ==, 0);

  g_object_set (switcher, "stack", stack, NULL);
  g_assert_true (adap_inline_view_switcher_get_stack (switcher) == stack);
  g_assert_cmpint (notified, ==, 1);

  g_object_set (switcher, "stack", NULL, NULL);
  g_assert_null (adap_inline_view_switcher_get_stack (switcher));
  g_assert_cmpint (notified, ==, 2);

  adap_inline_view_switcher_set_stack (switcher, stack);
  g_assert_true (adap_inline_view_switcher_get_stack (switcher) == stack);
  g_assert_cmpint (notified, ==, 3);

  g_assert_finalize_object (switcher);
  g_assert_finalize_object (stack);
}

static void
test_adap_inline_view_switcher_display_mode (void)
{
  AdapInlineViewSwitcher *switcher = g_object_ref_sink (ADAP_INLINE_VIEW_SWITCHER (adap_inline_view_switcher_new ()));
  AdapInlineViewSwitcherDisplayMode mode;
  int notified = 0;

  g_assert_nonnull (switcher);

  g_signal_connect_swapped (switcher, "notify::display-mode", G_CALLBACK (increment), &notified);

  g_object_get (switcher, "display-mode", &mode, NULL);
  g_assert_cmpint (mode, ==, ADAP_INLINE_VIEW_SWITCHER_LABELS);

  adap_inline_view_switcher_set_display_mode (switcher, ADAP_INLINE_VIEW_SWITCHER_LABELS);
  g_assert_cmpint (adap_inline_view_switcher_get_display_mode (switcher), ==, ADAP_INLINE_VIEW_SWITCHER_LABELS);
  g_assert_cmpint (notified, ==, 0);

  g_object_set (switcher, "display-mode", ADAP_INLINE_VIEW_SWITCHER_ICONS, NULL);
  g_assert_cmpint (adap_inline_view_switcher_get_display_mode (switcher), ==, ADAP_INLINE_VIEW_SWITCHER_ICONS);
  g_assert_cmpint (notified, ==, 1);

  adap_inline_view_switcher_set_display_mode (switcher, ADAP_INLINE_VIEW_SWITCHER_BOTH);
  g_object_get (switcher, "display-mode", &mode, NULL);
  g_assert_cmpint (mode, ==, ADAP_INLINE_VIEW_SWITCHER_BOTH);
  g_assert_cmpint (notified, ==, 2);

  g_assert_finalize_object (switcher);
}

static void
test_adap_inline_view_switcher_homogeneous (void)
{
  AdapInlineViewSwitcher *switcher = g_object_ref_sink (ADAP_INLINE_VIEW_SWITCHER (adap_inline_view_switcher_new ()));
  gboolean homogeneous;
  int notified = 0;

  g_assert_nonnull (switcher);

  g_signal_connect_swapped (switcher, "notify::homogeneous", G_CALLBACK (increment), &notified);

  g_object_get (switcher, "homogeneous", &homogeneous, NULL);
  g_assert_false (homogeneous);

  adap_inline_view_switcher_set_homogeneous (switcher, FALSE);
  g_assert_false (adap_inline_view_switcher_get_homogeneous (switcher));
  g_assert_cmpint (notified, ==, 0);

  g_object_set (switcher, "homogeneous", TRUE, NULL);
  g_assert_true (adap_inline_view_switcher_get_homogeneous (switcher));
  g_assert_cmpint (notified, ==, 1);

  adap_inline_view_switcher_set_homogeneous (switcher, FALSE);
  g_object_get (switcher, "homogeneous", &homogeneous, NULL);
  g_assert_false (homogeneous);
  g_assert_cmpint (notified, ==, 2);

  g_assert_finalize_object (switcher);
}

static void
test_adap_inline_view_switcher_can_shrink (void)
{
  AdapInlineViewSwitcher *switcher = g_object_ref_sink (ADAP_INLINE_VIEW_SWITCHER (adap_inline_view_switcher_new ()));
  gboolean can_shrink;
  int notified = 0;

  g_assert_nonnull (switcher);

  g_signal_connect_swapped (switcher, "notify::can-shrink", G_CALLBACK (increment), &notified);

  g_object_get (switcher, "can-shrink", &can_shrink, NULL);
  g_assert_true (can_shrink);

  adap_inline_view_switcher_set_can_shrink (switcher, TRUE);
  g_assert_true (adap_inline_view_switcher_get_can_shrink (switcher));
  g_assert_cmpint (notified, ==, 0);

  g_object_set (switcher, "can-shrink", FALSE, NULL);
  g_assert_false (adap_inline_view_switcher_get_can_shrink (switcher));
  g_assert_cmpint (notified, ==, 1);

  adap_inline_view_switcher_set_can_shrink (switcher, TRUE);
  g_object_get (switcher, "can-shrink", &can_shrink, NULL);
  g_assert_true (can_shrink);
  g_assert_cmpint (notified, ==, 2);

  g_assert_finalize_object (switcher);
}

int
main (int   argc,
      char *argv[])
{
  gtk_test_init (&argc, &argv, NULL);
  adap_init ();

  g_test_add_func ("/Adapta/InlineViewSwitcher/stack", test_adap_inline_view_switcher_stack);
  g_test_add_func ("/Adapta/InlineViewSwitcher/display_mode", test_adap_inline_view_switcher_display_mode);
  g_test_add_func ("/Adapta/InlineViewSwitcher/homogeneous", test_adap_inline_view_switcher_homogeneous);
  g_test_add_func ("/Adapta/InlineViewSwitcher/can_shrink", test_adap_inline_view_switcher_can_shrink);

  return g_test_run ();
}
