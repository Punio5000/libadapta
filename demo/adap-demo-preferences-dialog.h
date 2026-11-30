#pragma once

#include <adapta.h>

G_BEGIN_DECLS

#define ADAP_TYPE_DEMO_PREFERENCES_DIALOG (adap_demo_preferences_dialog_get_type())

G_DECLARE_FINAL_TYPE (AdapDemoPreferencesDialog, adap_demo_preferences_dialog, ADAP, DEMO_PREFERENCES_DIALOG, AdapPreferencesDialog)

AdapDialog *adap_demo_preferences_dialog_new (void);

G_END_DECLS
