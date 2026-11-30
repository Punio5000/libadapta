#include "adap-multi-layout-demo-dialog.h"

struct _AdapMultiLayoutDemoDialog
{
  AdapDialog parent_instance;
};

G_DEFINE_FINAL_TYPE (AdapMultiLayoutDemoDialog, adap_multi_layout_demo_dialog, ADAP_TYPE_DIALOG)

static void
adap_multi_layout_demo_dialog_class_init (AdapMultiLayoutDemoDialogClass *klass)
{
  GtkWidgetClass *widget_class = GTK_WIDGET_CLASS (klass);

  gtk_widget_class_set_template_from_resource (widget_class, "/org/gnome/Adapta1/Demo/ui/pages/multi-layout/adap-multi-layout-demo-dialog.ui");
}

static void
adap_multi_layout_demo_dialog_init (AdapMultiLayoutDemoDialog *self)
{
  gtk_widget_init_template (GTK_WIDGET (self));
}

AdapDialog *
adap_multi_layout_demo_dialog_new (void)
{
  return g_object_new (ADAP_TYPE_MULTI_LAYOUT_DEMO_DIALOG, NULL);
}
