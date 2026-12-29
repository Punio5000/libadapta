#pragma once

#include <adapta.h>

G_BEGIN_DECLS

#define ADAP_TYPE_NAVIGATION_VIEW_DEMO_DIALOG (adap_navigation_view_demo_dialog_get_type())

G_DECLARE_FINAL_TYPE (AdapNavigationViewDemoDialog, adap_navigation_view_demo_dialog, ADAP, NAVIGATION_VIEW_DEMO_DIALOG, AdapDialog)

AdapDialog *adap_navigation_view_demo_dialog_new (void);

G_END_DECLS
