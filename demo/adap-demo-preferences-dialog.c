#include "adap-demo-preferences-dialog.h"

struct _AdapDemoPreferencesDialog
{
  AdapPreferencesDialog parent_instance;

  AdapNavigationPage *subpage1;
  AdapNavigationPage *subpage2;
};

G_DEFINE_FINAL_TYPE (AdapDemoPreferencesDialog, adap_demo_preferences_dialog, ADAP_TYPE_PREFERENCES_DIALOG)

static void
subpage1_activated_cb (AdapDemoPreferencesDialog *self)
{
  adap_preferences_dialog_push_subpage (ADAP_PREFERENCES_DIALOG (self), self->subpage1);
}

static void
subpage2_activated_cb (AdapDemoPreferencesDialog *self)
{
  adap_preferences_dialog_push_subpage (ADAP_PREFERENCES_DIALOG (self), self->subpage2);
}

static void
toast_show_cb (AdapPreferencesDialog *self)
{
  adap_preferences_dialog_add_toast (self, adap_toast_new ("Example Toast"));
}

static void
adap_demo_preferences_dialog_class_init (AdapDemoPreferencesDialogClass *klass)
{
  GtkWidgetClass *widget_class = GTK_WIDGET_CLASS (klass);

  gtk_widget_class_set_template_from_resource (widget_class, "/org/gnome/Adapta1/Demo/ui/adap-demo-preferences-dialog.ui");

  gtk_widget_class_bind_template_child (widget_class, AdapDemoPreferencesDialog, subpage1);
  gtk_widget_class_bind_template_child (widget_class, AdapDemoPreferencesDialog, subpage2);

  gtk_widget_class_bind_template_callback (widget_class, subpage1_activated_cb);
  gtk_widget_class_bind_template_callback (widget_class, subpage2_activated_cb);

  gtk_widget_class_install_action (widget_class, "toast.show", NULL, (GtkWidgetActionActivateFunc) toast_show_cb);
}

static void
adap_demo_preferences_dialog_init (AdapDemoPreferencesDialog *self)
{
  gtk_widget_init_template (GTK_WIDGET (self));
}

AdapDialog *
adap_demo_preferences_dialog_new (void)
{
  return g_object_new (ADAP_TYPE_DEMO_PREFERENCES_DIALOG, NULL);
}
