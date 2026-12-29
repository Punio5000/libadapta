#include "adap-navigation-view-demo-dialog.h"

struct _AdapNavigationViewDemoDialog
{
  AdapDialog parent_instance;
};

G_DEFINE_FINAL_TYPE (AdapNavigationViewDemoDialog, adap_navigation_view_demo_dialog, ADAP_TYPE_DIALOG)

static void
adap_navigation_view_demo_dialog_class_init (AdapNavigationViewDemoDialogClass *klass)
{
  GtkWidgetClass *widget_class = GTK_WIDGET_CLASS (klass);

  gtk_widget_class_set_template_from_resource (widget_class, "/org/gnome/Adapta1/Demo/ui/pages/navigation-view/adap-navigation-view-demo-dialog.ui");
}

static void
adap_navigation_view_demo_dialog_init (AdapNavigationViewDemoDialog *self)
{
  gtk_widget_init_template (GTK_WIDGET (self));
}

AdapDialog *
adap_navigation_view_demo_dialog_new (void)
{
  return g_object_new (ADAP_TYPE_NAVIGATION_VIEW_DEMO_DIALOG, NULL);
}
