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

#include <gtk/gtk.h>
#include <shell/e-shell-window.h>

#ifdef HAVE_LIBAPPINDICATOR
#ifdef HAVE_AYATANA_APPINDICATOR
#include <libayatana-appindicator/app-indicator.h>
#else
#include <libappindicator/app-indicator.h>
#endif
#endif

#ifdef HAVE_LIBNOTIFY
#include <libnotify/notify.h>
#endif

typedef void (*EvolutionOnPropertiesFunc)(GtkMenuItem *, gpointer);
typedef void (*EvolutionOnQuitFunc)(GtkMenuItem *, gpointer);
typedef void (*EvolutionOnToggleWindowFunc)(void);

struct OnIcon {
	AppIndicator *appindicator;
	EShellWindow *evo_window;
	EvolutionOnPropertiesFunc properties_func;
	EvolutionOnQuitFunc quit_func;
	EvolutionOnToggleWindowFunc toggle_window_func;
#ifdef HAVE_LIBNOTIFY
	NotifyNotification *notify;
#endif
	gchar *uri;
	gint status_count;
	gboolean winnotify;
};

#define ONICON_NEW { 0 }

void on_icon_set_status(struct OnIcon *on_icon, gboolean unread);
void on_icon_sync_indicator(struct OnIcon *on_icon, gboolean visible);
void on_icon_create(struct OnIcon *on_icon,
	EvolutionOnPropertiesFunc properties_func,
	EvolutionOnQuitFunc quit_func,
	EvolutionOnToggleWindowFunc toggle_window_func);

#endif
