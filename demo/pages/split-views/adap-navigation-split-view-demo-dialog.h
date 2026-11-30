#pragma once

#include <adapta.h>

G_BEGIN_DECLS

#define ADAP_TYPE_NAVIGATION_SPLIT_VIEW_DEMO_DIALOG (adap_navigation_split_view_demo_dialog_get_type())

G_DECLARE_FINAL_TYPE (AdapNavigationSplitViewDemoDialog, adap_navigation_split_view_demo_dialog, ADAP, NAVIGATION_SPLIT_VIEW_DEMO_DIALOG, AdapDialog)

AdapDialog *adap_navigation_split_view_demo_dialog_new (void);

G_END_DECLS
