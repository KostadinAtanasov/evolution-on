/* Evolution On plugin
 * Copyright (C) 2008-2012 Lucian Langa <cooly@gnome.eu.org>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

#ifndef EVOLUTION_ON_ON_PROPERTIES_H
#define EVOLUTION_ON_ON_PROPERTIES_H

#include <gtk/gtk.h>

#define NOTIF_SCHEMA "org.gnome.evolution.plugin.mail-notification"
#define TRAY_SCHEMA "org.gnome.evolution.plugin.evolution-on"
#define CONF_KEY_HIDDEN_ON_STARTUP "hidden-on-startup"
#define CONF_KEY_HIDE_ON_MINIMIZE "hide-on-minimize"
#define CONF_KEY_HIDE_ON_CLOSE "hide-on-close"
#define CONF_KEY_STATUS_NOTIFICATION "notify-status-notification"

gboolean evolution_on_setting_enabled(const gchar *schema, const gchar *key);
GtkWidget *evolution_on_settings_create_widget(void);

#endif
