#include "adap-demo-page-multi-layout.h"

#include <glib/gi18n.h>

#include "adap-multi-layout-demo-dialog.h"

struct _AdapDemoPageMultiLayout
{
  AdapBin parent_instance;
};

G_DEFINE_FINAL_TYPE (AdapDemoPageMultiLayout, adap_demo_page_multi_layout, ADAP_TYPE_BIN)

static void
demo_run_cb (GtkWidget *sender)
{
  adap_dialog_present (adap_multi_layout_demo_dialog_new (), sender);
}

static void
adap_demo_page_multi_layout_class_init (AdapDemoPageMultiLayoutClass *klass)
{
  GtkWidgetClass *widget_class = GTK_WIDGET_CLASS (klass);

  gtk_widget_class_set_template_from_resource (widget_class, "/org/gnome/Adapta1/Demo/ui/pages/multi-layout/adap-demo-page-multi-layout.ui");

  gtk_widget_class_install_action (widget_class, "demo.run", NULL, (GtkWidgetActionActivateFunc) demo_run_cb);
}

static void
adap_demo_page_multi_layout_init (AdapDemoPageMultiLayout *self)
{
  gtk_widget_init_template (GTK_WIDGET (self));
}
