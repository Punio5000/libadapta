/*
 * Copyright (C) 2022 Purism SPC
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * Author: Alice Mikhaylenko <alice.mikhaylenko@puri.sm>
 */

#pragma once

#if !defined(_ADAPTA_INSIDE) && !defined(ADAPTA_COMPILATION)
#error "Only <adapta.h> can be included directly."
#endif

#include "adap-version.h"

#include <gtk/gtk.h>

#include "adap-alert-dialog.h"

G_BEGIN_DECLS

#define ADAP_TYPE_MESSAGE_DIALOG (adap_message_dialog_get_type())

ADAP_DEPRECATED_IN_1_6_FOR(AdapAlertDialog)
G_DECLARE_DERIVABLE_TYPE (AdapMessageDialog, adap_message_dialog, ADAP, MESSAGE_DIALOG, GtkWindow)

struct _AdapMessageDialogClass
{
  GtkWindowClass parent_class;

  void (* response) (AdapMessageDialog *self,
                     const char       *response);

  /*< private >*/
  gpointer padding[4];
};

ADAP_DEPRECATED_IN_1_6_FOR(adap_alert_dialog_new)
GtkWidget *adap_message_dialog_new (GtkWindow  *parent,
                                   const char *heading,
                                   const char *body);

ADAP_DEPRECATED_IN_1_6_FOR(adap_alert_dialog_get_heading)
const char *adap_message_dialog_get_heading (AdapMessageDialog *self);
ADAP_DEPRECATED_IN_1_6_FOR(adap_alert_dialog_set_heading)
void        adap_message_dialog_set_heading (AdapMessageDialog *self,
                                            const char       *heading);

ADAP_DEPRECATED_IN_1_6_FOR(adap_alert_dialog_get_heading_use_markup)
gboolean adap_message_dialog_get_heading_use_markup (AdapMessageDialog *self);
ADAP_DEPRECATED_IN_1_6_FOR(adap_alert_dialog_set_heading_use_markup)
void     adap_message_dialog_set_heading_use_markup (AdapMessageDialog *self,
                                                    gboolean          use_markup);

ADAP_DEPRECATED_IN_1_6_FOR(adap_alert_dialog_format_heading)
void adap_message_dialog_format_heading (AdapMessageDialog *self,
                                        const char       *format,
                                        ...) G_GNUC_PRINTF (2, 3);

ADAP_DEPRECATED_IN_1_6_FOR(adap_alert_dialog_format_heading_markup)
void adap_message_dialog_format_heading_markup (AdapMessageDialog *self,
                                               const char       *format,
                                               ...) G_GNUC_PRINTF (2, 3);

ADAP_DEPRECATED_IN_1_6_FOR(adap_alert_dialog_get_body)
const char *adap_message_dialog_get_body (AdapMessageDialog *self);
ADAP_DEPRECATED_IN_1_6_FOR(adap_alert_dialog_set_body)
void        adap_message_dialog_set_body (AdapMessageDialog *self,
                                         const char       *body);

ADAP_DEPRECATED_IN_1_6_FOR(adap_alert_dialog_get_body_use_markup)
gboolean adap_message_dialog_get_body_use_markup (AdapMessageDialog *self);
ADAP_DEPRECATED_IN_1_6_FOR(adap_alert_dialog_set_body_use_markup)
void     adap_message_dialog_set_body_use_markup (AdapMessageDialog *self,
                                                 gboolean          use_markup);

ADAP_DEPRECATED_IN_1_6_FOR(adap_alert_dialog_format_body)
void adap_message_dialog_format_body (AdapMessageDialog *self,
                                     const char       *format,
                                     ...) G_GNUC_PRINTF (2, 3);

ADAP_DEPRECATED_IN_1_6_FOR(adap_alert_dialog_format_body_markup)
void adap_message_dialog_format_body_markup (AdapMessageDialog *self,
                                            const char       *format,
                                            ...) G_GNUC_PRINTF (2, 3);

