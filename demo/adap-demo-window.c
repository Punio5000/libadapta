#include "adap-demo-window.h"

#include "adap-demo-sidebar-item.h"

#include "pages/about/adap-demo-page-about.h"
#include "pages/alerts/adap-demo-page-alerts.h"
#include "pages/animations/adap-demo-page-animations.h"
#include "pages/avatar/adap-demo-page-avatar.h"
#include "pages/banners/adap-demo-page-banners.h"
#include "pages/bottom-sheets/adap-demo-page-bottom-sheets.h"
#include "pages/buttons/adap-demo-page-buttons.h"
#include "pages/carousel/adap-demo-page-carousel.h"
#include "pages/clamp/adap-demo-page-clamp.h"
#include "pages/lists/adap-demo-page-lists.h"
#include "pages/multi-layout/adap-demo-page-multi-layout.h"
#include "pages/navigation-view/adap-demo-page-navigation-view.h"
#include "pages/spinner/adap-demo-page-spinner.h"
#include "pages/split-views/adap-demo-page-split-views.h"
#include "pages/styles/adap-demo-page-styles.h"
#include "pages/tab-view/adap-demo-page-tab-view.h"
#include "pages/toasts/adap-demo-page-toasts.h"
#include "pages/toggles/adap-demo-page-toggles.h"
#include "pages/view-switcher/adap-demo-page-view-switcher.h"
#include "pages/welcome/adap-demo-page-welcome.h"
#include "pages/wrap-box/adap-demo-page-wrap-box.h"

struct _AdapDemoWindow
{
  AdapApplicationWindow parent_instance;

  AdapNavigationSplitView *split_view;
  AdapSidebar *sidebar;
  AdapSidebarItem *active_item;
};

G_DEFINE_FINAL_TYPE (AdapDemoWindow, adap_demo_window, ADAP_TYPE_APPLICATION_WINDOW)

static void
update_content (AdapDemoWindow *self)
{
  AdapSidebarItem *item = adap_sidebar_get_selected_item (self->sidebar);
  GType type;
  GtkWidget *child;
  const char *title;

  if (self->active_item == item)
    return;

  self->active_item = item;

  if (!item) {
    adap_navigation_split_view_set_content (self->split_view,
                                           adap_navigation_page_new (NULL, ""));

    return;
  }

  g_assert (ADAP_IS_DEMO_SIDEBAR_ITEM (item));

  type = adap_demo_sidebar_item_get_page_type (ADAP_DEMO_SIDEBAR_ITEM (item));
  child = g_object_new (type, NULL);
  title = adap_sidebar_item_get_title (item);

  adap_navigation_split_view_set_content (self->split_view,
                                         adap_navigation_page_new (child, title));
}

static void
search_activated_cb (AdapDemoWindow *self)
{
  gtk_widget_grab_focus (GTK_WIDGET (self->sidebar));
}

static void
sidebar_activated_cb (AdapDemoWindow *self,
                      guint          index)
{
  update_content (self);
  adap_navigation_split_view_set_show_content (self->split_view, TRUE);
}

static void
adaptive_preview_cb (AdapDemoWindow *self)
{
  gboolean open = adap_application_window_get_adaptive_preview (ADAP_APPLICATION_WINDOW (self));

  adap_application_window_set_adaptive_preview (ADAP_APPLICATION_WINDOW (self), !open);
}

static void
adap_demo_window_class_init (AdapDemoWindowClass *klass)
{
  GtkWidgetClass *widget_class = GTK_WIDGET_CLASS (klass);

#ifdef __APPLE__
  gtk_widget_class_add_binding_action (widget_class, GDK_KEY_w, GDK_META_MASK, "window.close", NULL);
#else
  gtk_widget_class_add_binding_action (widget_class, GDK_KEY_w, GDK_CONTROL_MASK, "window.close", NULL);
#endif

  gtk_widget_class_set_template_from_resource (widget_class, "/org/gnome/Adapta1/Demo/ui/adap-demo-window.ui");
  gtk_widget_class_bind_template_child (widget_class, AdapDemoWindow, split_view);
  gtk_widget_class_bind_template_child (widget_class, AdapDemoWindow, sidebar);
  gtk_widget_class_bind_template_callback (widget_class, search_activated_cb);
  gtk_widget_class_bind_template_callback (widget_class, sidebar_activated_cb);

  gtk_widget_class_install_action (widget_class, "window.adaptive-preview", NULL, (GtkWidgetActionActivateFunc) adaptive_preview_cb);
}

static void
adap_demo_window_init (AdapDemoWindow *self)
{
  g_type_ensure (ADAP_TYPE_DEMO_SIDEBAR_ITEM);

  g_type_ensure (ADAP_TYPE_DEMO_PAGE_ABOUT);
  g_type_ensure (ADAP_TYPE_DEMO_PAGE_ALERTS);
  g_type_ensure (ADAP_TYPE_DEMO_PAGE_ANIMATIONS);
  g_type_ensure (ADAP_TYPE_DEMO_PAGE_AVATAR);
  g_type_ensure (ADAP_TYPE_DEMO_PAGE_BANNERS);
  g_type_ensure (ADAP_TYPE_DEMO_PAGE_BOTTOM_SHEETS);
  g_type_ensure (ADAP_TYPE_DEMO_PAGE_BUTTONS);
  g_type_ensure (ADAP_TYPE_DEMO_PAGE_CAROUSEL);
  g_type_ensure (ADAP_TYPE_DEMO_PAGE_CLAMP);
  g_type_ensure (ADAP_TYPE_DEMO_PAGE_LISTS);
  g_type_ensure (ADAP_TYPE_DEMO_PAGE_MULTI_LAYOUT);
  g_type_ensure (ADAP_TYPE_DEMO_PAGE_NAVIGATION_VIEW);
  g_type_ensure (ADAP_TYPE_DEMO_PAGE_SPINNER);
  g_type_ensure (ADAP_TYPE_DEMO_PAGE_SPLIT_VIEWS);
  g_type_ensure (ADAP_TYPE_DEMO_PAGE_STYLES);
  g_type_ensure (ADAP_TYPE_DEMO_PAGE_TAB_VIEW);
  g_type_ensure (ADAP_TYPE_DEMO_PAGE_TOASTS);
  g_type_ensure (ADAP_TYPE_DEMO_PAGE_TOGGLES);
  g_type_ensure (ADAP_TYPE_DEMO_PAGE_VIEW_SWITCHER);
  g_type_ensure (ADAP_TYPE_DEMO_PAGE_WELCOME);
  g_type_ensure (ADAP_TYPE_DEMO_PAGE_WRAP_BOX);

  gtk_widget_init_template (GTK_WIDGET (self));

  update_content (self);
}

GtkWindow *
adap_demo_window_new (GtkApplication *application)
{
  return g_object_new (ADAP_TYPE_DEMO_WINDOW, "application", application, NULL);
}
