/* Evoution On plugin
 *  Copyright (C) 2008-2012 Lucian Langa <cooly@gnome.eu.org>
 *
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation; either version 2 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 */

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include <gtk/gtk.h>
#include <glib/gi18n.h>

#ifdef HAVE_LIBAPPINDICATOR
#ifdef HAVE_AYATANA_APPINDICATOR
#include <libayatana-appindicator/app-indicator.h>
#else
#include <libappindicator/app-indicator.h>
#endif
#endif

#if EVOLUTION_VERSION < 30704
#include <e-util/e-config.h>
#include <e-util/e-plugin.h>
#include <e-util/e-icon-factory.h>
#else
#include <e-util/e-util.h>
#endif

#include <shell/e-shell.h>
#include <shell/e-shell-view.h>
#include <shell/e-shell-window.h>

#if EVOLUTION_VERSION < 31192
#include <libemail-engine/e-mail-folder-utils.h>
#include <libemail-engine/mail-ops.h>
#else
#include <libemail-engine/libemail-engine.h>
#endif

#include <mail/em-event.h>
#include <mail/e-mail-backend.h>
#include <mail/em-folder-tree.h>

#ifdef HAVE_LIBNOTIFY
#include <libnotify/notify.h>
#endif

#include "on_properties.h"
#include "on_icon.h"

static gboolean startup_visibility_handled = FALSE;
static struct OnIcon on_icon = ONICON_NEW;

static void
clear_notification(void)
{
#ifdef HAVE_LIBNOTIFY
	if (on_icon.notify) {
		notify_notification_close(on_icon.notify, NULL);
		g_clear_object(&on_icon.notify);
	}
#endif

	g_clear_pointer(&on_icon.uri, g_free);
	on_icon.status_count = 0;
	on_icon.winnotify = FALSE;
	set_icon(&on_icon, FALSE);
}

static void
sync_indicator(gboolean visible)
{
#ifdef HAVE_LIBAPPINDICATOR
	if (on_icon.appindicator) {
		GtkMenu *menu = app_indicator_get_menu(on_icon.appindicator);
		GList *items = gtk_container_get_children(GTK_CONTAINER(menu));
		GtkWidget *item = g_list_nth_data(items, 0);

		if (item)
			gtk_check_menu_item_set_active(
				GTK_CHECK_MENU_ITEM(item), visible);

		g_list_free(items);
	}
#endif
}

static void
set_window_visible(gboolean visible)
{
	if (visible) {
		gtk_widget_show(GTK_WIDGET(on_icon.evo_window));
		gtk_window_present(GTK_WINDOW(on_icon.evo_window));
	} else {
		gtk_widget_hide(GTK_WIDGET(on_icon.evo_window));
	}

	sync_indicator(visible);
}

static void
select_notified_folder(void)
{
	EShellView *shell_view;
	EShellSidebar *sidebar;
	EMFolderTree *folder_tree = NULL;

	if (!on_icon.uri)
		return;

	shell_view = e_shell_window_get_shell_view(on_icon.evo_window, "mail");
	if (!shell_view)
		return;

	sidebar = e_shell_view_get_shell_sidebar(shell_view);
	g_object_get(sidebar, "folder-tree", &folder_tree, NULL);
	if (folder_tree) {
		em_folder_tree_set_selected(folder_tree, on_icon.uri, FALSE);
		g_object_unref(folder_tree);
	}
}

static void
toggle_window(void)
{
	gboolean show = !gtk_widget_get_visible(GTK_WIDGET(on_icon.evo_window));

	set_window_visible(show);
	if (show)
		select_notified_folder();
	clear_notification();
}

static void
do_quit(GtkMenuItem *item, gpointer user_data)
{
	e_shell_quit(e_shell_get_default(), E_SHELL_QUIT_ACTION);
}

static void
do_properties(GtkMenuItem *item, gpointer user_data)
{
	GtkWidget *dialog;
	GtkWidget *content_area;
	GtkWidget *settings = get_cfg_widget();

	dialog = gtk_dialog_new_with_buttons(
		_("Evolution On Preferences"),
		NULL,
		GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
		GTK_STOCK_CLOSE, GTK_RESPONSE_CLOSE,
		NULL);
	content_area = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
	gtk_container_set_border_width(GTK_CONTAINER(content_area), 12);
	gtk_container_add(GTK_CONTAINER(content_area), settings);
	gtk_widget_show(settings);
	g_signal_connect_swapped(
		dialog, "response", G_CALLBACK(gtk_widget_destroy), dialog);
	gtk_widget_show(dialog);
}

