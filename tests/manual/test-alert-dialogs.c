#include <adapta.h>
#include <glib/gi18n.h>

static void
response_cb (AdapAlertDialog *dialog,
             const char     *response)
{
  g_message ("Response: %s", response);
}

static void
response_text_cb (AdapAlertDialog *dialog,
                  const char     *response)
{
  GtkWidget *entry = g_object_get_data (G_OBJECT (dialog), "entry");
  const char *text;

  g_assert (GTK_IS_EDITABLE (entry));

  text = gtk_editable_get_text (GTK_EDITABLE (entry));

  g_message ("Response: %s, text: %s", response, text);
}

static void
dialog_cb (AdapAlertDialog *dialog,
           GAsyncResult   *result,
           gpointer        user_data)
{
  const char *response = adap_alert_dialog_choose_finish (dialog, result);

  g_message ("Response: %s", response);
}

/* This dialog will always have horizontal buttons */
static void
simple_cb (GtkWidget *parent)
{
  AdapDialog *dialog =
    adap_alert_dialog_new (_("Replace File?"),
                          _("A file named “example.png” already exists. Do you want to replace it?"));

  adap_alert_dialog_add_responses (ADAP_ALERT_DIALOG (dialog),
                                  "cancel",  _("_Cancel"),
                                  "replace", _("_Replace"),
                                  NULL);

  adap_alert_dialog_set_response_appearance (ADAP_ALERT_DIALOG (dialog),
                                            "replace",
                                            ADAP_RESPONSE_DESTRUCTIVE);

  adap_alert_dialog_set_default_response (ADAP_ALERT_DIALOG (dialog), "cancel");
  adap_alert_dialog_set_close_response (ADAP_ALERT_DIALOG (dialog), "cancel");

  g_signal_connect (dialog, "response", G_CALLBACK (response_cb), NULL);

  adap_dialog_present (dialog, parent);
}

static void
narrow_cb (GtkWidget *parent)
{
  AdapDialog *dialog =
    adap_alert_dialog_new (_("Save Changes?"),
                          _("Open document contains unsaved changes. Changes which are not saved will be permanently lost."));

  adap_alert_dialog_add_responses (ADAP_ALERT_DIALOG (dialog),
                                  "cancel",  _("_Cancel"),
                                  "discard", _("_Discard"),
                                  "save",    _("_Save"),
                                  NULL);

  adap_alert_dialog_set_response_appearance (ADAP_ALERT_DIALOG (dialog),
                                            "discard",
                                            ADAP_RESPONSE_DESTRUCTIVE);
  adap_alert_dialog_set_response_appearance (ADAP_ALERT_DIALOG (dialog),
                                            "save",
                                            ADAP_RESPONSE_SUGGESTED);

  adap_alert_dialog_set_default_response (ADAP_ALERT_DIALOG (dialog), "save");
  adap_alert_dialog_set_close_response (ADAP_ALERT_DIALOG (dialog), "cancel");

  g_signal_connect (dialog, "response", G_CALLBACK (response_cb), NULL);

  adap_dialog_present (dialog, parent);
}

/* This dialog will always have vertical buttons */
static void
wide_cb (GtkWidget *parent)
{
  AdapDialog *dialog =
    adap_alert_dialog_new (_("Do you want to empty the wastebasket before you unmount?"),
                          _("In order to regain the free space on the volume the wastebasket must be emptied. All deleted items on the volume will be permanently lost."));

  adap_alert_dialog_add_responses (ADAP_ALERT_DIALOG (dialog),
                                  "ignore", _("Do _not Empty Wastebasket"),
                                  "cancel", _("_Cancel"),
                                  "empty",  _("_Empty Wastebasket"),
                                  NULL);

  adap_alert_dialog_set_response_appearance (ADAP_ALERT_DIALOG (dialog),
                                            "empty",
                                            ADAP_RESPONSE_DESTRUCTIVE);

  adap_alert_dialog_set_default_response (ADAP_ALERT_DIALOG (dialog), "cancel");
  adap_alert_dialog_set_close_response (ADAP_ALERT_DIALOG (dialog), "cancel");

  g_signal_connect (dialog, "response", G_CALLBACK (response_cb), NULL);

  adap_dialog_present (dialog, parent);
}

static void
entry_changed_cb (GtkEditable    *editable,
                  AdapAlertDialog *dialog)
{
  const char *text = gtk_editable_get_text (editable);

  if (text && *text) {
    adap_alert_dialog_set_response_enabled (dialog, "add", TRUE);
    gtk_widget_remove_css_class (GTK_WIDGET (editable), "error");
  } else {
    adap_alert_dialog_set_response_enabled (dialog, "add", FALSE);
    gtk_widget_add_css_class (GTK_WIDGET (editable), "error");
  }
}

