#ifndef BARE_GTK_WINDOW_H
#define BARE_GTK_WINDOW_H

#include <assert.h>
#include <js.h>
#include <utf.h>

#include <gtk/gtk.h>

#include "bridging.h"

// A subclass starts its own events at bit 16.
enum {
  bare_gtk_window_event_close_request = 1 << 8,
};

static gboolean
bare_gtk_window__on_close_request(GtkWindow *window, gpointer data) {
  return bare_gtk__answer_boolean(data, window, "_closerequest", FALSE);
}

static const bare_gtk_signal_t bare_gtk_window_signals[] = {
  {bare_gtk_window_event_close_request, "close-request", G_CALLBACK(bare_gtk_window__on_close_request)},
};

static js_value_t *
bare_gtk_window_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  js_value_t *result;
  err = js_create_uint32(env, bare_gobject_tag(state->registry, gtk_window_new()), &result);
  assert(err == 0);

  return result;
}

static bool
bare_gtk_window__is_toplevel(GListModel *toplevels, GtkWindow *window) {
  bool toplevel = false;

  for (guint i = 0, n = g_list_model_get_n_items(toplevels); i < n && !toplevel; i++) {
    gpointer item = g_list_model_get_item(toplevels, i);

    toplevel = item == window;

    g_object_unref(item);
  }

  return toplevel;
}

// GTK 4 lets go of a window when it is destroyed by taking it off the list of
// toplevels. It only disposes of the window once the last reference to it is
// gone, which the wrapper holds, so leaving the list is what releases it. What
// GTK does on `destroy`, such as destroying the dialogs that go with the
// window, waits for the window to be disposed of, so that is done here, as it
// would be in C.
static void
bare_gtk_window__on_toplevels_changed(GListModel *toplevels, guint position, guint removed, guint added, gpointer data) {
  bare_gtk_state_t *state = data;

  if (removed == 0) return;

  g_autoptr(GPtrArray) destroyed = g_ptr_array_new_with_free_func(g_object_unref);

  GHashTableIter iter;
  gpointer window;
  gpointer wrapper;

  g_hash_table_iter_init(&iter, state->windows);

  while (g_hash_table_iter_next(&iter, &window, &wrapper)) {
    if (bare_gtk_window__is_toplevel(toplevels, window)) continue;

    int err = js_delete_reference(state->env, wrapper);
    assert(err == 0);

    g_ptr_array_add(destroyed, g_object_ref(window));

    g_hash_table_iter_remove(&iter);
  }

  // Disposing of a window can destroy others, which changes the list again.
  for (guint i = 0; i < destroyed->len; i++) {
    g_object_run_dispose(g_ptr_array_index(destroyed, i));
  }
}

// GTK keeps a window until it is destroyed, so its wrapper is kept until then
// too, and with it the listeners and answers of the window.
static js_value_t *
bare_gtk_window_retain(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 2);

  GtkWindow *window;
  err = bare_gobject_read_type(env, state->registry, argv[0], "window", GTK_TYPE_WINDOW, (gpointer *) &window);
  if (err < 0) return NULL;

  GListModel *toplevels = gtk_window_get_toplevels();

  // A window that has been destroyed has left the list for good.
  if (!bare_gtk_window__is_toplevel(toplevels, window)) return NULL;

  if (state->toplevels_changed == 0) {
    state->toplevels_changed = g_signal_connect(toplevels, "items-changed", G_CALLBACK(bare_gtk_window__on_toplevels_changed), state);
  }

  js_ref_t *wrapper;
  err = js_create_reference(env, argv[1], 1, &wrapper);
  assert(err == 0);

  g_hash_table_insert(state->windows, window, wrapper);

  return NULL;
}

static js_value_t *
bare_gtk_window_destroy(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  GtkWindow *window;
  err = bare_gobject_read_type(env, state->registry, argv[0], "window", GTK_TYPE_WINDOW, (gpointer *) &window);
  if (err < 0) return NULL;

  gtk_window_destroy(window);

  return NULL;
}

