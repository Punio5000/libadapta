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

#include "adap-sidebar-section.h"

G_BEGIN_DECLS

guint adap_sidebar_section_get_n_items (AdapSidebarSection *self);

guint adap_sidebar_section_get_first_index (AdapSidebarSection *self);
void  adap_sidebar_section_set_first_index (AdapSidebarSection *self,
                                           guint              index);

void adap_sidebar_section_set_sidebar (AdapSidebarSection *self,
                                      AdapSidebar        *sidebar);

G_END_DECLS
