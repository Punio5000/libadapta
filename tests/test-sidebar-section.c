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
check_items (AdapSidebarSection *section,
             guint              n_items,
             ...)
{
  GListModel *items = adap_sidebar_section_get_items (section);
  va_list args;
  guint i;

  va_start (args, n_items);

  g_assert_cmpuint (g_list_model_get_n_items (items), ==, n_items);

  for (i = 0; i < n_items; i++) {
    AdapSidebarItem *item = g_list_model_get_item (items, i);
    const char *title = va_arg (args, const char *);

    g_assert_true (item == adap_sidebar_section_get_item (section, i));

    g_assert_cmpstr (adap_sidebar_item_get_title (item), ==, title);
    g_assert_cmpuint (adap_sidebar_item_get_section_index (item), ==, i);
    g_assert_true (adap_sidebar_item_get_section (item) == section);

    g_object_unref (item);
  }

  va_end (args);

  g_object_unref (items);
}

static void
test_adap_sidebar_section_title (void)
{
  AdapSidebarSection *section = adap_sidebar_section_new ();
  char *title;
  int notified = 0;

  g_assert_nonnull (section);

  g_signal_connect_swapped (section, "notify::title", G_CALLBACK (increment), &notified);

  g_object_get (section, "title", &title, NULL);
  g_assert_cmpstr (title, ==, "");
  g_assert_cmpint (notified, ==, 0);

  adap_sidebar_section_set_title (section, "Some title");
  g_assert_cmpstr (adap_sidebar_section_get_title (section), ==, "Some title");
  g_assert_cmpint (notified, ==, 1);

  g_object_set (section, "title", "Some other title", NULL);
  g_assert_cmpstr (adap_sidebar_section_get_title (section), ==, "Some other title");
  g_assert_cmpint (notified, ==, 2);

  g_free (title);
  g_assert_finalize_object (section);
}

static void
test_adap_sidebar_section_suffix (void)
{
  AdapSidebarSection *section = adap_sidebar_section_new ();
  GtkWidget *suffix;
  int notified = 0;

  g_assert_nonnull (section);

  g_signal_connect_swapped (section, "notify::suffix", G_CALLBACK (increment), &notified);

  g_object_get (section, "suffix", &suffix, NULL);
  g_assert_null (suffix);
  g_assert_cmpint (notified, ==, 0);

  suffix = g_object_ref_sink (gtk_switch_new ());
  adap_sidebar_section_set_suffix (section, suffix);
  g_assert_true (adap_sidebar_section_get_suffix (section) == suffix);
  g_assert_cmpint (notified, ==, 1);

  g_object_set (section, "suffix", NULL, NULL);
  g_assert_null (adap_sidebar_section_get_suffix (section));
  g_assert_cmpint (notified, ==, 2);

  g_assert_finalize_object (suffix);
  g_assert_finalize_object (section);
}

static void
test_adap_sidebar_section_menu_model (void)
{
  AdapSidebarSection *section = adap_sidebar_section_new ();
  GMenuModel *model;
  GMenuModel *model1 = G_MENU_MODEL (g_menu_new ());
  GMenuModel *model2 = G_MENU_MODEL (g_menu_new ());
  int notified = 0;

  g_assert_nonnull (section);

  g_signal_connect_swapped (section, "notify::menu-model", G_CALLBACK (increment), &notified);

  g_object_get (section, "menu-model", &model, NULL);
  g_assert_null (model);
  g_assert_cmpint (notified, ==, 0);

  adap_sidebar_section_set_menu_model (section, model1);
  g_assert_true (adap_sidebar_section_get_menu_model (section) == model1);
  g_assert_cmpint (notified, ==, 1);

  g_object_set (section, "menu-model", model2, NULL);
  g_assert_true (adap_sidebar_section_get_menu_model (section) == model2);
  g_assert_cmpint (notified, ==, 2);

  g_assert_finalize_object (section);
  g_assert_finalize_object (model1);
  g_assert_finalize_object (model2);
}

static void
test_adap_sidebar_section_add_remove (void)
{
  AdapSidebar *sidebar = ADAP_SIDEBAR (g_object_ref_sink (adap_sidebar_new ()));
  AdapSidebarSection *section = adap_sidebar_section_new ();
  AdapSidebarItem *item1 = adap_sidebar_item_new ("Item 1");
  AdapSidebarItem *item2 = adap_sidebar_item_new ("Item 2");
  AdapSidebarItem *item3 = adap_sidebar_item_new ("Item 3");

  g_assert_nonnull (section);
  g_assert_nonnull (item1);
  g_assert_nonnull (item2);
  g_assert_nonnull (item3);

  adap_sidebar_append (sidebar, g_object_ref (section));

  check_items (section, 0);

  adap_sidebar_section_append (section, g_object_ref (item1));
  check_items (section, 1, "Item 1");
  adap_sidebar_section_append (section, g_object_ref (item2));
  check_items (section, 2, "Item 1", "Item 2");
  adap_sidebar_section_append (section, g_object_ref (item3));
  check_items (section, 3, "Item 1", "Item 2", "Item 3");

  adap_sidebar_section_remove_all (section);
  check_items (section, 0);

  adap_sidebar_section_prepend (section, g_object_ref (item1));
  check_items (section, 1, "Item 1");
  adap_sidebar_section_prepend (section, g_object_ref (item2));
  check_items (section, 2, "Item 2", "Item 1");
  adap_sidebar_section_prepend (section, g_object_ref (item3));
  check_items (section, 3, "Item 3", "Item 2", "Item 1");

  adap_sidebar_section_remove (section, item2);
  check_items (section, 2, "Item 3", "Item 1");

  adap_sidebar_section_remove_all (section);
  check_items (section, 0);

  adap_sidebar_section_insert (section, g_object_ref (item1), 1);
  check_items (section, 1, "Item 1");
  adap_sidebar_section_insert (section, g_object_ref (item2), 1);
  check_items (section, 2, "Item 1", "Item 2");
  adap_sidebar_section_insert (section, g_object_ref (item3), 1);
  check_items (section, 3, "Item 1", "Item 3", "Item 2");

  adap_sidebar_section_remove_all (section);
  check_items (section, 0);

  adap_sidebar_section_insert (section, g_object_ref (item1), -1);
  check_items (section, 1, "Item 1");
  adap_sidebar_section_insert (section, g_object_ref (item2), -1);
  check_items (section, 2, "Item 1", "Item 2");
  adap_sidebar_section_insert (section, g_object_ref (item3), -1);
  check_items (section, 3, "Item 1", "Item 2", "Item 3");

  g_assert_finalize_object (sidebar);
  g_assert_finalize_object (section);
  g_assert_finalize_object (item1);
  g_assert_finalize_object (item2);
  g_assert_finalize_object (item3);
}

