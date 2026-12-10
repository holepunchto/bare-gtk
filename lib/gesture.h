#ifndef BARE_GTK_GESTURE_H
#define BARE_GTK_GESTURE_H

#include <assert.h>
#include <js.h>

#include <gtk/gtk.h>

#include "bridging.h"

enum {
  bare_gtk_gesture_event_cancel = 1 << 0,
};

static void
bare_gtk_gesture__on_cancel(GtkGesture *gesture, GdkEventSequence *sequence, gpointer data) {
  int err;

  bare_gtk_state_t *state = data;

  js_env_t *env = state->env;

  if (!bare_gtk__can_call(env)) return;

  js_handle_scope_t *scope;
  err = js_open_handle_scope(env, &scope);
  assert(err == 0);

  // A tag is only given out to a wrapper that claims it, or the registry would
  // keep the sequence for good.
  if (bare_gobject_lookup(env, state->registry, gesture)) {
    js_value_t *argv[1];

    if (sequence) {
      err = js_create_uint32(env, bare_gobject_tag_boxed(state->registry, GDK_TYPE_EVENT_SEQUENCE, sequence), &argv[0]);
    } else {
      err = js_get_null(env, &argv[0]);
    }

    assert(err == 0);

    bare_gtk__call_method(state, gesture, "_oncancel", 1, argv);
  }

  err = js_close_handle_scope(env, scope);
  assert(err == 0);
}

static const bare_gtk_signal_t bare_gtk_gesture_signals[] = {
  {bare_gtk_gesture_event_cancel, "cancel", G_CALLBACK(bare_gtk_gesture__on_cancel)},
};

static js_value_t *
bare_gtk_gesture_set_state(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 2);

  GtkGesture *gesture;
  err = bare_gobject_read_type(env, state->registry, argv[0], "gesture", GTK_TYPE_GESTURE, (gpointer *) &gesture);
  if (err < 0) return NULL;

  uint32_t sequence_state;
  err = bare_gtk__read_uint32(env, argv[1], "state", &sequence_state);
  if (err < 0) return NULL;

  js_value_t *result;
  err = js_get_boolean(env, gtk_gesture_set_state(gesture, sequence_state), &result);
  assert(err == 0);

  return result;
}

static js_value_t *
bare_gtk_gesture_single_button(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  GtkGestureSingle *gesture;
  err = bare_gobject_read_type(env, state->registry, argv[0], "gesture", GTK_TYPE_GESTURE_SINGLE, (gpointer *) &gesture);
  if (err < 0) return NULL;

  if (argc == 1) {
    js_value_t *result;
    err = js_create_uint32(env, gtk_gesture_single_get_button(gesture), &result);
    assert(err == 0);

    return result;
  }

  uint32_t button;
  err = bare_gtk__read_uint32(env, argv[1], "button", &button);
  if (err < 0) return NULL;

  gtk_gesture_single_set_button(gesture, button);

  return NULL;
}

#endif // BARE_GTK_GESTURE_H