ADAP_DEPRECATED_IN_1_6_FOR(adap_alert_dialog_get_extra_child)
GtkWidget *adap_message_dialog_get_extra_child (AdapMessageDialog *self);
ADAP_DEPRECATED_IN_1_6_FOR(adap_alert_dialog_set_extra_child)
void       adap_message_dialog_set_extra_child (AdapMessageDialog *self,
                                               GtkWidget        *child);

ADAP_DEPRECATED_IN_1_6_FOR(adap_alert_dialog_add_response)
void adap_message_dialog_add_response (AdapMessageDialog *self,
                                      const char       *id,
                                      const char       *label);

ADAP_DEPRECATED_IN_1_6_FOR(adap_alert_dialog_remove_response)
void adap_message_dialog_remove_response (AdapMessageDialog *self,
                                         const char       *id);

ADAP_DEPRECATED_IN_1_6_FOR(adap_alert_dialog_add_responses)
void adap_message_dialog_add_responses (AdapMessageDialog *self,
                                       const char       *first_id,
                                       ...) G_GNUC_NULL_TERMINATED;

ADAP_DEPRECATED_IN_1_6_FOR(adap_alert_dialog_get_response_label)
const char *adap_message_dialog_get_response_label (AdapMessageDialog *self,
                                                   const char       *response);
ADAP_DEPRECATED_IN_1_6_FOR(adap_alert_dialog_set_response_label)
void        adap_message_dialog_set_response_label (AdapMessageDialog *self,
                                                   const char       *response,
                                                   const char       *label);

ADAP_DEPRECATED_IN_1_6_FOR(adap_alert_dialog_get_response_appearance)
AdapResponseAppearance adap_message_dialog_get_response_appearance (AdapMessageDialog      *self,
                                                                  const char            *response);
ADAP_DEPRECATED_IN_1_6_FOR(adap_alert_dialog_set_response_appearance)
void                  adap_message_dialog_set_response_appearance (AdapMessageDialog      *self,
                                                                  const char            *response,
                                                                  AdapResponseAppearance  appearance);

ADAP_DEPRECATED_IN_1_6_FOR(adap_alert_dialog_get_response_enabled)
gboolean adap_message_dialog_get_response_enabled (AdapMessageDialog *self,
                                                  const char       *response);
ADAP_DEPRECATED_IN_1_6_FOR(adap_alert_dialog_set_response_enabled)
void     adap_message_dialog_set_response_enabled (AdapMessageDialog *self,
                                                  const char       *response,
                                                  gboolean          enabled);

ADAP_DEPRECATED_IN_1_6_FOR(adap_alert_dialog_get_default_response)
const char *adap_message_dialog_get_default_response (AdapMessageDialog *self);
ADAP_DEPRECATED_IN_1_6_FOR(adap_alert_dialog_set_default_response)
void        adap_message_dialog_set_default_response (AdapMessageDialog *self,
                                                     const char       *response);

ADAP_DEPRECATED_IN_1_6_FOR(adap_alert_dialog_get_close_response)
const char *adap_message_dialog_get_close_response (AdapMessageDialog *self);
ADAP_DEPRECATED_IN_1_6_FOR(adap_alert_dialog_set_close_response)
void        adap_message_dialog_set_close_response (AdapMessageDialog *self,
                                                   const char       *response);

ADAP_DEPRECATED_IN_1_6
void adap_message_dialog_response (AdapMessageDialog *self,
                                  const char       *response);

ADAP_DEPRECATED_IN_1_6_FOR(adap_alert_dialog_has_response)
gboolean adap_message_dialog_has_response (AdapMessageDialog *self,
                                          const char       *response);

ADAP_DEPRECATED_IN_1_6_FOR(adap_alert_dialog_choose)
void        adap_message_dialog_choose        (AdapMessageDialog    *self,
                                              GCancellable        *cancellable,
                                              GAsyncReadyCallback  callback,
                                              gpointer             user_data);

ADAP_DEPRECATED_IN_1_6_FOR(adap_alert_dialog_choose_finish)
const char *adap_message_dialog_choose_finish (AdapMessageDialog    *self,
                                              GAsyncResult        *result);

G_END_DECLS