static AdapSidebarItem *
create_item (gpointer item,
             gpointer user_data)
{
  const char *title = gtk_string_object_get_string (GTK_STRING_OBJECT (item));

  return adap_sidebar_item_new (title);
}

static void
test_adap_sidebar_section_bind_model (void)
{
  AdapSidebar *sidebar = ADAP_SIDEBAR (g_object_ref_sink (adap_sidebar_new ()));
  AdapSidebarSection *section = adap_sidebar_section_new ();
  GtkStringList *list = gtk_string_list_new (NULL);

  g_assert_nonnull (section);
  g_assert_nonnull (list);

  gtk_string_list_append (list, "Item 1");
  gtk_string_list_append (list, "Item 2");
  gtk_string_list_append (list, "Item 3");

  adap_sidebar_append (sidebar, g_object_ref (section));

  adap_sidebar_section_append (section, adap_sidebar_item_new ("Item"));
  check_items (section, 1, "Item");

  adap_sidebar_section_bind_model (section, G_LIST_MODEL (list),
                                  create_item, NULL, NULL);
  check_items (section, 3, "Item 1", "Item 2", "Item 3");

  gtk_string_list_append (list, "Item 4");
  check_items (section, 4, "Item 1", "Item 2", "Item 3", "Item 4");

  gtk_string_list_remove (list, 2);
  check_items (section, 3, "Item 1", "Item 2", "Item 4");

  gtk_string_list_splice (list, 1, 2, NULL);
  check_items (section, 1, "Item 1");

  adap_sidebar_section_bind_model (section, NULL, NULL, NULL, NULL);
  check_items (section, 0);

  adap_sidebar_section_append (section, adap_sidebar_item_new ("Item"));
  check_items (section, 1, "Item");

  g_assert_finalize_object (sidebar);
  g_assert_finalize_object (section);
  g_assert_finalize_object (list);
}

static void
test_adap_sidebar_section_get_sidebar (void)
{
  AdapSidebarSection *section = adap_sidebar_section_new ();
  AdapSidebar *sidebar = g_object_ref_sink (ADAP_SIDEBAR (adap_sidebar_new ()));
  int notified = 0;

  g_assert_nonnull (section);
  g_assert_nonnull (sidebar);

  g_signal_connect_swapped (section, "notify::sidebar", G_CALLBACK (increment), &notified);

  g_assert_null (adap_sidebar_section_get_sidebar (section));
  g_assert_cmpint (notified, ==, 0);

  adap_sidebar_append (sidebar, g_object_ref (section));
  g_assert_true (adap_sidebar_section_get_sidebar (section) == sidebar);
  g_assert_cmpint (notified, ==, 1);

  adap_sidebar_remove (sidebar, section);
  g_assert_null (adap_sidebar_section_get_sidebar (section));
  g_assert_cmpint (notified, ==, 2);

  adap_sidebar_append (sidebar, g_object_ref (section));
  g_assert_true (adap_sidebar_section_get_sidebar (section) == sidebar);
  g_assert_cmpint (notified, ==, 3);

  adap_sidebar_remove_all (sidebar);
  g_assert_null (adap_sidebar_section_get_sidebar (section));
  g_assert_cmpint (notified, ==, 4);

  g_assert_finalize_object (sidebar);
  g_assert_finalize_object (section);
}

int
main (int   argc,
      char *argv[])
{
  gtk_test_init (&argc, &argv, NULL);
  adap_init ();

  g_test_add_func("/Adapta/SidebarSection/title", test_adap_sidebar_section_title);
  g_test_add_func("/Adapta/SidebarSection/suffix", test_adap_sidebar_section_suffix);
  g_test_add_func("/Adapta/SidebarSection/menu_model", test_adap_sidebar_section_menu_model);
  g_test_add_func("/Adapta/SidebarSection/add_remove", test_adap_sidebar_section_add_remove);
  g_test_add_func("/Adapta/SidebarSection/bind_model", test_adap_sidebar_section_bind_model);
  g_test_add_func("/Adapta/SidebarSection/get_sidebar", test_adap_sidebar_section_get_sidebar);

  return g_test_run();
}
