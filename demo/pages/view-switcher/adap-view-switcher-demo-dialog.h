#pragma once

#include <adapta.h>

G_BEGIN_DECLS

#define ADAP_TYPE_VIEW_SWITCHER_DEMO_DIALOG (adap_view_switcher_demo_dialog_get_type())

G_DECLARE_FINAL_TYPE (AdapViewSwitcherDemoDialog, adap_view_switcher_demo_dialog, ADAP, VIEW_SWITCHER_DEMO_DIALOG, AdapDialog)

AdapDialog *adap_view_switcher_demo_dialog_new (void);

G_END_DECLS
