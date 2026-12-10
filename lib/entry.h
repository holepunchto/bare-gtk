#ifndef BARE_GTK_ENTRY_H
#define BARE_GTK_ENTRY_H

#include <assert.h>
#include <js.h>
#include <utf.h>

#include <gtk/gtk.h>

#include "bridging.h"

enum {
  bare_gtk_entry_event_activate = 1 << 12,
};

static void
bare_gtk_entry__on_activate(GtkEntry *entry, gpointer data) {
  bare_gtk__emit(data, entry, "activate", 0, NULL);
}

static const bare_gtk_signal_t bare_gtk_entry_signals[] = {
  {bare_gtk_entry_event_activate, "activate", G_CALLBACK(bare_gtk_entry__on_activate)},
};

static js_value_t *
bare_gtk_entry_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  js_value_t *result;
  err = js_create_uint32(env, bare_gobject_tag(state->registry, gtk_entry_new()), &result);
  assert(err == 0);

  return result;
}

static js_value_t *
bare_gtk_entry_placeholder_text(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  GtkEntry *entry;
  err = bare_gobject_read_type(env, state->registry, argv[0], "entry", GTK_TYPE_ENTRY, (gpointer *) &entry);
  if (err < 0) return NULL;

  js_value_t *result = NULL;

  if (argc == 1) {
    const char *text = gtk_entry_get_placeholder_text(entry);

    if (text) {
      err = js_create_string_utf8(env, (const utf8_t *) text, (size_t) -1, &result);
      assert(err == 0);
    } else {
      err = js_get_null(env, &result);
      assert(err == 0);
    }
  } else {
    char *text;
    err = bare_gtk__read_string_or_null(env, argv[1], "text", &text);
    if (err < 0) return NULL;

    gtk_entry_set_placeholder_text(entry, text);

    g_free(text);
  }

  return result;
}

static js_value_t *
bare_gtk_entry_visibility(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  GtkEntry *entry;
  err = bare_gobject_read_type(env, state->registry, argv[0], "entry", GTK_TYPE_ENTRY, (gpointer *) &entry);
  if (err < 0) return NULL;

  js_value_t *result = NULL;

  if (argc == 1) {
    err = js_get_boolean(env, gtk_entry_get_visibility(entry), &result);
    assert(err == 0);
  } else {
    bool visibility;
    err = bare_gtk__read_bool(env, argv[1], "visibility", &visibility);
    if (err < 0) return NULL;

    gtk_entry_set_visibility(entry, visibility);
  }

  return result;
}

#define BARE_GTK_ENTRY_ENUM(name, getter, setter, type) \
  static js_value_t * \
  bare_gtk_entry_##name(js_env_t *env, js_callback_info_t *info) { \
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
    GtkEntry *entry; \
    err = bare_gobject_read_type(env, state->registry, argv[0], "entry", GTK_TYPE_ENTRY, (gpointer *) &entry); \
    if (err < 0) return NULL; \
\
    js_value_t *result = NULL; \
\
    if (argc == 1) { \
      err = js_create_int32(env, (int32_t) getter(entry), &result); \
      assert(err == 0); \
    } else { \
      int32_t value; \
      err = bare_gtk__read_int32(env, argv[1], #name, &value); \
      if (err < 0) return NULL; \
\
      setter(entry, (type) value); \
    } \
\
    return result; \
  }

BARE_GTK_ENTRY_ENUM(input_purpose, gtk_entry_get_input_purpose, gtk_entry_set_input_purpose, GtkInputPurpose)
BARE_GTK_ENTRY_ENUM(input_hints, gtk_entry_get_input_hints, gtk_entry_set_input_hints, GtkInputHints)
#undef BARE_GTK_ENTRY_ENUM

// An entry selects all its text when it gets focus, which would undo a
// selection the caller made. This grab does not.
static js_value_t *
bare_gtk_entry_grab_focus_without_selecting(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  GtkEntry *entry;
  err = bare_gobject_read_type(env, state->registry, argv[0], "entry", GTK_TYPE_ENTRY, (gpointer *) &entry);
  if (err < 0) return NULL;

  js_value_t *result;
  err = js_get_boolean(env, gtk_entry_grab_focus_without_selecting(entry), &result);
  assert(err == 0);

  return result;
}

#endif // BARE_GTK_ENTRY_H
