#ifndef BARE_GTK_CONTENT_FORMATS_H
#define BARE_GTK_CONTENT_FORMATS_H

#include <assert.h>
#include <js.h>
#include <utf.h>

#include <gtk/gtk.h>

#include "bridging.h"

static js_value_t *
bare_gtk_content_formats_new(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  bool is;
  err = js_is_null(env, argv[0], &is);
  assert(err == 0);

  uint32_t len = 0;

  if (!is) {
    err = js_is_array(env, argv[0], &is);
    assert(err == 0);

    if (!is) {
      err = js_throw_type_error(env, NULL, "Expected 'mimeTypes' to be an array of strings or null");
      assert(err == 0);

      return NULL;
    }

    err = js_get_array_length(env, argv[0], &len);
    assert(err == 0);
  }

  g_autoptr(GPtrArray) mime_types = g_ptr_array_new_with_free_func(g_free);

  for (uint32_t i = 0; i < len; i++) {
    js_value_t *element;
    err = js_get_element(env, argv[0], i, &element);
    if (err < 0) return NULL;

    char *mime_type;
    err = bare_gtk__read_string(env, element, "mimeTypes", &mime_type);
    if (err < 0) return NULL;

    g_ptr_array_add(mime_types, mime_type);
  }

  // The registry tags its own reference.
  g_autoptr(GdkContentFormats) formats = gdk_content_formats_new((const char **) mime_types->pdata, len);

  js_value_t *result;
  err = js_create_uint32(env, bare_gobject_tag_boxed(state->registry, GDK_TYPE_CONTENT_FORMATS, formats), &result);
  assert(err == 0);

  return result;
}

static js_value_t *
bare_gtk_content_formats_get_mime_types(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  GdkContentFormats *formats;
  err = bare_gobject_read_boxed(env, state->registry, argv[0], "formats", GDK_TYPE_CONTENT_FORMATS, (gpointer *) &formats);
  if (err < 0) return NULL;

  gsize len = 0;

  const char *const *mime_types = gdk_content_formats_get_mime_types(formats, &len);

  js_value_t *result;
  err = js_create_array_with_length(env, len, &result);
  assert(err == 0);

  for (gsize i = 0; i < len; i++) {
    js_value_t *value;
    err = js_create_string_utf8(env, (const utf8_t *) mime_types[i], (size_t) -1, &value);
    assert(err == 0);

    err = js_set_element(env, result, i, value);
    assert(err == 0);
  }

  return result;
}

static js_value_t *
bare_gtk_content_formats_contain_mime_type(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 2);

  GdkContentFormats *formats;
  err = bare_gobject_read_boxed(env, state->registry, argv[0], "formats", GDK_TYPE_CONTENT_FORMATS, (gpointer *) &formats);
  if (err < 0) return NULL;

  char *mime_type;
  err = bare_gtk__read_string(env, argv[1], "mimeType", &mime_type);
  if (err < 0) return NULL;

  js_value_t *result;
  err = js_get_boolean(env, gdk_content_formats_contain_mime_type(formats, mime_type), &result);
  assert(err == 0);

  g_free(mime_type);

  return result;
}

#endif // BARE_GTK_CONTENT_FORMATS_H