static void
new_notify_status(EMEventTargetFolder *target)
{
	EShell *shell = e_shell_get_default();
	EShellBackend *shell_backend;
	EMailBackend *backend;
	EMailSession *session;
	ESourceRegistry *registry;
	ESource *source;
	CamelStore *store = NULL;
	gchar *folder_name = NULL;
	gchar *display_folder;
	gchar *message;
	const gchar *source_name = NULL;
	const gchar *uid;

	g_clear_pointer(&on_icon.uri, g_free);
	on_icon.uri = g_strdup(target->folder_name);

	uid = camel_service_get_uid(CAMEL_SERVICE(target->store));
	registry = e_shell_get_registry(shell);
	source = e_source_registry_ref_source(registry, uid);
	if (source) {
		source_name = e_source_get_display_name(source);
	}

	shell_backend = e_shell_get_backend_by_name(shell, "mail");
	backend = E_MAIL_BACKEND(shell_backend);
	session = e_mail_backend_get_session(backend);
	e_mail_folder_uri_parse(CAMEL_SESSION(session), target->folder_name,
		&store, &folder_name, NULL);

	if (source_name && folder_name)
		display_folder = g_strdup_printf("%s/%s", source_name, folder_name);
	else
		display_folder = g_strdup(folder_name ? folder_name : target->folder_name);

	g_clear_object(&source);
	g_clear_object(&store);
	g_free(folder_name);

	on_icon.status_count = target->new;
	message = g_strdup_printf(
		ngettext("You have received %d new message\nin %s.",
			"You have received %d new messages\nin %s.",
			on_icon.status_count),
		on_icon.status_count, display_folder);
	g_free(display_folder);

	if (target->msg_sender) {
		gchar *line = g_strdup_printf(_("From: %s"), target->msg_sender);
		gchar *updated = g_strconcat(message, "\n", line, NULL);
		g_free(line);
		g_free(message);
		message = updated;
	}

	if (target->msg_subject) {
		gchar *line = g_strdup_printf(_("Subject: %s"), target->msg_subject);
		gchar *updated = g_strconcat(message, "\n", line, NULL);
		g_free(line);
		g_free(message);
		message = updated;
	}

	set_icon(&on_icon, TRUE);

#ifdef HAVE_LIBNOTIFY
	if (is_part_enabled(NOTIF_SCHEMA, CONF_KEY_STATUS_NOTIFICATION)) {
		static gboolean notify_initialized = FALSE;
		GError *error = NULL;
		gchar *safe_message;

		if (!notify_initialized) {
			notify_initialized = notify_init("evolution-mail-notification");
		}

		if (notify_initialized) {
			if (on_icon.notify) {
				notify_notification_close(on_icon.notify, NULL);
				g_clear_object(&on_icon.notify);
			}

			safe_message = g_markup_escape_text(message, -1);
#if LIBNOTIFY_VERSION < 7000
			on_icon.notify = notify_notification_new(
				_("New email"), safe_message, "mail-unread", NULL);
#else
			on_icon.notify = notify_notification_new(
				_("New email"), safe_message, "mail-unread");
#endif
			notify_notification_set_urgency(
				on_icon.notify, NOTIFY_URGENCY_NORMAL);
			notify_notification_set_timeout(
				on_icon.notify, NOTIFY_EXPIRES_DEFAULT);
			if (!notify_notification_show(on_icon.notify, &error)) {
				g_warning("Could not show new-mail notification: %s",
					error ? error->message : "unknown error");
				g_clear_error(&error);
			}
			g_free(safe_message);
		} else {
			g_warning("Could not initialize desktop notifications");
		}
	}
#endif

	on_icon.winnotify = TRUE;
	g_free(message);
}

void
org_gnome_evolution_on_folder_changed(EPlugin *plugin,
		EMEventTargetFolder *target)
{
	if (target->new > 0)
		new_notify_status(target);
}

void
org_gnome_mail_read_notify(EPlugin *plugin, EMEventTargetMessage *target)
{
	CamelMessageInfo *info;

	if (g_atomic_int_get(&on_icon.status_count) == 0)
		return;

	info = camel_folder_get_message_info(target->folder, target->uid);
	if (info) {
		guint flags = camel_message_info_get_flags(info);

		if (!(flags & CAMEL_MESSAGE_SEEN)
				&& g_atomic_int_dec_and_test(&on_icon.status_count)) {
			set_icon(&on_icon, FALSE);
			on_icon.winnotify = FALSE;
		}

#if EVOLUTION_VERSION < 31192
		camel_folder_free_message_info(target->folder, info);
#else
		g_clear_object(&info);
#endif
	}
}

static void
shown_window_cb(GtkWidget *widget, gpointer user_data)
{
	if (!startup_visibility_handled) {
		startup_visibility_handled = TRUE;
		if (is_part_enabled(TRAY_SCHEMA, CONF_KEY_HIDDEN_ON_STARTUP))
			set_window_visible(FALSE);
		else
			sync_indicator(TRUE);
	} else {
		sync_indicator(TRUE);
	}
}

static gboolean
window_state_event(GtkWidget *widget, GdkEventWindowState *event)
{
	if (is_part_enabled(TRAY_SCHEMA, CONF_KEY_HIDE_ON_MINIMIZE)
			&& (event->changed_mask & GDK_WINDOW_STATE_ICONIFIED)
			&& (event->new_window_state & GDK_WINDOW_STATE_ICONIFIED)) {
		set_window_visible(FALSE);
		clear_notification();
	}

	return FALSE;
}

static gboolean
on_quit_requested(EShell *shell, EShellQuitReason reason, gpointer user_data)
{
	if (reason == E_SHELL_QUIT_LAST_WINDOW
			&& is_part_enabled(TRAY_SCHEMA, CONF_KEY_HIDE_ON_CLOSE)) {
		e_shell_cancel_quit(shell);
		set_window_visible(FALSE);
		clear_notification();
	}

	return TRUE;
}

gboolean
e_plugin_ui_init(GtkUIManager *ui_manager, EShellView *shell_view)
{
	bindtextdomain(GETTEXT_PACKAGE, LOCALEDIR);
	bind_textdomain_codeset(GETTEXT_PACKAGE, "UTF-8");
	textdomain(GETTEXT_PACKAGE);

	on_icon.evo_window = e_shell_view_get_shell_window(shell_view);

	g_signal_connect(
		on_icon.evo_window, "show", G_CALLBACK(shown_window_cb), NULL);
	g_signal_connect(
		on_icon.evo_window, "window-state-event",
		G_CALLBACK(window_state_event), NULL);
	g_signal_connect(
		e_shell_get_default(), "quit-requested",
		G_CALLBACK(on_quit_requested), NULL);

	if (!on_icon.quit_func)
		create_icon(&on_icon, do_properties, do_quit, toggle_window);

	return TRUE;
}

GtkWidget *
e_plugin_lib_get_configure_widget(EPlugin *epl)
{
	return get_cfg_widget();
}
