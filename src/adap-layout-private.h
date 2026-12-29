/*
 * Copyright (C) 2023 Purism SPC
 * Copyright (C) 2024 GNOME Foundation Inc.
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * Author: Alice Mikhaylenko <alice.mikhaylenko@puri.sm>
 */

#pragma once

#if !defined(_ADAPTA_INSIDE) && !defined(ADAPTA_COMPILATION)
#error "Only <adapta.h> can be included directly."
#endif

#include "adap-layout.h"

#include "adap-multi-layout-view.h"

G_BEGIN_DECLS

void adap_layout_set_view (AdapLayout          *self,
                          AdapMultiLayoutView *view);

G_END_DECLS
