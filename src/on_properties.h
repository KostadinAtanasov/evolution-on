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

#define NOTIF_SCHEMA "org.gnome.evolution.plugin.mail-notification"
#define TRAY_SCHEMA "org.gnome.evolution.plugin.evolution-on"
#define CONF_KEY_HIDDEN_ON_STARTUP "hidden-on-startup"
#define CONF_KEY_HIDE_ON_MINIMIZE "hide-on-minimize"
#define CONF_KEY_HIDE_ON_CLOSE "hide-on-close"
#define CONF_KEY_STATUS_NOTIFICATION "notify-status-notification"

static gboolean
is_part_enabled(const gchar *schema, const gchar *key)
{
	GSettings *settings = g_settings_new(schema);
	gboolean enabled = g_settings_get_boolean(settings, key);

	g_object_unref(settings);
	return enabled;
}

static GtkWidget *
get_cfg_widget(void)
{
	static const struct {
		const gchar *label;
		const gchar *key;
	} options[] = {
		{ N_("Hide on startup"), CONF_KEY_HIDDEN_ON_STARTUP },
		{ N_("Hide on minimize"), CONF_KEY_HIDE_ON_MINIMIZE },
		{ N_("Hide on close"), CONF_KEY_HIDE_ON_CLOSE }
	};
	GSettings *settings = g_settings_new(TRAY_SCHEMA);
	GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 6);
	guint i;

	for (i = 0; i < G_N_ELEMENTS(options); i++) {
		GtkWidget *check = gtk_check_button_new_with_mnemonic(
			_(options[i].label));
		gtk_box_pack_start(GTK_BOX(box), check, FALSE, FALSE, 0);
		g_settings_bind(settings, options[i].key,
			G_OBJECT(check), "active", G_SETTINGS_BIND_DEFAULT);
		gtk_widget_show(check);
	}

	g_object_unref(settings);

#ifdef HAVE_LIBNOTIFY
	settings = g_settings_new(NOTIF_SCHEMA);
	{
		GtkWidget *check = gtk_check_button_new_with_mnemonic(
			_("Show a notification for new mail"));
		gtk_box_pack_start(GTK_BOX(box), check, FALSE, FALSE, 0);
		g_settings_bind(settings, CONF_KEY_STATUS_NOTIFICATION,
			G_OBJECT(check), "active", G_SETTINGS_BIND_DEFAULT);
		gtk_widget_show(check);
	}
	g_object_unref(settings);
#endif

	gtk_widget_show(box);
	return box;
}

#endif
