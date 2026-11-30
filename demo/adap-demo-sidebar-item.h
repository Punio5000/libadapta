#pragma once

#include <adapta.h>

G_BEGIN_DECLS

#define ADAP_TYPE_DEMO_SIDEBAR_ITEM (adap_demo_sidebar_item_get_type())

G_DECLARE_FINAL_TYPE (AdapDemoSidebarItem, adap_demo_sidebar_item, ADAP, DEMO_SIDEBAR_ITEM, AdapSidebarItem)

GType adap_demo_sidebar_item_get_page_type (AdapDemoSidebarItem *self);

G_END_DECLS
