#ifndef BARE_GTK_MESSAGE_DIALOG_H
#define BARE_GTK_MESSAGE_DIALOG_H

#include <assert.h>
#include <js.h>

#include <gtk/gtk.h>

#include "bridging.h"

enum {
  bare_gtk_dialog_event_response = 1 << 16,
};

static void
bare_gtk_dialog__on_response(GtkDialog *dialog, int response, gpointer data) {
  bare_gtk__emit(data, dialog, "response", 1, (const double[]) {response});
}

static const bare_gtk_signal_t bare_gtk_dialog_signals[] = {
  {bare_gtk_dialog_event_response, "response", G_CALLBACK(bare_gtk_dialog__on_response)},
};

static js_value_t *
bare_gtk_dialog_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  return bare_gtk__create_tag(env, state, gtk_dialog_new());
}

static js_value_t *
bare_gtk_message_dialog_new(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 5;
  js_value_t *argv[5];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 5);

  GtkWindow *parent;
  err = bare_gtk__read_type_or_null(env, state->registry, argv[0], "parent", GTK_TYPE_WINDOW, (gpointer *) &parent);
  if (err < 0) return NULL;

  uint32_t flags;
  err = bare_gtk__read_uint32(env, argv[1], "flags", &flags);
  if (err < 0) return NULL;

  int32_t type;
  err = bare_gtk__read_int32(env, argv[2], "type", &type);
  if (err < 0) return NULL;

  int32_t buttons;
  err = bare_gtk__read_int32(env, argv[3], "buttons", &buttons);
  if (err < 0) return NULL;

  char *message;
  err = bare_gtk__read_string_or_null(env, argv[4], "message", &message);
  if (err < 0) return NULL;

  GtkWidget *dialog;

  // The message is text, never a format.
  if (message == NULL) {
    dialog = gtk_message_dialog_new(parent, flags, type, buttons, NULL);
  } else {
    dialog = gtk_message_dialog_new(parent, flags, type, buttons, "%s", message);
  }

  g_free(message);

  return bare_gtk__create_tag(env, state, dialog);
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
    GtkMessageDialog *dialog; \
    err = bare_gobject_read_type(env, state->registry, argv[0], "dialog", GTK_TYPE_MESSAGE_DIALOG, (gpointer *) &dialog); \
    if (err < 0) return NULL; \
\
    js_value_t *result = NULL; \
\
    char *text; \
\
    if (argc == 1) { \
      g_object_get(dialog, property, &text, NULL); \
\
      if (text == NULL) { \
        err = js_get_null(env, &result); \
      } else { \
        err = js_create_string_utf8(env, (const utf8_t *) text, (size_t) -1, &result); \
      } \
\
      assert(err == 0); \
    } else { \
      err = bare_gtk__read_string_or_null(env, argv[1], key, &text); \
      if (err < 0) return NULL; \
\
      g_object_set(dialog, property, text, NULL); \
    } \
\
    g_free(text); \
\
    return result; \
  }

V(bare_gtk_message_dialog_text, "text", "text")
V(bare_gtk_message_dialog_secondary_text, "secondary-text", "secondaryText")
#undef V

static js_value_t *
bare_gtk_dialog_add_button(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 3;
  js_value_t *argv[3];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 3);

  GtkDialog *dialog;
  err = bare_gobject_read_type(env, state->registry, argv[0], "dialog", GTK_TYPE_DIALOG, (gpointer *) &dialog);
  if (err < 0) return NULL;

  char *label;
  err = bare_gtk__read_string(env, argv[1], "label", &label);
  if (err < 0) return NULL;

  int32_t response;
  err = bare_gtk__read_int32(env, argv[2], "response", &response);
  if (err < 0) {
    g_free(label);

    return NULL;
  }

  GtkWidget *button = gtk_dialog_add_button(dialog, label, response);

  g_free(label);

  return bare_gtk__create_tag(env, state, button);
}

static js_value_t *
bare_gtk_dialog_response(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 2);

  GtkDialog *dialog;
  err = bare_gobject_read_type(env, state->registry, argv[0], "dialog", GTK_TYPE_DIALOG, (gpointer *) &dialog);
  if (err < 0) return NULL;

  int32_t response;
  err = bare_gtk__read_int32(env, argv[1], "response", &response);
  if (err < 0) return NULL;

  gtk_dialog_response(dialog, response);

  return NULL;
}

#endif // BARE_GTK_MESSAGE_DIALOG_H
