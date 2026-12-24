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
#ifdef HAVE_LIBAPPINDICATOR
	AppIndicator *appindicator;
#else
	GtkStatusIcon *icon;
#endif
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
set_icon(struct OnIcon *on_icon, gboolean unread, const gchar *message)
{
#ifdef HAVE_LIBAPPINDICATOR
	app_indicator_set_status(
		on_icon->appindicator,
		unread ? APP_INDICATOR_STATUS_ATTENTION : APP_INDICATOR_STATUS_ACTIVE);
#else
	gtk_status_icon_set_tooltip_text(on_icon->icon, message);
	gtk_status_icon_set_from_pixbuf(on_icon->icon,
		e_icon_factory_get_icon(
			unread ? "mail-unread" : "evolution",
			GTK_ICON_SIZE_LARGE_TOOLBAR));
#endif
}

#ifdef HAVE_LIBAPPINDICATOR
static void
indicator_activated(GtkCheckMenuItem *item, gpointer user_data);
#endif

static GtkMenu *
create_popup_menu(struct OnIcon *on_icon)
{
	GtkMenu *menu = GTK_MENU(gtk_menu_new());
	GtkWidget *item;

#ifdef HAVE_LIBAPPINDICATOR
	item = gtk_check_menu_item_new_with_label(_("Show Evolution"));
	gtk_check_menu_item_set_active(GTK_CHECK_MENU_ITEM(item), TRUE);
	gtk_menu_shell_append(GTK_MENU_SHELL(menu), item);
	gtk_widget_show(item);
	g_signal_connect(item, "toggled",
		G_CALLBACK(indicator_activated), on_icon);
#endif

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

#ifdef HAVE_LIBAPPINDICATOR
static void
indicator_activated(GtkCheckMenuItem *item, gpointer user_data)
{
	struct OnIcon *on_icon = user_data;
	gboolean visible = gtk_check_menu_item_get_active(item);

	if (visible != gtk_widget_get_visible(GTK_WIDGET(on_icon->evo_window)))
		on_icon->toggle_window_func();
}
#else
static void
icon_activated(GtkStatusIcon *icon, gpointer user_data)
{
	struct OnIcon *on_icon = user_data;
	on_icon->toggle_window_func();
}

static void
popup_menu_status(GtkStatusIcon *status_icon,
		guint button,
		guint activate_time,
		gpointer user_data)
{
	GtkMenu *menu = create_popup_menu(user_data);
	g_signal_connect_swapped(
		menu, "deactivate", G_CALLBACK(gtk_widget_destroy), menu);
	gtk_menu_popup(GTK_MENU(menu), NULL, NULL,
		gtk_status_icon_position_menu, status_icon, button, activate_time);
}
#endif

static void
create_icon(struct OnIcon *on_icon,
		do_properties_func properties_func,
		do_quit_func quit_func,
		do_toggle_window_func toggle_window_func)
{
#ifdef HAVE_LIBAPPINDICATOR
	const gchar *icon;
	const gchar *attention_icon;
#endif

	on_icon->properties_func = properties_func;
	on_icon->quit_func = quit_func;
	on_icon->toggle_window_func = toggle_window_func;
	on_icon->winnotify = FALSE;

#ifdef HAVE_LIBAPPINDICATOR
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
#else
	on_icon->icon = gtk_status_icon_new();
	gtk_status_icon_set_from_pixbuf(on_icon->icon,
		e_icon_factory_get_icon("evolution", GTK_ICON_SIZE_LARGE_TOOLBAR));
	gtk_status_icon_set_visible(on_icon->icon, TRUE);
	g_signal_connect(on_icon->icon, "activate",
		G_CALLBACK(icon_activated), on_icon);
	g_signal_connect(on_icon->icon, "popup-menu",
		G_CALLBACK(popup_menu_status), on_icon);
#endif
}

#endif
