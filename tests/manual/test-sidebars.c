#include <adapta.h>
#include <glib/gi18n.h>

static void
add_item_cb (GtkStringList *list)
{
  guint n = g_list_model_get_n_items (G_LIST_MODEL (list));

  gtk_string_list_take (list, g_strdup_printf ("Item %u", n + 1));
}

static void
remove_item_cb (AdapSidebarItem *item)
{
  AdapSidebarSection *section = adap_sidebar_item_get_section (item);
  GtkStringList *list = g_object_get_data (G_OBJECT (section), "list");
  guint index = adap_sidebar_item_get_section_index (item);

  gtk_string_list_remove (list, index);
}

static AdapSidebarItem *
create_item_cb (gpointer object,
                gpointer user_data)
{
  GtkStringObject *obj = GTK_STRING_OBJECT (object);
  AdapSidebarItem *item = adap_sidebar_item_new (gtk_string_object_get_string (obj));
  GtkWidget *button = gtk_button_new_from_icon_name ("user-trash-symbolic");

  gtk_widget_set_valign (button, GTK_ALIGN_CENTER);
  gtk_widget_add_css_class (button, "flat");
  gtk_widget_add_css_class (button, "sidebar-button");

  g_signal_connect_swapped (button, "clicked", G_CALLBACK (remove_item_cb), item);

  adap_sidebar_item_set_suffix (item, button);

  return item;
}

static GtkWidget *
create_sidebar (void)
{
  AdapSidebar *sidebar = ADAP_SIDEBAR (adap_sidebar_new ());

  {
    AdapSidebarSection *section = adap_sidebar_section_new ();
    AdapSidebarItem *item;

    item = adap_sidebar_item_new ("Text Only");
    adap_sidebar_section_append (section, item);

    item = adap_sidebar_item_new ("Lorem ipsum dolor sit amet, consectetur adipiscing elit");
    adap_sidebar_section_append (section, item);

    item = adap_sidebar_item_new ("Tooltip");
    adap_sidebar_item_set_tooltip (item, "Lorem ipsum dolor sit amet, consectetur adipiscing elit");
    adap_sidebar_section_append (section, item);

    adap_sidebar_append (sidebar, section);
  }

  {
    AdapSidebarSection *section = adap_sidebar_section_new ();
    AdapSidebarItem *item;

    item = adap_sidebar_item_new ("Item 1");
    adap_sidebar_item_set_icon_name (item, "list-add-symbolic");
    adap_sidebar_section_append (section, item);

    item = adap_sidebar_item_new ("Item 2");
    adap_sidebar_item_set_icon_name (item, "list-add-symbolic");
    adap_sidebar_section_append (section, item);

    adap_sidebar_append (sidebar, section);
  }

  {
    AdapSidebarSection *section = adap_sidebar_section_new ();
    AdapSidebarItem *item;

    adap_sidebar_section_set_title (section, "Subtitles");

    item = adap_sidebar_item_new ("Short Subtitle");
    adap_sidebar_item_set_subtitle (item, "Subtitle 1");
    adap_sidebar_section_append (section, item);

    item = adap_sidebar_item_new ("Long Subtitle");
    adap_sidebar_item_set_subtitle (item, "Lorem ipsum dolor sit amet, consectetur adipiscing elit");
    adap_sidebar_item_set_icon_name (item, "list-add-symbolic");
    adap_sidebar_section_append (section, item);

    adap_sidebar_append (sidebar, section);
  }

  {
    AdapSidebarSection *section = adap_sidebar_section_new ();
    AdapSidebarItem *item;

    adap_sidebar_section_set_title (section, "Icons and Widgets");

    item = adap_sidebar_item_new ("Icon Name");
    adap_sidebar_item_set_icon_name (item, "list-add-symbolic");
    adap_sidebar_section_append (section, item);

    item = adap_sidebar_item_new ("Paintable");
    adap_sidebar_item_set_icon_paintable (item, GDK_PAINTABLE (adap_spinner_paintable_new (GTK_WIDGET (sidebar))));
    adap_sidebar_section_append (section, item);

    item = adap_sidebar_item_new ("Prefix");
    adap_sidebar_item_set_prefix (item, adap_spinner_new ());
    adap_sidebar_section_append (section, item);

    item = adap_sidebar_item_new ("Prefix and Icon");
    adap_sidebar_item_set_prefix (item, adap_spinner_new ());
    adap_sidebar_item_set_icon_name (item, "list-add-symbolic");
    adap_sidebar_section_append (section, item);

    item = adap_sidebar_item_new ("Suffix");
    adap_sidebar_item_set_icon_name (item, "list-add-symbolic");
    adap_sidebar_item_set_suffix (item, adap_spinner_new ());
    adap_sidebar_section_append (section, item);

    adap_sidebar_append (sidebar, section);
  }

  {
    AdapSidebarSection *section = adap_sidebar_section_new ();
    AdapSidebarItem *item;

    adap_sidebar_section_set_title (section, "State");

    item = adap_sidebar_item_new ("Disabled");
    adap_sidebar_item_set_icon_name (item, "list-add-symbolic");
    adap_sidebar_item_set_enabled (item, FALSE);
    adap_sidebar_section_append (section, item);

    item = adap_sidebar_item_new ("Hidden");
    adap_sidebar_item_set_icon_name (item, "list-add-symbolic");
    adap_sidebar_item_set_visible (item, FALSE);
    adap_sidebar_section_append (section, item);

    adap_sidebar_append (sidebar, section);
  }

  {
    AdapSidebarSection *section = adap_sidebar_section_new ();
    AdapSidebarItem *item;

    adap_sidebar_section_set_title (section, "Hidden");

    item = adap_sidebar_item_new ("Item 1");
    adap_sidebar_item_set_icon_name (item, "list-add-symbolic");
    adap_sidebar_item_set_visible (item, FALSE);
    adap_sidebar_section_append (section, item);

    item = adap_sidebar_item_new ("Item 2");
    adap_sidebar_item_set_icon_name (item, "list-add-symbolic");
    adap_sidebar_item_set_visible (item, FALSE);
    adap_sidebar_section_append (section, item);

    adap_sidebar_append (sidebar, section);
  }

  {
    AdapSidebarSection *section = adap_sidebar_section_new ();
    GtkWidget *button = gtk_button_new_from_icon_name ("list-add-symbolic");
    const char *items[4] = { "Item 1", "Item 2", "Item 3", NULL };
    GtkStringList *list = gtk_string_list_new (items);

    gtk_widget_add_css_class (button, "flat");
    g_signal_connect_swapped (button, "clicked", G_CALLBACK (add_item_cb), list);
    adap_sidebar_section_set_suffix (section, button);

    adap_sidebar_section_set_title (section, "Model");
    adap_sidebar_section_bind_model (section, G_LIST_MODEL (list), create_item_cb, NULL, NULL);

    g_object_set_data (G_OBJECT (section), "list", list);

    adap_sidebar_append (sidebar, section);
  }

  {
    GtkWidget *prefix, *suffix;

    prefix = adap_avatar_new (48, "Test", TRUE);

    suffix = gtk_button_new_with_label ("New");
    gtk_widget_set_halign (suffix, GTK_ALIGN_CENTER);
    gtk_widget_add_css_class (suffix, "pill");
    gtk_widget_add_css_class (suffix, "suggested-action");

    adap_sidebar_set_prefix (sidebar, prefix);
    adap_sidebar_set_suffix (sidebar, suffix);
  }

  return GTK_WIDGET (sidebar);
}

