#include "adap-overlay-split-view-demo-dialog.h"

struct _AdapOverlaySplitViewDemoDialog
{
  AdapDialog parent_instance;

  AdapOverlaySplitView *split_view;
  GtkToggleButton *start_button;
};

G_DEFINE_FINAL_TYPE (AdapOverlaySplitViewDemoDialog, adap_overlay_split_view_demo_dialog, ADAP_TYPE_DIALOG)

static void
start_button_notify_active_cb (AdapOverlaySplitViewDemoDialog *self)
{
  gboolean start = gtk_toggle_button_get_active (self->start_button);

  adap_overlay_split_view_set_sidebar_position (self->split_view,
                                               start ? GTK_PACK_START : GTK_PACK_END);
}

static void
adap_overlay_split_view_demo_dialog_class_init (AdapOverlaySplitViewDemoDialogClass *klass)
{
  GtkWidgetClass *widget_class = GTK_WIDGET_CLASS (klass);

  gtk_widget_class_set_template_from_resource (widget_class, "/org/gnome/Adapta1/Demo/ui/pages/split-views/adap-overlay-split-view-demo-dialog.ui");
  gtk_widget_class_bind_template_child (widget_class, AdapOverlaySplitViewDemoDialog, split_view);
  gtk_widget_class_bind_template_child (widget_class, AdapOverlaySplitViewDemoDialog, start_button);
  gtk_widget_class_bind_template_callback (widget_class, start_button_notify_active_cb);
}

static void
adap_overlay_split_view_demo_dialog_init (AdapOverlaySplitViewDemoDialog *self)
{
  gtk_widget_init_template (GTK_WIDGET (self));
}

AdapDialog *
adap_overlay_split_view_demo_dialog_new (void)
{
  return g_object_new (ADAP_TYPE_OVERLAY_SPLIT_VIEW_DEMO_DIALOG, NULL);
}
