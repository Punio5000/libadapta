#include "adap-demo-page-lists.h"

struct _AdapDemoPageLists
{
  AdapBin parent_instance;
};

G_DEFINE_FINAL_TYPE (AdapDemoPageLists, adap_demo_page_lists, ADAP_TYPE_BIN)

static void
entry_apply_cb (AdapDemoPageLists *self)
{
  GtkWidget *toast_overlay = gtk_widget_get_ancestor (GTK_WIDGET (self), ADAP_TYPE_TOAST_OVERLAY);
  AdapToast *toast = adap_toast_new ("Changes applied");

  adap_toast_overlay_add_toast (ADAP_TOAST_OVERLAY (toast_overlay), toast);
}

static void
adap_demo_page_lists_class_init (AdapDemoPageListsClass *klass)
{
  GtkWidgetClass *widget_class = GTK_WIDGET_CLASS (klass);

  gtk_widget_class_set_template_from_resource (widget_class, "/org/gnome/Adapta1/Demo/ui/pages/lists/adap-demo-page-lists.ui");

  gtk_widget_class_bind_template_callback (widget_class, entry_apply_cb);
}

static void
adap_demo_page_lists_init (AdapDemoPageLists *self)
{
  gtk_widget_init_template (GTK_WIDGET (self));
}
