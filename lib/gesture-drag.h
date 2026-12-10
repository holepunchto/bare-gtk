#ifndef BARE_GTK_GESTURE_DRAG_H
#define BARE_GTK_GESTURE_DRAG_H

#include <assert.h>
#include <js.h>

#include <gtk/gtk.h>

#include "bridging.h"
#include "event-controller.h"

enum {
  bare_gtk_gesture_drag_event_drag_begin = 1 << 8,
  bare_gtk_gesture_drag_event_drag_update = 1 << 9,
  bare_gtk_gesture_drag_event_drag_end = 1 << 10,
};

static void
bare_gtk_gesture_drag__on_drag_begin(GtkGestureDrag *gesture, double start_x, double start_y, gpointer data) {
  bare_gtk__emit(data, gesture, "dragBegin", 2, (const double[]) {start_x, start_y});
}

static void
bare_gtk_gesture_drag__on_drag_update(GtkGestureDrag *gesture, double offset_x, double offset_y, gpointer data) {
  bare_gtk__emit(data, gesture, "dragUpdate", 2, (const double[]) {offset_x, offset_y});
}

static void
bare_gtk_gesture_drag__on_drag_end(GtkGestureDrag *gesture, double offset_x, double offset_y, gpointer data) {
  bare_gtk__emit(data, gesture, "dragEnd", 2, (const double[]) {offset_x, offset_y});
}

static const bare_gtk_signal_t bare_gtk_gesture_drag_signals[] = {
  {bare_gtk_gesture_drag_event_drag_begin, "drag-begin", G_CALLBACK(bare_gtk_gesture_drag__on_drag_begin)},
  {bare_gtk_gesture_drag_event_drag_update, "drag-update", G_CALLBACK(bare_gtk_gesture_drag__on_drag_update)},
  {bare_gtk_gesture_drag_event_drag_end, "drag-end", G_CALLBACK(bare_gtk_gesture_drag__on_drag_end)},
};

static js_value_t *
bare_gtk_gesture_drag_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  GtkGesture *gesture = gtk_gesture_drag_new();

  js_value_t *result;
  err = js_create_uint32(env, bare_gobject_tag(state->registry, gesture), &result);
  assert(err == 0);

  g_object_unref(gesture);

  return result;
}

static js_value_t *
bare_gtk_gesture_drag_get_start_point(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  GtkGestureDrag *gesture;
  err = bare_gobject_read_type(env, state->registry, argv[0], "gesture", GTK_TYPE_GESTURE_DRAG, (gpointer *) &gesture);
  if (err < 0) return NULL;

  double x, y;

  js_value_t *result;

  if (!gtk_gesture_drag_get_start_point(gesture, &x, &y)) {
    err = js_get_null(env, &result);
    assert(err == 0);

    return result;
  }

  return bare_gtk__create_numbers(env, 2, (const char *[]) {"x", "y"}, (const double[]) {x, y});
}

static js_value_t *
bare_gtk_gesture_drag_get_offset(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  GtkGestureDrag *gesture;
  err = bare_gobject_read_type(env, state->registry, argv[0], "gesture", GTK_TYPE_GESTURE_DRAG, (gpointer *) &gesture);
  if (err < 0) return NULL;

  double x, y;

  js_value_t *result;

  if (!gtk_gesture_drag_get_offset(gesture, &x, &y)) {
    err = js_get_null(env, &result);
    assert(err == 0);

    return result;
  }

  return bare_gtk__create_numbers(env, 2, (const char *[]) {"x", "y"}, (const double[]) {x, y});
}

#endif // BARE_GTK_GESTURE_DRAG_H
