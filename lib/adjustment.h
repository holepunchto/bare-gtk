#ifndef BARE_GTK_ADJUSTMENT_H
#define BARE_GTK_ADJUSTMENT_H

#include <assert.h>
#include <js.h>

#include <gtk/gtk.h>

#include "bridging.h"

enum {
  bare_gtk_adjustment_event_value_changed = 1 << 0,
};

static void
bare_gtk_adjustment__on_value_changed(GtkAdjustment *adjustment, gpointer data) {
  bare_gtk__emit(data, adjustment, "valueChanged", 0, NULL);
}

static const bare_gtk_signal_t bare_gtk_adjustment_signals[] = {
  {bare_gtk_adjustment_event_value_changed, "value-changed", G_CALLBACK(bare_gtk_adjustment__on_value_changed)},
};

static js_value_t *
bare_gtk_adjustment_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 6;
  js_value_t *argv[6];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 6);

  static const char *const names[] = {"value", "lower", "upper", "stepIncrement", "pageIncrement", "pageSize"};

  double values[6];

  for (size_t i = 0; i < 6; i++) {
    err = bare_gtk__read_double(env, argv[i], names[i], &values[i]);
    if (err < 0) return NULL;
  }

  GtkAdjustment *adjustment = gtk_adjustment_new(values[0], values[1], values[2], values[3], values[4], values[5]);

  js_value_t *result;
  err = js_create_uint32(env, bare_gobject_tag(state->registry, adjustment), &result);
  assert(err == 0);

  return result;
}

static js_value_t *
bare_gtk_adjustment_value(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  GtkAdjustment *adjustment;
  err = bare_gobject_read_type(env, state->registry, argv[0], "adjustment", GTK_TYPE_ADJUSTMENT, (gpointer *) &adjustment);
  if (err < 0) return NULL;

  if (argc == 1) {
    js_value_t *result;
    err = js_create_double(env, gtk_adjustment_get_value(adjustment), &result);
    assert(err == 0);

    return result;
  }

  double value;
  err = bare_gtk__read_double(env, argv[1], "value", &value);
  if (err < 0) return NULL;

  gtk_adjustment_set_value(adjustment, value);

  return NULL;
}

static js_value_t *
bare_gtk_adjustment_upper(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  GtkAdjustment *adjustment;
  err = bare_gobject_read_type(env, state->registry, argv[0], "adjustment", GTK_TYPE_ADJUSTMENT, (gpointer *) &adjustment);
  if (err < 0) return NULL;

  if (argc == 1) {
    js_value_t *result;
    err = js_create_double(env, gtk_adjustment_get_upper(adjustment), &result);
    assert(err == 0);

    return result;
  }

  double upper;
  err = bare_gtk__read_double(env, argv[1], "upper", &upper);
  if (err < 0) return NULL;

  gtk_adjustment_set_upper(adjustment, upper);

  return NULL;
}

#endif // BARE_GTK_ADJUSTMENT_H
