/*
 * Copyright (C) 2025 GNOME Foundation Inc.
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 */

#pragma once

#if !defined(_ADAPTA_INSIDE) && !defined(ADAPTA_COMPILATION)
#error "Only <adapta.h> can be included directly"
#endif

#include "adap-version.h"

#include "adap-action-row.h"

G_BEGIN_DECLS

#define ADAP_TYPE_LINK_ROW (adap_link_row_get_type ())

G_DECLARE_FINAL_TYPE (AdapLinkRow, adap_link_row, ADAP, LINK_ROW, AdapActionRow)

GtkWidget *adap_link_row_new (void) G_GNUC_WARN_UNUSED_RESULT;

const char *adap_link_row_get_uri (AdapLinkRow *self);
void        adap_link_row_set_uri (AdapLinkRow *self,
                                  const char *uri);

gboolean adap_link_row_get_visited (AdapLinkRow *self);
void     adap_link_row_set_visited (AdapLinkRow *self,
                                   gboolean    visited);

G_END_DECLS
