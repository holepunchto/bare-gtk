#ifndef BARE_GTK_TEXT_VIEW_H
#define BARE_GTK_TEXT_VIEW_H

#include <assert.h>
#include <js.h>
#include <utf.h>

#include <gtk/gtk.h>

#include "bridging.h"

static js_value_t *
bare_gtk_text_view_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  js_value_t *result;
  err = js_create_uint32(env, bare_gobject_tag(state->registry, gtk_text_view_new()), &result);
  assert(err == 0);

  return result;
}

static js_value_t *
bare_gtk_text_view_buffer(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  GtkTextView *view;
  err = bare_gobject_read_type(env, state->registry, argv[0], "textView", GTK_TYPE_TEXT_VIEW, (gpointer *) &view);
  if (err < 0) return NULL;

  if (argc == 1) return bare_gtk__create_tag(env, state, gtk_text_view_get_buffer(view));

  GtkTextBuffer *buffer;
  err = bare_gtk__read_type_or_null(env, state->registry, argv[1], "buffer", GTK_TYPE_TEXT_BUFFER, (gpointer *) &buffer);
  if (err < 0) return NULL;

  gtk_text_view_set_buffer(view, buffer);

  return NULL;
}

static js_value_t *
bare_gtk_text_view_editable(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  GtkTextView *view;
  err = bare_gobject_read_type(env, state->registry, argv[0], "textView", GTK_TYPE_TEXT_VIEW, (gpointer *) &view);
  if (err < 0) return NULL;

  js_value_t *result = NULL;

  if (argc == 1) {
    err = js_get_boolean(env, gtk_text_view_get_editable(view), &result);
    assert(err == 0);
  } else {
    bool editable;
    err = bare_gtk__read_bool(env, argv[1], "editable", &editable);
    if (err < 0) return NULL;

    gtk_text_view_set_editable(view, editable);
  }

  return result;
}

#define BARE_GTK_TEXT_VIEW_ENUM(name, getter, setter, type) \
  static js_value_t * \
  bare_gtk_text_view_##name(js_env_t *env, js_callback_info_t *info) { \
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
    GtkTextView *view; \
    err = bare_gobject_read_type(env, state->registry, argv[0], "textView", GTK_TYPE_TEXT_VIEW, (gpointer *) &view); \
    if (err < 0) return NULL; \
\
    js_value_t *result = NULL; \
\
    if (argc == 1) { \
      err = js_create_int32(env, (int32_t) getter(view), &result); \
      assert(err == 0); \
    } else { \
      int32_t value; \
      err = bare_gtk__read_int32(env, argv[1], #name, &value); \
      if (err < 0) return NULL; \
\
      setter(view, (type) value); \
    } \
\
    return result; \
  }

BARE_GTK_TEXT_VIEW_ENUM(wrap_mode, gtk_text_view_get_wrap_mode, gtk_text_view_set_wrap_mode, GtkWrapMode)
BARE_GTK_TEXT_VIEW_ENUM(input_purpose, gtk_text_view_get_input_purpose, gtk_text_view_set_input_purpose, GtkInputPurpose)
BARE_GTK_TEXT_VIEW_ENUM(input_hints, gtk_text_view_get_input_hints, gtk_text_view_set_input_hints, GtkInputHints)
#undef BARE_GTK_TEXT_VIEW_ENUM

static js_value_t *
bare_gtk_text_view_justification(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  GtkTextView *text_view;
  err = bare_gobject_read_type(env, state->registry, argv[0], "textView", GTK_TYPE_TEXT_VIEW, (gpointer *) &text_view);
  if (err < 0) return NULL;

  js_value_t *result = NULL;

  if (argc == 1) {
    err = js_create_int32(env, gtk_text_view_get_justification(text_view), &result);
    assert(err == 0);
  } else {
    int32_t justification;
    err = bare_gtk__read_int32(env, argv[1], "justification", &justification);
    if (err < 0) return NULL;

    gtk_text_view_set_justification(text_view, justification);
  }

  return result;
}

#endif // BARE_GTK_TEXT_VIEW_H
