#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include <gtk/gtk.h>
#include <gio/gio.h>
#include <glib/gi18n.h>

#include "on_properties.h"

gboolean
evolution_on_setting_enabled(const gchar *schema, const gchar *key)
{
	GSettings *settings = g_settings_new(schema);
	gboolean enabled = g_settings_get_boolean(settings, key);

	g_object_unref(settings);
	return enabled;
}

GtkWidget *
evolution_on_settings_create_widget(void)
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
