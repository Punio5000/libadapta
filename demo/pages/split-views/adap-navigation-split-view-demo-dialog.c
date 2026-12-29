#include "adap-navigation-split-view-demo-dialog.h"

struct _AdapNavigationSplitViewDemoDialog
{
  AdapDialog parent_instance;
};

G_DEFINE_FINAL_TYPE (AdapNavigationSplitViewDemoDialog, adap_navigation_split_view_demo_dialog, ADAP_TYPE_DIALOG)

static void
adap_navigation_split_view_demo_dialog_class_init (AdapNavigationSplitViewDemoDialogClass *klass)
{
  GtkWidgetClass *widget_class = GTK_WIDGET_CLASS (klass);

  gtk_widget_class_set_template_from_resource (widget_class, "/org/gnome/Adapta1/Demo/ui/pages/split-views/adap-navigation-split-view-demo-dialog.ui");
}

static void
adap_navigation_split_view_demo_dialog_init (AdapNavigationSplitViewDemoDialog *self)
{
  gtk_widget_init_template (GTK_WIDGET (self));
}

AdapDialog *
adap_navigation_split_view_demo_dialog_new (void)
{
  return g_object_new (ADAP_TYPE_NAVIGATION_SPLIT_VIEW_DEMO_DIALOG, NULL);
}
