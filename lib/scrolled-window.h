#ifndef BARE_GTK_SCROLLED_WINDOW_H
#define BARE_GTK_SCROLLED_WINDOW_H

#include <assert.h>
#include <js.h>

#include <gtk/gtk.h>

#include "bridging.h"

static js_value_t *
bare_gtk_scrolled_window_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  GtkWidget *window = gtk_scrolled_window_new();

  js_value_t *result;
  err = js_create_uint32(env, bare_gobject_tag(state->registry, window), &result);
  assert(err == 0);

  return result;
}

static js_value_t *
bare_gtk_scrolled_window_child(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  GtkScrolledWindow *window;
  err = bare_gobject_read_type(env, state->registry, argv[0], "window", GTK_TYPE_SCROLLED_WINDOW, (gpointer *) &window);
  if (err < 0) return NULL;

  if (argc == 1) {
    GtkWidget *child = gtk_scrolled_window_get_child(window);

    js_value_t *result;

    if (child == NULL) {
      err = js_get_null(env, &result);
      assert(err == 0);
    } else {
      err = js_create_uint32(env, bare_gobject_tag(state->registry, child), &result);
      assert(err == 0);
    }

    return result;
  }

  js_value_type_t type;
  err = js_typeof(env, argv[1], &type);
  assert(err == 0);

  if (type == js_null) {
    gtk_scrolled_window_set_child(window, NULL);

    return NULL;
  }

  GtkWidget *child;
  err = bare_gobject_read_type(env, state->registry, argv[1], "child", GTK_TYPE_WIDGET, (gpointer *) &child);
  if (err < 0) return NULL;

  gtk_scrolled_window_set_child(window, child);

  return NULL;
}

static js_value_t *
bare_gtk_scrolled_window_policy(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 3;
  js_value_t *argv[3];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 2 || argc == 3);

  GtkScrolledWindow *window;
  err = bare_gobject_read_type(env, state->registry, argv[0], "window", GTK_TYPE_SCROLLED_WINDOW, (gpointer *) &window);
  if (err < 0) return NULL;

  bool horizontal;
  err = bare_gtk__read_bool(env, argv[1], "horizontal", &horizontal);
  if (err < 0) return NULL;

  const char *property = horizontal ? "hscrollbar-policy" : "vscrollbar-policy";

  if (argc == 2) {
    GtkPolicyType policy;
    g_object_get(window, property, &policy, NULL);

    js_value_t *result;
    err = js_create_uint32(env, policy, &result);
    assert(err == 0);

    return result;
  }

  uint32_t policy;
  err = bare_gtk__read_uint32(env, argv[2], horizontal ? "hscrollbarPolicy" : "vscrollbarPolicy", &policy);
  if (err < 0) return NULL;

  g_object_set(window, property, (GtkPolicyType) policy, NULL);

  return NULL;
}

static js_value_t *
bare_gtk_scrolled_window_adjustment(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 3;
  js_value_t *argv[3];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 2 || argc == 3);

  GtkScrolledWindow *window;
  err = bare_gobject_read_type(env, state->registry, argv[0], "window", GTK_TYPE_SCROLLED_WINDOW, (gpointer *) &window);
  if (err < 0) return NULL;

  bool horizontal;
  err = bare_gtk__read_bool(env, argv[1], "horizontal", &horizontal);
  if (err < 0) return NULL;

  if (argc == 2) {
    GtkAdjustment *adjustment = horizontal
      ? gtk_scrolled_window_get_hadjustment(window)
      : gtk_scrolled_window_get_vadjustment(window);

    js_value_t *result;
    err = js_create_uint32(env, bare_gobject_tag(state->registry, adjustment), &result);
    assert(err == 0);

    return result;
  }

  GtkAdjustment *adjustment;
  err = bare_gtk__read_type_or_null(env, state->registry, argv[2], horizontal ? "hadjustment" : "vadjustment", GTK_TYPE_ADJUSTMENT, (gpointer *) &adjustment);
  if (err < 0) return NULL;

  if (horizontal) gtk_scrolled_window_set_hadjustment(window, adjustment);
  else gtk_scrolled_window_set_vadjustment(window, adjustment);

  return NULL;
}

#endif // BARE_GTK_SCROLLED_WINDOW_H
