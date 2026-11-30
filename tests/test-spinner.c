/*
 * Copyright (C) 2024 Alice Mikhaylenko <alicem@gnome.org>
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 */

#include <adapta.h>

static void
test_adap_spinner_new (void)
{
  AdapSpinner *spinner = g_object_ref_sink (ADAP_SPINNER (adap_spinner_new ()));
  g_assert_nonnull (spinner);

  g_assert_finalize_object (spinner);
}

int
main (int   argc,
      char *argv[])
{
  gtk_test_init (&argc, &argv, NULL);
  adap_init ();

  g_test_add_func("/Adapta/Spinner/new", test_adap_spinner_new);

  return g_test_run();
}
