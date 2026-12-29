#include "adap-demo-page-bottom-sheets.h"

struct _AdapDemoPageBottomSheets
{
  AdapBin parent_instance;
};

G_DEFINE_FINAL_TYPE (AdapDemoPageBottomSheets, adap_demo_page_bottom_sheets, ADAP_TYPE_BIN)

static void
adap_demo_page_bottom_sheets_class_init (AdapDemoPageBottomSheetsClass *klass)
{
  GtkWidgetClass *widget_class = GTK_WIDGET_CLASS (klass);

  gtk_widget_class_set_template_from_resource (widget_class, "/org/gnome/Adapta1/Demo/ui/pages/bottom-sheets/adap-demo-page-bottom-sheets.ui");
}

static void
adap_demo_page_bottom_sheets_init (AdapDemoPageBottomSheets *self)
{
  gtk_widget_init_template (GTK_WIDGET (self));
}
