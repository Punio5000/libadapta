#pragma once

#include <adapta.h>

G_BEGIN_DECLS

#define ADAP_TYPE_MULTI_LAYOUT_DEMO_DIALOG (adap_multi_layout_demo_dialog_get_type())

G_DECLARE_FINAL_TYPE (AdapMultiLayoutDemoDialog, adap_multi_layout_demo_dialog, ADAP, MULTI_LAYOUT_DEMO_DIALOG, AdapDialog)

AdapDialog *adap_multi_layout_demo_dialog_new (void);

G_END_DECLS
