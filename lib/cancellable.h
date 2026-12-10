#ifndef BARE_GTK_CANCELLABLE_H
#define BARE_GTK_CANCELLABLE_H

#include <assert.h>
#include <gio/gio.h>
#include <js.h>

#include "bridging.h"

static js_value_t *
bare_gtk_cancellable_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  GCancellable *cancellable = g_cancellable_new();

  js_value_t *result;
  err = js_create_uint32(env, bare_gobject_tag(state->registry, cancellable), &result);
  assert(err == 0);

  g_object_unref(cancellable);

  return result;
}

static js_value_t *
bare_gtk_cancellable_cancel(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  GCancellable *cancellable;
  err = bare_gobject_read_type(env, state->registry, argv[0], "cancellable", G_TYPE_CANCELLABLE, (gpointer *) &cancellable);
  if (err < 0) return NULL;

  g_cancellable_cancel(cancellable);

  return NULL;
}

static js_value_t *
bare_gtk_cancellable_is_cancelled(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  GCancellable *cancellable;
  err = bare_gobject_read_type(env, state->registry, argv[0], "cancellable", G_TYPE_CANCELLABLE, (gpointer *) &cancellable);
  if (err < 0) return NULL;

  js_value_t *result;
  err = js_get_boolean(env, g_cancellable_is_cancelled(cancellable), &result);
  assert(err == 0);

  return result;
}

#endif // BARE_GTK_CANCELLABLE_H
