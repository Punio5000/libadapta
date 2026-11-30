#pragma once

#include <adapta.h>

G_BEGIN_DECLS

#define ADAP_TYPE_STYLE_DEMO_DIALOG (adap_style_demo_dialog_get_type())

G_DECLARE_FINAL_TYPE (AdapStyleDemoDialog, adap_style_demo_dialog, ADAP, STYLE_DEMO_DIALOG, AdapDialog)

AdapDialog *adap_style_demo_dialog_new (void);

G_END_DECLS
