#include <adapta.h>

static void
activate_cb (GtkApplication *app)
{
  GtkWidget *window = adap_application_window_new (app);
  GtkWidget *toolbar_view = adap_toolbar_view_new ();
  GtkWidget *header_bar = adap_header_bar_new ();
  GtkWidget *label = gtk_label_new ("Hello World");

  adap_toolbar_view_add_top_bar (ADAP_TOOLBAR_VIEW (toolbar_view), header_bar);
  adap_toolbar_view_set_content (ADAP_TOOLBAR_VIEW (toolbar_view), label);

  gtk_window_set_title (GTK_WINDOW (window), "Hello");
  adap_application_window_set_content (ADAP_APPLICATION_WINDOW (window), toolbar_view);
  gtk_window_present (GTK_WINDOW (window));
}

int
main (int   argc,
      char *argv[])
{
  g_autoptr (AdapApplication) app = NULL;

  app = adap_application_new ("org.example.Hello", G_APPLICATION_DEFAULT_FLAGS);

  g_signal_connect (app, "activate", G_CALLBACK (activate_cb), NULL);

  return g_application_run (G_APPLICATION (app), argc, argv);
}
