#ifndef BARE_GTK_SWITCH_H
#define BARE_GTK_SWITCH_H

#include <assert.h>
#include <js.h>

#include <gtk/gtk.h>

#include "bridging.h"

enum {
  bare_gtk_switch_event_notify_active = 1 << 8,
};

// This fires whoever changed the property, including the program itself. A
// controlled switch has to tell those apart in the layers above.
BARE_GTK_NOTIFY(bare_gtk_switch__on_notify_active, "notify::active")

static const bare_gtk_signal_t bare_gtk_switch_signals[] = {
  {bare_gtk_switch_event_notify_active, "notify::active", G_CALLBACK(bare_gtk_switch__on_notify_active)},
};

static js_value_t *
bare_gtk_switch_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  GtkWidget *handle = gtk_switch_new();

  js_value_t *result;
  err = js_create_uint32(env, bare_gobject_tag(state->registry, handle), &result);
  assert(err == 0);

  return result;
}

static js_value_t *
bare_gtk_switch_active(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  GtkSwitch *handle;
  err = bare_gobject_read_type(env, state->registry, argv[0], "switch", GTK_TYPE_SWITCH, (gpointer *) &handle);
  if (err < 0) return NULL;

  js_value_t *result = NULL;

  if (argc == 1) {
    err = js_get_boolean(env, gtk_switch_get_active(handle), &result);
    assert(err == 0);
  } else {
    bool active;
    err = bare_gtk__read_bool(env, argv[1], "active", &active);
    if (err < 0) return NULL;

    gtk_switch_set_active(handle, active);
  }

  return result;
}

#endif // BARE_GTK_SWITCH_H
