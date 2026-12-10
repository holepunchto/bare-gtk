#ifndef BARE_GTK_CLIPBOARD_H
#define BARE_GTK_CLIPBOARD_H

#include <assert.h>
#include <js.h>

#include <gtk/gtk.h>

#include "bridging.h"

typedef struct {
  bare_gtk_state_t *state;
  js_deferred_t *deferred;
} bare_gtk_clipboard_read_t;

static void
bare_gtk_clipboard__on_read_text(GObject *source, GAsyncResult *result, gpointer data) {
  int err;

  bare_gtk_clipboard_read_t *read = data;

  js_env_t *env = read->state->env;

  GError *error = NULL;

  char *text = gdk_clipboard_read_text_finish(GDK_CLIPBOARD(source), result, &error);

  js_handle_scope_t *scope;
  err = js_open_handle_scope(env, &scope);
  assert(err == 0);

  if (error) {
    err = js_reject_deferred(env, read->deferred, bare_gtk__create_error(env, error));
    assert(err == 0);

    g_error_free(error);
  } else {
    js_value_t *value;

    if (text == NULL) {
      err = js_get_null(env, &value);
    } else {
      err = js_create_string_utf8(env, (const utf8_t *) text, (size_t) -1, &value);
    }

    assert(err == 0);

    err = js_resolve_deferred(env, read->deferred, value);
    assert(err == 0);
  }

  err = js_close_handle_scope(env, scope);
  assert(err == 0);

  g_free(text);
  g_free(read);
}

static js_value_t *
bare_gtk_clipboard_read_text_async(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 2);

  GdkClipboard *clipboard;
  err = bare_gobject_read_type(env, state->registry, argv[0], "clipboard", GDK_TYPE_CLIPBOARD, (gpointer *) &clipboard);
  if (err < 0) return NULL;

  GCancellable *cancellable;
  err = bare_gtk__read_type_or_null(env, state->registry, argv[1], "cancellable", G_TYPE_CANCELLABLE, (gpointer *) &cancellable);
  if (err < 0) return NULL;

  bare_gtk_clipboard_read_t *read = g_new(bare_gtk_clipboard_read_t, 1);

  read->state = state;

  js_value_t *promise;
  err = js_create_promise(env, &read->deferred, &promise);
  assert(err == 0);

  gdk_clipboard_read_text_async(clipboard, cancellable, bare_gtk_clipboard__on_read_text, read);

  return promise;
}

static js_value_t *
bare_gtk_clipboard_set_text(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 2);

  GdkClipboard *clipboard;
  err = bare_gobject_read_type(env, state->registry, argv[0], "clipboard", GDK_TYPE_CLIPBOARD, (gpointer *) &clipboard);
  if (err < 0) return NULL;

  char *text;
  err = bare_gtk__read_string(env, argv[1], "text", &text);
  if (err < 0) return NULL;

  gdk_clipboard_set_text(clipboard, text);

  g_free(text);

  return NULL;
}

static js_value_t *
bare_gtk_clipboard_formats(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  GdkClipboard *clipboard;
  err = bare_gobject_read_type(env, state->registry, argv[0], "clipboard", GDK_TYPE_CLIPBOARD, (gpointer *) &clipboard);
  if (err < 0) return NULL;

  js_value_t *result;
  err = js_create_uint32(env, bare_gobject_tag_boxed(state->registry, GDK_TYPE_CONTENT_FORMATS, gdk_clipboard_get_formats(clipboard)), &result);
  assert(err == 0);

  return result;
}

#endif // BARE_GTK_CLIPBOARD_H
