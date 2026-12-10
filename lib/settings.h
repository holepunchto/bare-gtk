#ifndef BARE_GTK_SETTINGS_H
#define BARE_GTK_SETTINGS_H

#include <assert.h>
#include <js.h>

#include <gtk/gtk.h>

#include "bridging.h"

enum {
  bare_gtk_settings_event_notify_application_prefer_dark_theme = 1 << 0,
  bare_gtk_settings_event_notify_xft_dpi = 1 << 1,
};

BARE_GTK_NOTIFY(bare_gtk_settings__on_notify_application_prefer_dark_theme, "notify::applicationPreferDarkTheme")
BARE_GTK_NOTIFY(bare_gtk_settings__on_notify_xft_dpi, "notify::xftDpi")

static const bare_gtk_signal_t bare_gtk_settings_signals[] = {
  {bare_gtk_settings_event_notify_application_prefer_dark_theme, "notify::gtk-application-prefer-dark-theme", G_CALLBACK(bare_gtk_settings__on_notify_application_prefer_dark_theme)},
  {bare_gtk_settings_event_notify_xft_dpi, "notify::gtk-xft-dpi", G_CALLBACK(bare_gtk_settings__on_notify_xft_dpi)},
};

static js_value_t *
bare_gtk_settings_get_default(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  GtkSettings *settings = gtk_settings_get_default();

  return bare_gtk__create_tag(env, state, settings);
}

static js_value_t *
bare_gtk_settings_application_prefer_dark_theme(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  GtkSettings *settings;
  err = bare_gobject_read_type(env, state->registry, argv[0], "settings", GTK_TYPE_SETTINGS, (gpointer *) &settings);
  if (err < 0) return NULL;

  js_value_t *result = NULL;

  if (argc == 1) {
    gboolean prefer_dark;

    g_object_get(settings, "gtk-application-prefer-dark-theme", &prefer_dark, NULL);

    err = js_get_boolean(env, prefer_dark, &result);
    assert(err == 0);
  } else {
    bool prefer_dark;
    err = bare_gtk__read_bool(env, argv[1], "applicationPreferDarkTheme", &prefer_dark);
    if (err < 0) return NULL;

    g_object_set(settings, "gtk-application-prefer-dark-theme", (gboolean) prefer_dark, NULL);
  }

  return result;
}

static js_value_t *
bare_gtk_settings_xft_dpi(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  GtkSettings *settings;
  err = bare_gobject_read_type(env, state->registry, argv[0], "settings", GTK_TYPE_SETTINGS, (gpointer *) &settings);
  if (err < 0) return NULL;

  js_value_t *result = NULL;

  if (argc == 1) {
    int dpi;

    g_object_get(settings, "gtk-xft-dpi", &dpi, NULL);

    err = js_create_int32(env, dpi, &result);
    assert(err == 0);
  } else {
    int32_t dpi;
    err = bare_gtk__read_int32(env, argv[1], "xftDpi", &dpi);
    if (err < 0) return NULL;

    g_object_set(settings, "gtk-xft-dpi", (int) dpi, NULL);
  }

  return result;
}

#endif // BARE_GTK_SETTINGS_H
