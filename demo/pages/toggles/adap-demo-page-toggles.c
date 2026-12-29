#include "adap-demo-page-toggles.h"

#include <glib/gi18n.h>

struct _AdapDemoPageToggles
{
  AdapBin parent_instance;
};

G_DEFINE_FINAL_TYPE (AdapDemoPageToggles, adap_demo_page_toggles, ADAP_TYPE_BIN)

static void
adap_demo_page_toggles_class_init (AdapDemoPageTogglesClass *klass)
{
  GtkWidgetClass *widget_class = GTK_WIDGET_CLASS (klass);

  gtk_widget_class_set_template_from_resource (widget_class, "/org/gnome/Adapta1/Demo/ui/pages/toggles/adap-demo-page-toggles.ui");
}

static void
adap_demo_page_toggles_init (AdapDemoPageToggles *self)
{
  gtk_widget_init_template (GTK_WIDGET (self));
}
