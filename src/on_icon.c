#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include <gtk/gtk.h>
#include <glib/gi18n.h>

#if EVOLUTION_VERSION < 30704
#include <e-util/e-icon-factory.h>
#else
#include <e-util/e-util.h>
#endif

#include "on_icon.h"

static void indicator_activated(GtkCheckMenuItem *item, gpointer user_data);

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

	item = gtk_menu_item_new_with_label(_("Properties"));
	gtk_menu_shell_append(GTK_MENU_SHELL(menu), item);
	gtk_widget_show(item);
	g_signal_connect(item, "activate",
		G_CALLBACK(on_icon->properties_func), on_icon);

	item = gtk_separator_menu_item_new();
	gtk_menu_shell_append(GTK_MENU_SHELL(menu), item);
	gtk_widget_show(item);

	item = gtk_menu_item_new_with_label(_("Quit"));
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

void
on_icon_set_status(struct OnIcon *on_icon, gboolean unread)
{
	app_indicator_set_status(
		on_icon->appindicator,
		unread ? APP_INDICATOR_STATUS_ATTENTION : APP_INDICATOR_STATUS_ACTIVE);
}

void
on_icon_sync_indicator(struct OnIcon *on_icon, gboolean visible)
{
	GtkMenu *menu;
	GList *items;
	GtkWidget *item;

	if (!on_icon->appindicator)
		return;

	menu = app_indicator_get_menu(on_icon->appindicator);
	items = gtk_container_get_children(GTK_CONTAINER(menu));
	item = g_list_nth_data(items, 0);

	if (item)
		gtk_check_menu_item_set_active(GTK_CHECK_MENU_ITEM(item), visible);

	g_list_free(items);
}

void
on_icon_create(struct OnIcon *on_icon,
	EvolutionOnPropertiesFunc properties_func,
	EvolutionOnQuitFunc quit_func,
	EvolutionOnToggleWindowFunc toggle_window_func)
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
