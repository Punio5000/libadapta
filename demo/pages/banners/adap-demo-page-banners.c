#include "adap-demo-page-banners.h"

#include <glib/gi18n.h>

struct _AdapDemoPageBanners
{
  AdapBin parent_instance;

  AdapBanner *banner;
  AdapEntryRow *button_label_row;
  AdapSwitchRow *button_style_row;
};

G_DEFINE_TYPE (AdapDemoPageBanners, adap_demo_page_banners, ADAP_TYPE_BIN)

static void
update_button_cb (AdapDemoPageBanners *self)
{
  GtkEditable *editable = GTK_EDITABLE (self->button_label_row);

  if (gtk_editable_get_editable (editable))
    adap_banner_set_button_label (self->banner, gtk_editable_get_text (editable));
  else
    adap_banner_set_button_label (self->banner, NULL);
}

static void
banner_activate_cb (AdapDemoPageBanners *self)
{
  GtkWidget *toast_overlay = gtk_widget_get_ancestor (GTK_WIDGET (self), ADAP_TYPE_TOAST_OVERLAY);
  AdapToast *toast = adap_toast_new (_("Banner action triggered"));

  adap_toast_overlay_add_toast (ADAP_TOAST_OVERLAY (toast_overlay), toast);
}

static void
button_style_notify_active_cb (AdapDemoPageBanners *self)
{
  if (adap_switch_row_get_active (self->button_style_row))
    adap_banner_set_button_style (self->banner, ADAP_BANNER_BUTTON_SUGGESTED);
  else
    adap_banner_set_button_style (self->banner, ADAP_BANNER_BUTTON_DEFAULT);
}

static void
adap_demo_page_banners_class_init (AdapDemoPageBannersClass *klass)
{
  GtkWidgetClass *widget_class = GTK_WIDGET_CLASS (klass);

  gtk_widget_class_set_template_from_resource (widget_class,
                                               "/org/gnome/Adapta1/Demo/ui/pages/banners/adap-demo-page-banners.ui");
  gtk_widget_class_bind_template_child (widget_class, AdapDemoPageBanners, banner);
  gtk_widget_class_bind_template_child (widget_class, AdapDemoPageBanners, button_label_row);
  gtk_widget_class_bind_template_child (widget_class, AdapDemoPageBanners, button_style_row);
  gtk_widget_class_bind_template_callback (widget_class, button_style_notify_active_cb);
  gtk_widget_class_bind_template_callback (widget_class, update_button_cb);

  gtk_widget_class_install_action (widget_class, "demo.activate", NULL, (GtkWidgetActionActivateFunc) banner_activate_cb);
}

static void
adap_demo_page_banners_init (AdapDemoPageBanners *self)
{
  gtk_widget_init_template (GTK_WIDGET (self));

  update_button_cb (self);
}
