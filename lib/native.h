#ifndef BARE_GTK_NATIVE_H
#define BARE_GTK_NATIVE_H

#include <assert.h>
#include <js.h>

#include <gtk/gtk.h>

#include "bridging.h"

static js_value_t *
bare_gtk_native_get_surface(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  GtkNative *native;
  err = bare_gobject_read_type(env, state->registry, argv[0], "native", GTK_TYPE_NATIVE, (gpointer *) &native);
  if (err < 0) return NULL;

  return bare_gtk__create_tag(env, state, gtk_native_get_surface(native));
}

static js_value_t *
bare_gtk_native_get_surface_transform(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  GtkNative *native;
  err = bare_gobject_read_type(env, state->registry, argv[0], "native", GTK_TYPE_NATIVE, (gpointer *) &native);
  if (err < 0) return NULL;

  double x, y;
  gtk_native_get_surface_transform(native, &x, &y);

  return bare_gtk__create_numbers(env, 2, (const char *[]) {"x", "y"}, (const double[]) {x, y});
}

#endif // BARE_GTK_NATIVE_H