static void
adaptive_cb (GtkWidget *parent)
{
  AdapDialog *dialog =
    adap_alert_dialog_new (_("Save Changes?"),
                          _("Open document contains unsaved changes. Changes which are not saved will be permanently lost."));
  GtkWidget *group;
  int i;

  adap_alert_dialog_add_responses (ADAP_ALERT_DIALOG (dialog),
                                  "cancel",  _("_Cancel"),
                                  "discard", _("_Discard All"),
                                  "save",    _("_Save"),
                                  NULL);

  adap_alert_dialog_set_response_appearance (ADAP_ALERT_DIALOG (dialog),
                                            "discard",
                                            ADAP_RESPONSE_DESTRUCTIVE);
  adap_alert_dialog_set_response_appearance (ADAP_ALERT_DIALOG (dialog),
                                            "save",
                                            ADAP_RESPONSE_SUGGESTED);

  adap_alert_dialog_set_default_response (ADAP_ALERT_DIALOG (dialog), "save");
  adap_alert_dialog_set_close_response (ADAP_ALERT_DIALOG (dialog), "cancel");

  group = adap_preferences_group_new ();

  for (i = 0; i < 3; i++) {
    GtkWidget *row = adap_action_row_new ();
    adap_preferences_row_set_title (ADAP_PREFERENCES_ROW (row), _("Row"));
    adap_preferences_group_add (ADAP_PREFERENCES_GROUP (group), row);
  }

  adap_alert_dialog_set_extra_child (ADAP_ALERT_DIALOG (dialog), group);
  adap_alert_dialog_set_prefer_wide_layout (ADAP_ALERT_DIALOG (dialog), TRUE);

  g_signal_connect (dialog, "response", G_CALLBACK (response_cb), NULL);

  adap_dialog_present (dialog, parent);
}

static void
entry_cb (GtkWidget *parent)
{
  AdapDialog *dialog;
  GtkWidget *group, *entry;

  dialog =
    adap_alert_dialog_new (_("Add New Profile"),
                          _("Enter name of the new profile"));

  adap_alert_dialog_add_responses (ADAP_ALERT_DIALOG (dialog),
                                  "cancel",  _("_Cancel"),
                                  "add", _("_Add"),
                                  NULL);

  adap_alert_dialog_set_response_appearance (ADAP_ALERT_DIALOG (dialog),
                                            "add",
                                            ADAP_RESPONSE_SUGGESTED);

  adap_alert_dialog_set_default_response (ADAP_ALERT_DIALOG (dialog), "add");
  adap_alert_dialog_set_close_response (ADAP_ALERT_DIALOG (dialog), "cancel");

  adap_alert_dialog_set_response_enabled (ADAP_ALERT_DIALOG (dialog), "add", FALSE);

  group = adap_preferences_group_new ();
  adap_alert_dialog_set_extra_child (ADAP_ALERT_DIALOG (dialog), group);

  entry = adap_entry_row_new ();
  adap_preferences_row_set_title (ADAP_PREFERENCES_ROW (entry), _("Name"));
  adap_entry_row_set_activates_default (ADAP_ENTRY_ROW (entry), TRUE);
  g_signal_connect (entry, "changed", G_CALLBACK (entry_changed_cb), dialog);
  adap_preferences_group_add (ADAP_PREFERENCES_GROUP (group), entry);

  g_object_set_data (G_OBJECT (dialog), "entry", entry);

  g_signal_connect (dialog, "response::add", G_CALLBACK (response_text_cb), NULL);
  g_signal_connect (dialog, "response::cancel", G_CALLBACK (response_cb), NULL);

  adap_dialog_present (dialog, parent);
}

static void
single_cb (GtkWidget *parent)
{
  AdapDialog *dialog =
    adap_alert_dialog_new (_("Something happened"),
                          _("Close this dialog to continue"));

  adap_alert_dialog_add_responses (ADAP_ALERT_DIALOG (dialog),
                                  "close",  _("_Close"),
                                  NULL);

  adap_alert_dialog_set_default_response (ADAP_ALERT_DIALOG (dialog), "close");
  adap_alert_dialog_set_close_response (ADAP_ALERT_DIALOG (dialog), "close");

  g_signal_connect (dialog, "response", G_CALLBACK (response_cb), NULL);

  adap_dialog_present (dialog, parent);
}

