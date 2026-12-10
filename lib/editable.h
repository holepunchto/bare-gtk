#ifndef BARE_GTK_EDITABLE_H
#define BARE_GTK_EDITABLE_H

#include <assert.h>
#include <js.h>
#include <utf.h>

#include <gtk/gtk.h>

#include "bridging.h"

// `GtkEditable` is an interface that an entry implements and a text view does
// not. Its signals are bits 8 to 11, so a class that implements it starts its
// own at 12.
enum {
  bare_gtk_editable_event_changed = 1 << 8,
  bare_gtk_editable_event_notify_cursor_position = 1 << 9,
  bare_gtk_editable_event_insert_text = 1 << 10,
  bare_gtk_editable_event_delete_text = 1 << 11,
};

static void
bare_gtk_editable__on_changed(GtkEditable *editable, gpointer data) {
  bare_gtk__emit(data, editable, "changed", 0, NULL);
}

BARE_GTK_NOTIFY(bare_gtk_editable__on_notify_cursor_position, "notify::cursorPosition")

static void
bare_gtk_editable__on_insert_text(GtkEditable *editable, const char *text, int length, int *position, gpointer data) {
  bare_gtk__emitf(data, editable, "insertText", "sii", text, length, *position);
}

static void
bare_gtk_editable__on_delete_text(GtkEditable *editable, int start, int end, gpointer data) {
  bare_gtk__emitf(data, editable, "deleteText", "ii", start, end);
}

static const bare_gtk_signal_t bare_gtk_editable_signals[] = {
  {bare_gtk_editable_event_changed, "changed", G_CALLBACK(bare_gtk_editable__on_changed)},
  {bare_gtk_editable_event_notify_cursor_position, "notify::cursor-position", G_CALLBACK(bare_gtk_editable__on_notify_cursor_position)},
  {bare_gtk_editable_event_insert_text, "insert-text", G_CALLBACK(bare_gtk_editable__on_insert_text)},
  {bare_gtk_editable_event_delete_text, "delete-text", G_CALLBACK(bare_gtk_editable__on_delete_text)},
};

static js_value_t *
bare_gtk_editable_text(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  GtkEditable *editable;
  err = bare_gobject_read_type(env, state->registry, argv[0], "editable", GTK_TYPE_EDITABLE, (gpointer *) &editable);
  if (err < 0) return NULL;

  js_value_t *result = NULL;

  if (argc == 1) {
    const char *text = gtk_editable_get_text(editable);

    err = js_create_string_utf8(env, (const utf8_t *) (text == NULL ? "" : text), (size_t) -1, &result);
    assert(err == 0);
  } else {
    char *text;
    err = bare_gtk__read_string(env, argv[1], "text", &text);
    if (err < 0) return NULL;

    gtk_editable_set_text(editable, text);

    g_free(text);
  }

  return result;
}

static js_value_t *
bare_gtk_editable_editable(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  GtkEditable *editable;
  err = bare_gobject_read_type(env, state->registry, argv[0], "editable", GTK_TYPE_EDITABLE, (gpointer *) &editable);
  if (err < 0) return NULL;

  js_value_t *result = NULL;

  if (argc == 1) {
    err = js_get_boolean(env, gtk_editable_get_editable(editable), &result);
    assert(err == 0);
  } else {
    bool value;
    err = bare_gtk__read_bool(env, argv[1], "editable", &value);
    if (err < 0) return NULL;

    gtk_editable_set_editable(editable, value);
  }

  return result;
}

static js_value_t *
bare_gtk_editable_xalign(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  GtkEditable *editable;
  err = bare_gobject_read_type(env, state->registry, argv[0], "editable", GTK_TYPE_EDITABLE, (gpointer *) &editable);
  if (err < 0) return NULL;

  js_value_t *result = NULL;

  if (argc == 1) {
    err = js_create_double(env, gtk_editable_get_alignment(editable), &result);
    assert(err == 0);
  } else {
    double xalign;
    err = bare_gtk__read_double(env, argv[1], "xalign", &xalign);
    if (err < 0) return NULL;

    gtk_editable_set_alignment(editable, (float) xalign);
  }

  return result;
}

static js_value_t *
bare_gtk_editable_get_selection_bounds(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  GtkEditable *editable;
  err = bare_gobject_read_type(env, state->registry, argv[0], "editable", GTK_TYPE_EDITABLE, (gpointer *) &editable);
  if (err < 0) return NULL;

  int start_pos;
  int end_pos;

  bool result = gtk_editable_get_selection_bounds(editable, &start_pos, &end_pos);

  return bare_gtk__create_selection_bounds(env, result, "startPos", start_pos, "endPos", end_pos);
}

static js_value_t *
bare_gtk_editable_select_region(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 3;
  js_value_t *argv[3];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 3);

  GtkEditable *editable;
  err = bare_gobject_read_type(env, state->registry, argv[0], "editable", GTK_TYPE_EDITABLE, (gpointer *) &editable);
  if (err < 0) return NULL;

  int32_t start;
  err = bare_gtk__read_int32(env, argv[1], "start", &start);
  if (err < 0) return NULL;

  int32_t end;
  err = bare_gtk__read_int32(env, argv[2], "end", &end);
  if (err < 0) return NULL;

  gtk_editable_select_region(editable, start, end);

  return NULL;
}

static js_value_t *
bare_gtk_editable_position(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  GtkEditable *editable;
  err = bare_gobject_read_type(env, state->registry, argv[0], "editable", GTK_TYPE_EDITABLE, (gpointer *) &editable);
  if (err < 0) return NULL;

  js_value_t *result = NULL;

  if (argc == 1) {
    err = js_create_int32(env, gtk_editable_get_position(editable), &result);
    assert(err == 0);
  } else {
    int32_t position;
    err = bare_gtk__read_int32(env, argv[1], "position", &position);
    if (err < 0) return NULL;

    gtk_editable_set_position(editable, position);
  }

  return result;
}

#endif // BARE_GTK_EDITABLE_H
