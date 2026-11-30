/*
 * Copyright (C) 2025 GNOME Foundation Inc.
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * Author: Alice Mikhaylenko <alicem@gnome.org>
 */

#pragma once

#if !defined(_ADAPTA_INSIDE) && !defined(ADAPTA_COMPILATION)
#error "Only <adapta.h> can be included directly."
#endif

#include "adap-sidebar-item.h"

G_BEGIN_DECLS

void adap_sidebar_item_set_section (AdapSidebarItem    *self,
                                   AdapSidebarSection *section);

void adap_sidebar_item_set_index (AdapSidebarItem *self,
                                 guint           index);

G_END_DECLS
