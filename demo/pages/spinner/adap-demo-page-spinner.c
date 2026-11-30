#include "adap-demo-page-spinner.h"

struct _AdapDemoPageSpinner
{
  AdapBin parent_instance;
};

G_DEFINE_FINAL_TYPE (AdapDemoPageSpinner, adap_demo_page_spinner, ADAP_TYPE_BIN)

static void
adap_demo_page_spinner_class_init (AdapDemoPageSpinnerClass *klass)
{
  GtkWidgetClass *widget_class = GTK_WIDGET_CLASS (klass);

  gtk_widget_class_set_template_from_resource (widget_class, "/org/gnome/Adapta1/Demo/ui/pages/spinner/adap-demo-page-spinner.ui");
}

static void
adap_demo_page_spinner_init (AdapDemoPageSpinner *self)
{
  gtk_widget_init_template (GTK_WIDGET (self));
}
