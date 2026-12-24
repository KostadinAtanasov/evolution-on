/* Evolution On plugin
 * Copyright (C) 2008-2012 Lucian Langa <cooly@gnome.eu.org>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

#ifndef EVOLUTION_ON_ON_ICON_H
#define EVOLUTION_ON_ON_ICON_H

typedef void (*do_properties_func)(GtkMenuItem *, gpointer);
typedef void (*do_quit_func)(GtkMenuItem *, gpointer);
typedef void (*do_toggle_window_func)(void);

struct OnIcon {
	AppIndicator *appindicator;
	EShellWindow *evo_window;
	do_properties_func properties_func;
	do_quit_func quit_func;
	do_toggle_window_func toggle_window_func;
#ifdef HAVE_LIBNOTIFY
	NotifyNotification *notify;
#endif
	gchar *uri;
	gint status_count;
	gboolean winnotify;
};

#define ONICON_NEW { 0 }

static void
set_icon(struct OnIcon *on_icon, gboolean unread)
{
	app_indicator_set_status(
		on_icon->appindicator,
		unread ? APP_INDICATOR_STATUS_ATTENTION : APP_INDICATOR_STATUS_ACTIVE);
}

static void
indicator_activated(GtkCheckMenuItem *item, gpointer user_data);

static GtkMenu *
create_popup_menu(struct OnIcon *on_icon)
{
	GtkMenu *menu = GTK_MENU(gtk_menu_new());
	GtkWidget *item;

	item = gtk_check_menu_item_new_with_label(_("Show Evolution"));
	gtk_check_menu_item_set_active(GTK_CHECK_MENU_ITEM(item), TRUE);
	gtk_menu_shell_append(GTK_MENU_SHELL(menu), item);
	gtk_widget_show(item);
	g_signal_connect(item, "toggled",
		G_CALLBACK(indicator_activated), on_icon);

	item = gtk_image_menu_item_new_from_stock(GTK_STOCK_PROPERTIES, NULL);
	gtk_menu_shell_append(GTK_MENU_SHELL(menu), item);
	gtk_widget_show(item);
	g_signal_connect(item, "activate",
		G_CALLBACK(on_icon->properties_func), on_icon);

	item = gtk_separator_menu_item_new();
	gtk_menu_shell_append(GTK_MENU_SHELL(menu), item);
	gtk_widget_show(item);

	item = gtk_image_menu_item_new_from_stock(GTK_STOCK_QUIT, NULL);
	gtk_menu_shell_append(GTK_MENU_SHELL(menu), item);
	gtk_widget_show(item);
	g_signal_connect(item, "activate",
		G_CALLBACK(on_icon->quit_func), on_icon);

	return menu;
}

static void
indicator_activated(GtkCheckMenuItem *item, gpointer user_data)
{
	struct OnIcon *on_icon = user_data;
	gboolean visible = gtk_check_menu_item_get_active(item);

	if (visible != gtk_widget_get_visible(GTK_WIDGET(on_icon->evo_window)))
		on_icon->toggle_window_func();
}

static void
create_icon(struct OnIcon *on_icon,
		do_properties_func properties_func,
		do_quit_func quit_func,
		do_toggle_window_func toggle_window_func)
{
	const gchar *icon;
	const gchar *attention_icon;

	on_icon->properties_func = properties_func;
	on_icon->quit_func = quit_func;
	on_icon->toggle_window_func = toggle_window_func;
	on_icon->winnotify = FALSE;

	icon = e_icon_factory_get_icon_filename(
		"evolution", GTK_ICON_SIZE_LARGE_TOOLBAR);
	attention_icon = e_icon_factory_get_icon_filename(
		"mail-unread", GTK_ICON_SIZE_LARGE_TOOLBAR);

	on_icon->appindicator = app_indicator_new(
		"evolution-on", icon, APP_INDICATOR_CATEGORY_APPLICATION_STATUS);
	app_indicator_set_status(
		on_icon->appindicator, APP_INDICATOR_STATUS_ACTIVE);
	app_indicator_set_icon_full(on_icon->appindicator, icon, _("Evolution"));
	app_indicator_set_attention_icon_full(
		on_icon->appindicator, attention_icon, _("New mail"));
	app_indicator_set_menu(
		on_icon->appindicator, create_popup_menu(on_icon));
}

#endif
