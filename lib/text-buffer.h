#ifndef BARE_GTK_TEXT_BUFFER_H
#define BARE_GTK_TEXT_BUFFER_H

#include <assert.h>
#include <js.h>
#include <utf.h>

#include <gtk/gtk.h>

#include "bridging.h"

enum {
  bare_gtk_text_buffer_event_changed = 1 << 0,
  bare_gtk_text_buffer_event_notify_cursor_position = 1 << 1,
  bare_gtk_text_buffer_event_insert_text = 1 << 2,
  bare_gtk_text_buffer_event_delete_range = 1 << 3,
};

static void
bare_gtk_text_buffer__on_changed(GtkTextBuffer *buffer, gpointer data) {
  bare_gtk__emit(data, buffer, "changed", 0, NULL);
}

BARE_GTK_NOTIFY(bare_gtk_text_buffer__on_notify_cursor_position, "notify::cursorPosition")

// A `GtkTextIter` has no identity, so it crosses as its offset.
static void
bare_gtk_text_buffer__on_insert_text(GtkTextBuffer *buffer, GtkTextIter *location, const char *text, int len, gpointer data) {
  bare_gtk__emitf(data, buffer, "insertText", "isi", gtk_text_iter_get_offset(location), text, len);
}

static void
bare_gtk_text_buffer__on_delete_range(GtkTextBuffer *buffer, GtkTextIter *start, GtkTextIter *end, gpointer data) {
  bare_gtk__emitf(data, buffer, "deleteRange", "ii", gtk_text_iter_get_offset(start), gtk_text_iter_get_offset(end));
}

static const bare_gtk_signal_t bare_gtk_text_buffer_signals[] = {
  {bare_gtk_text_buffer_event_changed, "changed", G_CALLBACK(bare_gtk_text_buffer__on_changed)},
  {bare_gtk_text_buffer_event_notify_cursor_position, "notify::cursor-position", G_CALLBACK(bare_gtk_text_buffer__on_notify_cursor_position)},
  {bare_gtk_text_buffer_event_insert_text, "insert-text", G_CALLBACK(bare_gtk_text_buffer__on_insert_text)},
  {bare_gtk_text_buffer_event_delete_range, "delete-range", G_CALLBACK(bare_gtk_text_buffer__on_delete_range)},
};

// A new buffer is not floating, so the registry takes its own reference and the
// one from this call is dropped.
static js_value_t *
bare_gtk_text_buffer_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  GtkTextTagTable *table;
  err = bare_gtk__read_type_or_null(env, state->registry, argv[0], "table", GTK_TYPE_TEXT_TAG_TABLE, (gpointer *) &table);
  if (err < 0) return NULL;

  GtkTextBuffer *buffer = gtk_text_buffer_new(table);

  js_value_t *result;
  err = js_create_uint32(env, bare_gobject_tag(state->registry, buffer), &result);
  assert(err == 0);

  g_object_unref(buffer);

  return result;
}

static js_value_t *
bare_gtk_text_buffer_text(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  GtkTextBuffer *buffer;
  err = bare_gobject_read_type(env, state->registry, argv[0], "buffer", GTK_TYPE_TEXT_BUFFER, (gpointer *) &buffer);
  if (err < 0) return NULL;

  js_value_t *result = NULL;

  if (argc == 1) {
    GtkTextIter start;
    GtkTextIter end;

    gtk_text_buffer_get_bounds(buffer, &start, &end);

    char *text = gtk_text_buffer_get_text(buffer, &start, &end, FALSE);

    err = js_create_string_utf8(env, (const utf8_t *) text, (size_t) -1, &result);
    assert(err == 0);

    g_free(text);
  } else {
    char *text;
    err = bare_gtk__read_string(env, argv[1], "text", &text);
    if (err < 0) return NULL;

    gtk_text_buffer_set_text(buffer, text, -1);

    g_free(text);
  }

  return result;
}

static js_value_t *
bare_gtk_text_buffer_get_selection_bounds(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  GtkTextBuffer *buffer;
  err = bare_gobject_read_type(env, state->registry, argv[0], "buffer", GTK_TYPE_TEXT_BUFFER, (gpointer *) &buffer);
  if (err < 0) return NULL;

  GtkTextIter start;
  GtkTextIter end;

  bool result = gtk_text_buffer_get_selection_bounds(buffer, &start, &end);

  return bare_gtk__create_selection_bounds(env, result, "start", gtk_text_iter_get_offset(&start), "end", gtk_text_iter_get_offset(&end));
}

static js_value_t *
bare_gtk_text_buffer_select_range(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 3;
  js_value_t *argv[3];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 3);

  GtkTextBuffer *buffer;
  err = bare_gobject_read_type(env, state->registry, argv[0], "buffer", GTK_TYPE_TEXT_BUFFER, (gpointer *) &buffer);
  if (err < 0) return NULL;

  int32_t ins_offset;
  err = bare_gtk__read_int32(env, argv[1], "ins", &ins_offset);
  if (err < 0) return NULL;

  int32_t bound_offset;
  err = bare_gtk__read_int32(env, argv[2], "bound", &bound_offset);
  if (err < 0) return NULL;

  GtkTextIter ins;
  GtkTextIter bound;

  gtk_text_buffer_get_iter_at_offset(buffer, &ins, ins_offset);
  gtk_text_buffer_get_iter_at_offset(buffer, &bound, bound_offset);

  gtk_text_buffer_select_range(buffer, &ins, &bound);

  return NULL;
}

static js_value_t *
bare_gtk_text_buffer_cursor_position(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  GtkTextBuffer *buffer;
  err = bare_gobject_read_type(env, state->registry, argv[0], "buffer", GTK_TYPE_TEXT_BUFFER, (gpointer *) &buffer);
  if (err < 0) return NULL;

  int position;
  g_object_get(buffer, "cursor-position", &position, NULL);

  js_value_t *result;
  err = js_create_int32(env, position, &result);
  assert(err == 0);

  return result;
}

#endif // BARE_GTK_TEXT_BUFFER_H
