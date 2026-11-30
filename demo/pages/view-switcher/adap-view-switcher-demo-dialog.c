#include "adap-view-switcher-demo-dialog.h"

struct _AdapViewSwitcherDemoDialog
{
  AdapDialog parent_instance;
};

G_DEFINE_FINAL_TYPE (AdapViewSwitcherDemoDialog, adap_view_switcher_demo_dialog, ADAP_TYPE_DIALOG)

static void
adap_view_switcher_demo_dialog_class_init (AdapViewSwitcherDemoDialogClass *klass)
{
  GtkWidgetClass *widget_class = GTK_WIDGET_CLASS (klass);

  gtk_widget_class_set_template_from_resource (widget_class, "/org/gnome/Adapta1/Demo/ui/pages/view-switcher/adap-view-switcher-demo-dialog.ui");
}

static void
adap_view_switcher_demo_dialog_init (AdapViewSwitcherDemoDialog *self)
{
  gtk_widget_init_template (GTK_WIDGET (self));
}

AdapDialog *
adap_view_switcher_demo_dialog_new (void)
{
  return g_object_new (ADAP_TYPE_VIEW_SWITCHER_DEMO_DIALOG, NULL);
}
