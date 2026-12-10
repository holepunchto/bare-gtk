#ifndef BARE_GTK_FONT_DESCRIPTION_H
#define BARE_GTK_FONT_DESCRIPTION_H

#include <assert.h>
#include <js.h>
#include <utf.h>

#include <gtk/gtk.h>

#include "bridging.h"

static js_value_t *
bare_gtk__create_font_description(js_env_t *env, bare_gtk_state_t *state, const PangoFontDescription *desc) {
  int err;

  js_value_t *result;

  if (desc) {
    err = js_create_uint32(env, bare_gobject_tag_boxed(state->registry, PANGO_TYPE_FONT_DESCRIPTION, desc), &result);
  } else {
    err = js_get_null(env, &result);
  }

  assert(err == 0);

  return result;
}

static js_value_t *
bare_gtk_font_description_new(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  // The registry tags its own copy.
  g_autoptr(PangoFontDescription) desc = pango_font_description_new();

  return bare_gtk__create_font_description(env, state, desc);
}

static js_value_t *
bare_gtk_font_description_copy(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  PangoFontDescription *desc;
  err = bare_gobject_read_boxed(env, state->registry, argv[0], "desc", PANGO_TYPE_FONT_DESCRIPTION, (gpointer *) &desc);
  if (err < 0) return NULL;

  g_autoptr(PangoFontDescription) copy = pango_font_description_copy(desc);

  return bare_gtk__create_font_description(env, state, copy);
}

static js_value_t *
bare_gtk_font_description_family(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  PangoFontDescription *desc;
  err = bare_gobject_read_boxed(env, state->registry, argv[0], "desc", PANGO_TYPE_FONT_DESCRIPTION, (gpointer *) &desc);
  if (err < 0) return NULL;

  js_value_t *result = NULL;

  if (argc == 1) {
    const char *family = pango_font_description_get_family(desc);

    if (family) err = js_create_string_utf8(env, (const utf8_t *) family, (size_t) -1, &result);
    else err = js_get_null(env, &result);

    assert(err == 0);
  } else {
    char *family;
    err = bare_gtk__read_string(env, argv[1], "family", &family);
    if (err < 0) return NULL;

    pango_font_description_set_family(desc, family);

    g_free(family);
  }

  return result;
}

static js_value_t *
bare_gtk_font_description_set_absolute_size(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 2);

  PangoFontDescription *desc;
  err = bare_gobject_read_boxed(env, state->registry, argv[0], "desc", PANGO_TYPE_FONT_DESCRIPTION, (gpointer *) &desc);
  if (err < 0) return NULL;

  double size;
  err = bare_gtk__read_double(env, argv[1], "size", &size);
  if (err < 0) return NULL;

  pango_font_description_set_absolute_size(desc, size);

  return NULL;
}

#endif // BARE_GTK_FONT_DESCRIPTION_H
