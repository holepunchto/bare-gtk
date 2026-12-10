#ifndef BARE_GTK_FRAME_CLOCK_H
#define BARE_GTK_FRAME_CLOCK_H

#include <assert.h>
#include <js.h>

#include <gtk/gtk.h>

#include "bridging.h"

enum {
  bare_gtk_frame_clock_event_after_paint = 1 << 0,
  bare_gtk_frame_clock_event_update = 1 << 1,
};

static void
bare_gtk_frame_clock__on_update(GdkFrameClock *clock, gpointer data) {
  bare_gtk__emit(data, clock, "update", 0, NULL);
}

static void
bare_gtk_frame_clock__on_after_paint(GdkFrameClock *clock, gpointer data) {
  bare_gtk__emit(data, clock, "afterPaint", 0, NULL);
}

static const bare_gtk_signal_t bare_gtk_frame_clock_signals[] = {
  {bare_gtk_frame_clock_event_after_paint, "after-paint", G_CALLBACK(bare_gtk_frame_clock__on_after_paint)},
  {bare_gtk_frame_clock_event_update, "update", G_CALLBACK(bare_gtk_frame_clock__on_update)},
};

static js_value_t *
bare_gtk_frame_clock_begin_updating(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  GdkFrameClock *clock;
  err = bare_gobject_read_type(env, state->registry, argv[0], "clock", GDK_TYPE_FRAME_CLOCK, (gpointer *) &clock);
  if (err < 0) return NULL;

  gdk_frame_clock_begin_updating(clock);

  return NULL;
}

static js_value_t *
bare_gtk_frame_clock_end_updating(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  GdkFrameClock *clock;
  err = bare_gobject_read_type(env, state->registry, argv[0], "clock", GDK_TYPE_FRAME_CLOCK, (gpointer *) &clock);
  if (err < 0) return NULL;

  gdk_frame_clock_end_updating(clock);

  return NULL;
}

static js_value_t *
bare_gtk_frame_clock_get_frame_counter(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  GdkFrameClock *clock;
  err = bare_gobject_read_type(env, state->registry, argv[0], "clock", GDK_TYPE_FRAME_CLOCK, (gpointer *) &clock);
  if (err < 0) return NULL;

  js_value_t *result;
  err = js_create_int64(env, gdk_frame_clock_get_frame_counter(clock), &result);
  assert(err == 0);

  return result;
}

// In microseconds, on the monotonic clock.
static js_value_t *
bare_gtk_frame_clock_get_frame_time(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  GdkFrameClock *clock;
  err = bare_gobject_read_type(env, state->registry, argv[0], "clock", GDK_TYPE_FRAME_CLOCK, (gpointer *) &clock);
  if (err < 0) return NULL;

  js_value_t *result;
  err = js_create_int64(env, gdk_frame_clock_get_frame_time(clock), &result);
  assert(err == 0);

  return result;
}

#endif // BARE_GTK_FRAME_CLOCK_H