static void
async_cb (GtkWidget *parent)
{
  AdapDialog *dialog =
    adap_alert_dialog_new (_("Replace File?"),
                          _("A file named “example.png” already exists. Do you want to replace it?"));

  adap_alert_dialog_add_responses (ADAP_ALERT_DIALOG (dialog),
                                  "cancel",  _("_Cancel"),
                                  "replace", _("_Replace"),
                                  NULL);

  adap_alert_dialog_set_response_appearance (ADAP_ALERT_DIALOG (dialog),
                                            "replace",
                                            ADAP_RESPONSE_DESTRUCTIVE);

  adap_alert_dialog_set_default_response (ADAP_ALERT_DIALOG (dialog), "cancel");
  adap_alert_dialog_set_close_response (ADAP_ALERT_DIALOG (dialog), "cancel");

  adap_alert_dialog_choose (ADAP_ALERT_DIALOG (dialog), GTK_WIDGET (parent),
                            NULL, (GAsyncReadyCallback) dialog_cb, NULL);
}

static GtkWidget *
create_content (GtkWidget *parent)
{
  GtkWidget *view, *swindow, *box, *button;

  box = gtk_box_new (GTK_ORIENTATION_VERTICAL, 24);
  gtk_widget_set_margin_top (box, 48);
  gtk_widget_set_margin_bottom (box, 48);
  gtk_widget_set_margin_start (box, 48);
  gtk_widget_set_margin_end (box, 48);
  gtk_widget_set_halign (box, GTK_ALIGN_CENTER);
  gtk_widget_set_valign (box, GTK_ALIGN_CENTER);

  button = gtk_button_new_with_label ("Simple Dialog");
  gtk_widget_add_css_class (button, "pill");
  g_signal_connect_swapped (button, "clicked", G_CALLBACK (simple_cb), parent);
  gtk_box_append (GTK_BOX (box), button);

  button = gtk_button_new_with_label ("Narrow Dialog");
  gtk_widget_add_css_class (button, "pill");
  g_signal_connect_swapped (button, "clicked", G_CALLBACK (narrow_cb), parent);
  gtk_box_append (GTK_BOX (box), button);

  button = gtk_button_new_with_label ("Wide Dialog");
  gtk_widget_add_css_class (button, "pill");
  g_signal_connect_swapped (button, "clicked", G_CALLBACK (wide_cb), parent);
  gtk_box_append (GTK_BOX (box), button);

  button = gtk_button_new_with_label ("Adaptive Dialog");
  gtk_widget_add_css_class (button, "pill");
  g_signal_connect_swapped (button, "clicked", G_CALLBACK (adaptive_cb), parent);
  gtk_box_append (GTK_BOX (box), button);

  button = gtk_button_new_with_label ("Entry Dialog");
  gtk_widget_add_css_class (button, "pill");
  g_signal_connect_swapped (button, "clicked", G_CALLBACK (entry_cb), parent);
  gtk_box_append (GTK_BOX (box), button);

  button = gtk_button_new_with_label ("Single Button");
  gtk_widget_add_css_class (button, "pill");
  g_signal_connect_swapped (button, "clicked", G_CALLBACK (single_cb), parent);
  gtk_box_append (GTK_BOX (box), button);

  button = gtk_button_new_with_label ("Async Call");
  gtk_widget_add_css_class (button, "pill");
  g_signal_connect_swapped (button, "clicked", G_CALLBACK (async_cb), parent);
  gtk_box_append (GTK_BOX (box), button);

  swindow = gtk_scrolled_window_new ();
  gtk_scrolled_window_set_policy (GTK_SCROLLED_WINDOW (swindow),
                                  GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);
  gtk_scrolled_window_set_propagate_natural_height (GTK_SCROLLED_WINDOW (swindow),
                                                    TRUE);
  gtk_scrolled_window_set_child (GTK_SCROLLED_WINDOW (swindow), box);

  view = adap_toolbar_view_new ();
  adap_toolbar_view_add_top_bar (ADAP_TOOLBAR_VIEW (view), adap_header_bar_new ());
  adap_toolbar_view_set_content (ADAP_TOOLBAR_VIEW (view), swindow);

  return view;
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
  GtkWidget *window;
  gboolean done = FALSE;

  adap_init ();

  window = adap_window_new ();
  gtk_widget_set_size_request (window, 360, 294);
  g_signal_connect_swapped (window, "destroy", G_CALLBACK (close_cb), &done);
  gtk_window_set_title (GTK_WINDOW (window), "Alert Dialogs");
  adap_window_set_content (ADAP_WINDOW (window), create_content (window));
  gtk_window_present (GTK_WINDOW (window));

  while (!done)
    g_main_context_iteration (NULL, TRUE);

  return 0;
}
