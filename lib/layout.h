#ifndef BARE_GTK_LAYOUT_H
#define BARE_GTK_LAYOUT_H

#include <assert.h>
#include <js.h>
#include <utf.h>

#include <gtk/gtk.h>

#include "bridging.h"
#include "font-description.h"

static js_value_t *
bare_gtk_layout_new(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  PangoContext *context;
  err = bare_gobject_read_type(env, state->registry, argv[0], "context", PANGO_TYPE_CONTEXT, (gpointer *) &context);
  if (err < 0) return NULL;

  PangoLayout *layout = pango_layout_new(context);

  js_value_t *result;
  err = js_create_uint32(env, bare_gobject_tag(state->registry, layout), &result);
  assert(err == 0);

  g_object_unref(layout);

  return result;
}

static js_value_t *
bare_gtk_layout_text(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  PangoLayout *layout;
  err = bare_gobject_read_type(env, state->registry, argv[0], "layout", PANGO_TYPE_LAYOUT, (gpointer *) &layout);
  if (err < 0) return NULL;

  js_value_t *result = NULL;

  if (argc == 1) {
    err = js_create_string_utf8(env, (const utf8_t *) pango_layout_get_text(layout), (size_t) -1, &result);
    assert(err == 0);
  } else {
    char *text;
    err = bare_gtk__read_string(env, argv[1], "text", &text);
    if (err < 0) return NULL;

    pango_layout_set_text(layout, text, -1);

    g_free(text);
  }

  return result;
}

static js_value_t *
bare_gtk_layout_set_markup(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 2);

  PangoLayout *layout;
  err = bare_gobject_read_type(env, state->registry, argv[0], "layout", PANGO_TYPE_LAYOUT, (gpointer *) &layout);
  if (err < 0) return NULL;

  char *markup;
  err = bare_gtk__read_string(env, argv[1], "markup", &markup);
  if (err < 0) return NULL;

  pango_layout_set_markup(layout, markup, -1);

  g_free(markup);

  return NULL;
}

#define V(name, prop, get, set) \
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
    PangoLayout *layout; \
    err = bare_gobject_read_type(env, state->registry, argv[0], "layout", PANGO_TYPE_LAYOUT, (gpointer *) &layout); \
    if (err < 0) return NULL; \
\
    js_value_t *result = NULL; \
\
    if (argc == 1) { \
      err = js_create_int32(env, get(layout), &result); \
      assert(err == 0); \
    } else { \
      int32_t value; \
      err = bare_gtk__read_int32(env, argv[1], #prop, &value); \
      if (err < 0) return NULL; \
\
      set(layout, value); \
    } \
\
    return result; \
  }

V(bare_gtk_layout_wrap, wrap, pango_layout_get_wrap, pango_layout_set_wrap)
V(bare_gtk_layout_width, width, pango_layout_get_width, pango_layout_set_width)
#undef V

static js_value_t *
bare_gtk_layout_font_description(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  PangoLayout *layout;
  err = bare_gobject_read_type(env, state->registry, argv[0], "layout", PANGO_TYPE_LAYOUT, (gpointer *) &layout);
  if (err < 0) return NULL;

  if (argc == 1) {
    return bare_gtk__create_font_description(env, state, pango_layout_get_font_description(layout));
  }

  PangoFontDescription *desc = NULL;

  bool is_null;
  err = js_is_null(env, argv[1], &is_null);
  assert(err == 0);

  if (!is_null) {
    err = bare_gobject_read_boxed(env, state->registry, argv[1], "desc", PANGO_TYPE_FONT_DESCRIPTION, (gpointer *) &desc);
    if (err < 0) return NULL;
  }

  pango_layout_set_font_description(layout, desc);

  return NULL;
}

static js_value_t *
bare_gtk_layout_get_pixel_size(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  PangoLayout *layout;
  err = bare_gobject_read_type(env, state->registry, argv[0], "layout", PANGO_TYPE_LAYOUT, (gpointer *) &layout);
  if (err < 0) return NULL;

  int width, height;
  pango_layout_get_pixel_size(layout, &width, &height);

  return bare_gtk__create_numbers(env, 2, (const char *[]) {"width", "height"}, (const double[]) {width, height});
}

static js_value_t *
bare_gtk_layout_get_line_count(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  PangoLayout *layout;
  err = bare_gobject_read_type(env, state->registry, argv[0], "layout", PANGO_TYPE_LAYOUT, (gpointer *) &layout);
  if (err < 0) return NULL;

  js_value_t *result;
  err = js_create_int32(env, pango_layout_get_line_count(layout), &result);
  assert(err == 0);

  return result;
}

#endif // BARE_GTK_LAYOUT_H
