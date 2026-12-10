#ifndef BARE_GTK_CONTEXT_H
#define BARE_GTK_CONTEXT_H

#include <assert.h>
#include <js.h>

#include <gtk/gtk.h>

#include "bridging.h"
#include "font-description.h"

static js_value_t *
bare_gtk_context_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  PangoContext *context = pango_context_new();

  js_value_t *result;
  err = js_create_uint32(env, bare_gobject_tag(state->registry, context), &result);
  assert(err == 0);

  g_object_unref(context);

  return result;
}

static js_value_t *
bare_gtk_context_font_description(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  PangoContext *context;
  err = bare_gobject_read_type(env, state->registry, argv[0], "context", PANGO_TYPE_CONTEXT, (gpointer *) &context);
  if (err < 0) return NULL;

  if (argc == 1) {
    return bare_gtk__create_font_description(env, state, pango_context_get_font_description(context));
  }

  PangoFontDescription *desc;
  err = bare_gobject_read_boxed(env, state->registry, argv[1], "desc", PANGO_TYPE_FONT_DESCRIPTION, (gpointer *) &desc);
  if (err < 0) return NULL;

  pango_context_set_font_description(context, desc);

  return NULL;
}

#endif // BARE_GTK_CONTEXT_H
