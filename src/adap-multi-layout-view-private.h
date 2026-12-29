/*
 * Copyright (C) 2019 Purism SPC
 * Copyright (C) 2021 Manuel Genovés <manuel.genoves@gmail.com>
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 */

#pragma once

#if !defined(_ADAPTA_INSIDE) && !defined(ADAPTA_COMPILATION)
#error "Only <adapta.h> can be included directly."
#endif

#include "adap-multi-layout-view.h"

#include "adap-layout.h"

G_BEGIN_DECLS

void adap_multi_layout_view_register_slot (AdapMultiLayoutView *self,
                                          const char         *id,
                                          GtkWidget          *slot);

G_END_DECLS