static void
sidebar_activated_cb (AdapSidebar        *sidebar,
                      guint              index,
                      AdapNavigationPage *page)
{
  AdapSidebarItem *item = adap_sidebar_get_item (sidebar, index);

  adap_navigation_page_set_title (page, adap_sidebar_item_get_title (item));
  gtk_widget_activate_action (GTK_WIDGET (sidebar), "navigation.push", "s", "content");
}

static void
close_cb (gboolean *done)
{
  *done = TRUE;
}

int
main (int   argc,
      char *argv[])
{
  GtkWidget *window, *split_view, *sidebar;
  GtkWidget *sidebar_toolbar_view, *content_toolbar_view;
  AdapNavigationPage *sidebar_page, *content_page;
  AdapSidebarItem *first_item;
  AdapBreakpoint *breakpoint;
  gboolean done = FALSE;

  adap_init ();

  sidebar = create_sidebar ();

  sidebar_toolbar_view = adap_toolbar_view_new ();
  adap_toolbar_view_add_top_bar (ADAP_TOOLBAR_VIEW (sidebar_toolbar_view),
                                adap_header_bar_new ());
  adap_toolbar_view_set_content (ADAP_TOOLBAR_VIEW (sidebar_toolbar_view), sidebar);
  sidebar_page = adap_navigation_page_new (sidebar_toolbar_view, "Sidebar");

  content_toolbar_view = adap_toolbar_view_new ();
  adap_toolbar_view_add_top_bar (ADAP_TOOLBAR_VIEW (content_toolbar_view),
                                adap_header_bar_new ());
  content_page = adap_navigation_page_new_with_tag (content_toolbar_view, "", "content");

  g_signal_connect (sidebar, "activated", G_CALLBACK (sidebar_activated_cb), content_page);

  first_item = adap_sidebar_get_item (ADAP_SIDEBAR (sidebar), 0);
  adap_navigation_page_set_title (content_page, adap_sidebar_item_get_title (first_item));

  split_view = adap_navigation_split_view_new ();
  adap_navigation_split_view_set_sidebar (ADAP_NAVIGATION_SPLIT_VIEW (split_view), sidebar_page);
  adap_navigation_split_view_set_content (ADAP_NAVIGATION_SPLIT_VIEW (split_view), content_page);

  breakpoint = adap_breakpoint_new (adap_breakpoint_condition_parse ("max-width: 400sp"));
  adap_breakpoint_add_setters (breakpoint,
                              G_OBJECT (split_view), "collapsed", TRUE,
                              G_OBJECT (sidebar), "mode", ADAP_SIDEBAR_MODE_PAGE,
                              NULL);

  window = adap_window_new ();
  g_signal_connect_swapped (window, "destroy", G_CALLBACK (close_cb), &done);
  gtk_window_set_title (GTK_WINDOW (window), "Navigation Sidebar");
  adap_window_set_content (ADAP_WINDOW (window), split_view);
  adap_window_add_breakpoint (ADAP_WINDOW (window), breakpoint);
  gtk_window_set_default_size (GTK_WINDOW (window), 800, 600);

  gtk_window_present (GTK_WINDOW (window));

  while (!done)
    g_main_context_iteration (NULL, TRUE);

  return 0;
}
