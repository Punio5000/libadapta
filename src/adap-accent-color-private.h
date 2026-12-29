/*
 * Copyright (C) 2023 Christopher Davis <christopherdavis@gnome.org>
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 */

#pragma once

#if !defined(_ADAPTA_INSIDE) && !defined(ADAPTA_COMPILATION)
#error "Only <adapta.h> can be included directly."
#endif

#include "adap-accent-color.h"

G_BEGIN_DECLS

AdapAccentColor adap_accent_color_nearest_from_rgba (const GdkRGBA *original_color);

G_END_DECLS