static js_value_t *
bare_gtk_window_close(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  GtkWindow *window;
  err = bare_gobject_read_type(env, state->registry, argv[0], "window", GTK_TYPE_WINDOW, (gpointer *) &window);
  if (err < 0) return NULL;

  gtk_window_close(window);

  return NULL;
}

static js_value_t *
bare_gtk_window_present(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  GtkWindow *window;
  err = bare_gobject_read_type(env, state->registry, argv[0], "window", GTK_TYPE_WINDOW, (gpointer *) &window);
  if (err < 0) return NULL;

  gtk_window_present(window);

  return NULL;
}

static js_value_t *
bare_gtk_window_is_active(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  GtkWindow *window;
  err = bare_gobject_read_type(env, state->registry, argv[0], "window", GTK_TYPE_WINDOW, (gpointer *) &window);
  if (err < 0) return NULL;

  js_value_t *result;
  err = js_get_boolean(env, gtk_window_is_active(window), &result);
  assert(err == 0);

  return result;
}

static js_value_t *
bare_gtk_window_title(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  GtkWindow *window;
  err = bare_gobject_read_type(env, state->registry, argv[0], "window", GTK_TYPE_WINDOW, (gpointer *) &window);
  if (err < 0) return NULL;

  js_value_t *result = NULL;

  if (argc == 1) {
    const char *title = gtk_window_get_title(window);

    if (title) {
      err = js_create_string_utf8(env, (const utf8_t *) title, (size_t) -1, &result);
      assert(err == 0);
    } else {
      err = js_get_null(env, &result);
      assert(err == 0);
    }
  } else {
    char *title;
    err = bare_gtk__read_string_or_null(env, argv[1], "title", &title);
    if (err < 0) return NULL;

    gtk_window_set_title(window, title);

    g_free(title);
  }

  return result;
}

#define V(name, property, key) \
  static js_value_t * \
  name(js_env_t *env, js_callback_info_t *info) { \
    int err; \
\
    size_t argc = 2; \
    js_value_t *argv[2]; \
\
    bare_gtk_state_t *state; \
    err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state); \
    assert(err == 0); \
\
    assert(argc == 1 || argc == 2); \
\
    GtkWindow *window; \
    err = bare_gobject_read_type(env, state->registry, argv[0], "window", GTK_TYPE_WINDOW, (gpointer *) &window); \
    if (err < 0) return NULL; \
\
    js_value_t *result = NULL; \
\
    if (argc == 1) { \
      int value; \
      g_object_get(window, property, &value, NULL); \
\
      err = js_create_int32(env, value, &result); \
      assert(err == 0); \
    } else { \
      int32_t value; \
      err = bare_gtk__read_int32(env, argv[1], key, &value); \
      if (err < 0) return NULL; \
\
      g_object_set(window, property, (int) value, NULL); \
    } \
\
    return result; \
  }

V(bare_gtk_window_default_width, "default-width", "defaultWidth")
V(bare_gtk_window_default_height, "default-height", "defaultHeight")
#undef V

static js_value_t *
bare_gtk_window_child(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  GtkWindow *window;
  err = bare_gobject_read_type(env, state->registry, argv[0], "window", GTK_TYPE_WINDOW, (gpointer *) &window);
  if (err < 0) return NULL;

  js_value_t *result = NULL;

  if (argc == 1) {
    result = bare_gtk__create_tag(env, state, gtk_window_get_child(window));
  } else {
    bool is;
    err = js_is_null(env, argv[1], &is);
    assert(err == 0);

    GtkWidget *child = NULL;

    if (!is) {
      err = bare_gobject_read_type(env, state->registry, argv[1], "child", GTK_TYPE_WIDGET, (gpointer *) &child);
      if (err < 0) return NULL;
    }

    gtk_window_set_child(window, child);
  }

  return result;
}

#endif // BARE_GTK_WINDOW_H
