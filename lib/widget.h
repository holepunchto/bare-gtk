#ifndef BARE_GTK_WIDGET_H
#define BARE_GTK_WIDGET_H

#include <assert.h>
#include <js.h>

#include <gtk/gtk.h>

#include "bridging.h"

// A subclass starts its own events at bit 8.
enum {
  bare_gtk_widget_event_hide = 1 << 0,
  bare_gtk_widget_event_notify_scale_factor = 1 << 1,
  bare_gtk_widget_event_notify_has_focus = 1 << 2,
};

static void
bare_gtk_widget__on_hide(GtkWidget *widget, gpointer data) {
  bare_gtk__emit(data, widget, "hide", 0, NULL);
}

BARE_GTK_NOTIFY(bare_gtk_widget__on_notify_scale_factor, "notify::scaleFactor")
BARE_GTK_NOTIFY(bare_gtk_widget__on_notify_has_focus, "notify::hasFocus")

static const bare_gtk_signal_t bare_gtk_widget_signals[] = {
  {bare_gtk_widget_event_hide, "hide", G_CALLBACK(bare_gtk_widget__on_hide)},
  {bare_gtk_widget_event_notify_scale_factor, "notify::scale-factor", G_CALLBACK(bare_gtk_widget__on_notify_scale_factor)},
  {bare_gtk_widget_event_notify_has_focus, "notify::has-focus", G_CALLBACK(bare_gtk_widget__on_notify_has_focus)},
};

static js_value_t *
bare_gtk_widget_visible(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  GtkWidget *widget;
  err = bare_gobject_read_type(env, state->registry, argv[0], "widget", GTK_TYPE_WIDGET, (gpointer *) &widget);
  if (err < 0) return NULL;

  js_value_t *result = NULL;

  if (argc == 1) {
    err = js_get_boolean(env, gtk_widget_get_visible(widget), &result);
    assert(err == 0);
  } else {
    bool visible;
    err = bare_gtk__read_bool(env, argv[1], "visible", &visible);
    if (err < 0) return NULL;

    gtk_widget_set_visible(widget, visible);
  }

  return result;
}

static js_value_t *
bare_gtk_widget_sensitive(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  GtkWidget *widget;
  err = bare_gobject_read_type(env, state->registry, argv[0], "widget", GTK_TYPE_WIDGET, (gpointer *) &widget);
  if (err < 0) return NULL;

  js_value_t *result = NULL;

  if (argc == 1) {
    err = js_get_boolean(env, gtk_widget_get_sensitive(widget), &result);
    assert(err == 0);
  } else {
    bool sensitive;
    err = bare_gtk__read_bool(env, argv[1], "sensitive", &sensitive);
    if (err < 0) return NULL;

    gtk_widget_set_sensitive(widget, sensitive);
  }

  return result;
}

static js_value_t *
bare_gtk_widget_can_target(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  GtkWidget *widget;
  err = bare_gobject_read_type(env, state->registry, argv[0], "widget", GTK_TYPE_WIDGET, (gpointer *) &widget);
  if (err < 0) return NULL;

  js_value_t *result = NULL;

  if (argc == 1) {
    err = js_get_boolean(env, gtk_widget_get_can_target(widget), &result);
    assert(err == 0);
  } else {
    bool can_target;
    err = bare_gtk__read_bool(env, argv[1], "can_target", &can_target);
    if (err < 0) return NULL;

    gtk_widget_set_can_target(widget, can_target);
  }

  return result;
}

static js_value_t *
bare_gtk_widget_cursor(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  GtkWidget *widget;
  err = bare_gobject_read_type(env, state->registry, argv[0], "widget", GTK_TYPE_WIDGET, (gpointer *) &widget);
  if (err < 0) return NULL;

  if (argc == 1) return bare_gtk__create_tag(env, state, gtk_widget_get_cursor(widget));

  GdkCursor *cursor;
  err = bare_gtk__read_type_or_null(env, state->registry, argv[1], "cursor", GDK_TYPE_CURSOR, (gpointer *) &cursor);
  if (err < 0) return NULL;

  gtk_widget_set_cursor(widget, cursor);

  return NULL;
}

// Only a widget that has been realized has one.
static js_value_t *
bare_gtk_widget_get_frame_clock(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  GtkWidget *widget;
  err = bare_gobject_read_type(env, state->registry, argv[0], "widget", GTK_TYPE_WIDGET, (gpointer *) &widget);
  if (err < 0) return NULL;

  return bare_gtk__create_tag(env, state, gtk_widget_get_frame_clock(widget));
}

static js_value_t *
bare_gtk_widget_get_pango_context(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  GtkWidget *widget;
  err = bare_gobject_read_type(env, state->registry, argv[0], "widget", GTK_TYPE_WIDGET, (gpointer *) &widget);
  if (err < 0) return NULL;

  return bare_gtk__create_tag(env, state, gtk_widget_get_pango_context(widget));
}

static js_value_t *
bare_gtk_widget_set_cursor_from_name(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 2);

  GtkWidget *widget;
  err = bare_gobject_read_type(env, state->registry, argv[0], "widget", GTK_TYPE_WIDGET, (gpointer *) &widget);
  if (err < 0) return NULL;

  char *name;
  err = bare_gtk__read_string_or_null(env, argv[1], "name", &name);
  if (err < 0) return NULL;

  gtk_widget_set_cursor_from_name(widget, name);

  g_free(name);

  return NULL;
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
    GtkWidget *widget; \
    err = bare_gobject_read_type(env, state->registry, argv[0], "widget", GTK_TYPE_WIDGET, (gpointer *) &widget); \
    if (err < 0) return NULL; \
\
    js_value_t *result = NULL; \
\
    if (argc == 1) { \
      int value; \
      g_object_get(widget, property, &value, NULL); \
\
      err = js_create_int32(env, value, &result); \
      assert(err == 0); \
    } else { \
      int32_t value; \
      err = bare_gtk__read_int32(env, argv[1], key, &value); \
      if (err < 0) return NULL; \
\
      g_object_set(widget, property, (int) value, NULL); \
    } \
\
    return result; \
  }

V(bare_gtk_widget_width_request, "width-request", "widthRequest")
V(bare_gtk_widget_height_request, "height-request", "heightRequest")
#undef V

static js_value_t *
bare_gtk_widget_opacity(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  GtkWidget *widget;
  err = bare_gobject_read_type(env, state->registry, argv[0], "widget", GTK_TYPE_WIDGET, (gpointer *) &widget);
  if (err < 0) return NULL;

  js_value_t *result = NULL;

  if (argc == 1) {
    err = js_create_double(env, gtk_widget_get_opacity(widget), &result);
    assert(err == 0);
  } else {
    double opacity;
    err = bare_gtk__read_double(env, argv[1], "opacity", &opacity);
    if (err < 0) return NULL;

    gtk_widget_set_opacity(widget, opacity);
  }

  return result;
}

static js_value_t *
bare_gtk_widget_overflow(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  GtkWidget *widget;
  err = bare_gobject_read_type(env, state->registry, argv[0], "widget", GTK_TYPE_WIDGET, (gpointer *) &widget);
  if (err < 0) return NULL;

  js_value_t *result = NULL;

  if (argc == 1) {
    err = js_create_int32(env, gtk_widget_get_overflow(widget), &result);
    assert(err == 0);
  } else {
    int32_t overflow;
    err = bare_gtk__read_int32(env, argv[1], "overflow", &overflow);
    if (err < 0) return NULL;

    gtk_widget_set_overflow(widget, overflow);
  }

  return result;
}

static js_value_t *
bare_gtk_widget_parent(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  GtkWidget *widget;
  err = bare_gobject_read_type(env, state->registry, argv[0], "widget", GTK_TYPE_WIDGET, (gpointer *) &widget);
  if (err < 0) return NULL;

  return bare_gtk__create_tag(env, state, gtk_widget_get_parent(widget));
}

static js_value_t *
bare_gtk_widget_layout_manager(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  GtkWidget *widget;
  err = bare_gobject_read_type(env, state->registry, argv[0], "widget", GTK_TYPE_WIDGET, (gpointer *) &widget);
  if (err < 0) return NULL;

  js_value_t *result = NULL;

  if (argc == 1) {
    result = bare_gtk__create_tag(env, state, gtk_widget_get_layout_manager(widget));
  } else {
    GtkLayoutManager *manager = NULL;
    err = bare_gtk__read_type_or_null(env, state->registry, argv[1], "layoutManager", GTK_TYPE_LAYOUT_MANAGER, (gpointer *) &manager);
    if (err < 0) return NULL;

    if (manager && gtk_layout_manager_get_widget(manager) != NULL) {
      err = js_throw_error(env, NULL, "The layout manager is already used by a widget");
      assert(err == 0);

      return NULL;
    }

    if (manager) g_object_ref(manager);

    gtk_widget_set_layout_manager(widget, manager);
  }

  return result;
}

// GTK does not check that a widget is not added within itself, which makes a
// cycle that it walks forever.
static int
bare_gtk_widget__check_parent(js_env_t *env, GtkWidget *widget, GtkWidget *parent) {
  if (parent != widget && !gtk_widget_is_ancestor(parent, widget)) return 0;

  int err = js_throw_error(env, NULL, "Widget cannot be added to itself or to a widget within it");
  assert(err == 0);

  return -1;
}

static js_value_t *
bare_gtk_widget_insert_after(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 3;
  js_value_t *argv[3];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 3);

  GtkWidget *widget;
  err = bare_gobject_read_type(env, state->registry, argv[0], "widget", GTK_TYPE_WIDGET, (gpointer *) &widget);
  if (err < 0) return NULL;

  GtkWidget *parent;
  err = bare_gobject_read_type(env, state->registry, argv[1], "parent", GTK_TYPE_WIDGET, (gpointer *) &parent);
  if (err < 0) return NULL;

  GtkWidget *sibling = NULL;
  err = bare_gtk__read_type_or_null(env, state->registry, argv[2], "previousSibling", GTK_TYPE_WIDGET, (gpointer *) &sibling);
  if (err < 0) return NULL;

  err = bare_gtk_widget__check_parent(env, widget, parent);
  if (err < 0) return NULL;

  gtk_widget_insert_after(widget, parent, sibling);

  return NULL;
}

static js_value_t *
bare_gtk_widget_insert_before(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 3;
  js_value_t *argv[3];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 3);

  GtkWidget *widget;
  err = bare_gobject_read_type(env, state->registry, argv[0], "widget", GTK_TYPE_WIDGET, (gpointer *) &widget);
  if (err < 0) return NULL;

  GtkWidget *parent;
  err = bare_gobject_read_type(env, state->registry, argv[1], "parent", GTK_TYPE_WIDGET, (gpointer *) &parent);
  if (err < 0) return NULL;

  GtkWidget *sibling = NULL;
  err = bare_gtk__read_type_or_null(env, state->registry, argv[2], "nextSibling", GTK_TYPE_WIDGET, (gpointer *) &sibling);
  if (err < 0) return NULL;

  err = bare_gtk_widget__check_parent(env, widget, parent);
  if (err < 0) return NULL;

  gtk_widget_insert_before(widget, parent, sibling);

  return NULL;
}

static js_value_t *
bare_gtk_widget_unparent(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  GtkWidget *widget;
  err = bare_gobject_read_type(env, state->registry, argv[0], "widget", GTK_TYPE_WIDGET, (gpointer *) &widget);
  if (err < 0) return NULL;

  gtk_widget_unparent(widget);

  return NULL;
}

#define V(name, fn) \
  static js_value_t * \
  name(js_env_t *env, js_callback_info_t *info) { \
    int err; \
\
    size_t argc = 1; \
    js_value_t *argv[1]; \
\
    bare_gtk_state_t *state; \
    err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state); \
    assert(err == 0); \
\
    assert(argc == 1); \
\
    GtkWidget *widget; \
    err = bare_gobject_read_type(env, state->registry, argv[0], "widget", GTK_TYPE_WIDGET, (gpointer *) &widget); \
    if (err < 0) return NULL; \
\
    return bare_gtk__create_tag(env, state, fn(widget)); \
  }

V(bare_gtk_widget_get_first_child, gtk_widget_get_first_child)
V(bare_gtk_widget_get_last_child, gtk_widget_get_last_child)
V(bare_gtk_widget_get_next_sibling, gtk_widget_get_next_sibling)
V(bare_gtk_widget_get_prev_sibling, gtk_widget_get_prev_sibling)
#undef V

#define V(name, fn) \
  static js_value_t * \
  name(js_env_t *env, js_callback_info_t *info) { \
    int err; \
\
    size_t argc = 1; \
    js_value_t *argv[1]; \
\
    bare_gtk_state_t *state; \
    err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state); \
    assert(err == 0); \
\
    assert(argc == 1); \
\
    GtkWidget *widget; \
    err = bare_gobject_read_type(env, state->registry, argv[0], "widget", GTK_TYPE_WIDGET, (gpointer *) &widget); \
    if (err < 0) return NULL; \
\
    js_value_t *result; \
    err = js_create_int32(env, fn(widget), &result); \
    assert(err == 0); \
\
    return result; \
  }

V(bare_gtk_widget_get_width, gtk_widget_get_width)
V(bare_gtk_widget_get_height, gtk_widget_get_height)
V(bare_gtk_widget_scale_factor, gtk_widget_get_scale_factor)
#undef V

static js_value_t *
bare_gtk_widget_get_native(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  GtkWidget *widget;
  err = bare_gobject_read_type(env, state->registry, argv[0], "widget", GTK_TYPE_WIDGET, (gpointer *) &widget);
  if (err < 0) return NULL;

  return bare_gtk__create_tag(env, state, gtk_widget_get_native(widget));
}

static js_value_t *
bare_gtk_widget_compute_bounds(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 2);

  GtkWidget *widget;
  err = bare_gobject_read_type(env, state->registry, argv[0], "widget", GTK_TYPE_WIDGET, (gpointer *) &widget);
  if (err < 0) return NULL;

  GtkWidget *target;
  err = bare_gobject_read_type(env, state->registry, argv[1], "target", GTK_TYPE_WIDGET, (gpointer *) &target);
  if (err < 0) return NULL;

  graphene_rect_t bounds;

  js_value_t *result;

  if (!gtk_widget_compute_bounds(widget, target, &bounds)) {
    err = js_get_null(env, &result);
    assert(err == 0);

    return result;
  }

  return bare_gtk__create_numbers(
    env,
    4,
    (const char *[]) {"x", "y", "width", "height"},
    (const double[]) {bounds.origin.x, bounds.origin.y, bounds.size.width, bounds.size.height}
  );
}

static js_value_t *
bare_gtk_widget_compute_point(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 4;
  js_value_t *argv[4];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 4);

  GtkWidget *widget;
  err = bare_gobject_read_type(env, state->registry, argv[0], "widget", GTK_TYPE_WIDGET, (gpointer *) &widget);
  if (err < 0) return NULL;

  GtkWidget *target;
  err = bare_gobject_read_type(env, state->registry, argv[1], "target", GTK_TYPE_WIDGET, (gpointer *) &target);
  if (err < 0) return NULL;

  double x;
  err = bare_gtk__read_double(env, argv[2], "x", &x);
  if (err < 0) return NULL;

  double y;
  err = bare_gtk__read_double(env, argv[3], "y", &y);
  if (err < 0) return NULL;

  graphene_point_t point;

  js_value_t *result;

  if (!gtk_widget_compute_point(widget, target, &GRAPHENE_POINT_INIT(x, y), &point)) {
    err = js_get_null(env, &result);
    assert(err == 0);

    return result;
  }

  return bare_gtk__create_numbers(env, 2, (const char *[]) {"x", "y"}, (const double[]) {point.x, point.y});
}

static js_value_t *
bare_gtk_widget_measure(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 3;
  js_value_t *argv[3];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 3);

  GtkWidget *widget;
  err = bare_gobject_read_type(env, state->registry, argv[0], "widget", GTK_TYPE_WIDGET, (gpointer *) &widget);
  if (err < 0) return NULL;

  int32_t orientation;
  err = bare_gtk__read_int32(env, argv[1], "orientation", &orientation);
  if (err < 0) return NULL;

  if (orientation != GTK_ORIENTATION_HORIZONTAL && orientation != GTK_ORIENTATION_VERTICAL) {
    err = js_throw_range_error(env, NULL, "Expected 'orientation' to be an Orientation value");
    assert(err == 0);

    return NULL;
  }

  int32_t for_size;
  err = bare_gtk__read_int32(env, argv[2], "forSize", &for_size);
  if (err < 0) return NULL;

  if (for_size < -1) {
    err = js_throw_range_error(env, NULL, "Expected 'forSize' to be -1 or more");
    assert(err == 0);

    return NULL;
  }

  int minimum = 0, natural = 0, minimum_baseline = -1, natural_baseline = -1;
  gtk_widget_measure(widget, orientation, for_size, &minimum, &natural, &minimum_baseline, &natural_baseline);

  return bare_gtk__create_numbers(
    env,
    4,
    (const char *[]) {"minimum", "natural", "minimumBaseline", "naturalBaseline"},
    (const double[]) {minimum, natural, minimum_baseline, natural_baseline}
  );
}

#define V(name, fn) \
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
    assert(argc == 2); \
\
    GtkWidget *widget; \
    err = bare_gobject_read_type(env, state->registry, argv[0], "widget", GTK_TYPE_WIDGET, (gpointer *) &widget); \
    if (err < 0) return NULL; \
\
    char *name_; \
    err = bare_gtk__read_string(env, argv[1], "cssClass", &name_); \
    if (err < 0) return NULL; \
\
    fn(widget, name_); \
\
    g_free(name_); \
\
    return NULL; \
  }

V(bare_gtk_widget_add_css_class, gtk_widget_add_css_class)
V(bare_gtk_widget_remove_css_class, gtk_widget_remove_css_class)
#undef V

static js_value_t *
bare_gtk_widget_has_css_class(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 2);

  GtkWidget *widget;
  err = bare_gobject_read_type(env, state->registry, argv[0], "widget", GTK_TYPE_WIDGET, (gpointer *) &widget);
  if (err < 0) return NULL;

  char *name;
  err = bare_gtk__read_string(env, argv[1], "cssClass", &name);
  if (err < 0) return NULL;

  js_value_t *result;
  err = js_get_boolean(env, gtk_widget_has_css_class(widget, name), &result);
  assert(err == 0);

  g_free(name);

  return result;
}

static js_value_t *
bare_gtk_widget_add_controller(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 2);

  GtkWidget *widget;
  err = bare_gobject_read_type(env, state->registry, argv[0], "widget", GTK_TYPE_WIDGET, (gpointer *) &widget);
  if (err < 0) return NULL;

  GtkEventController *controller;
  err = bare_gobject_read_type(env, state->registry, argv[1], "controller", GTK_TYPE_EVENT_CONTROLLER, (gpointer *) &controller);
  if (err < 0) return NULL;

  if (gtk_event_controller_get_widget(controller) != NULL) {
    err = js_throw_error(env, NULL, "The controller is already added to a widget");
    assert(err == 0);

    return NULL;
  }

  gtk_widget_add_controller(widget, g_object_ref(controller));

  return NULL;
}

static js_value_t *
bare_gtk_widget_remove_controller(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 2);

  GtkWidget *widget;
  err = bare_gobject_read_type(env, state->registry, argv[0], "widget", GTK_TYPE_WIDGET, (gpointer *) &widget);
  if (err < 0) return NULL;

  GtkEventController *controller;
  err = bare_gobject_read_type(env, state->registry, argv[1], "controller", GTK_TYPE_EVENT_CONTROLLER, (gpointer *) &controller);
  if (err < 0) return NULL;

  if (gtk_event_controller_get_widget(controller) != widget) {
    err = js_throw_error(env, NULL, "The controller is not added to the widget");
    assert(err == 0);

    return NULL;
  }

  gtk_widget_remove_controller(widget, controller);

  return NULL;
}

static js_value_t *
bare_gtk_widget_grab_focus(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  GtkWidget *widget;
  err = bare_gobject_read_type(env, state->registry, argv[0], "widget", GTK_TYPE_WIDGET, (gpointer *) &widget);
  if (err < 0) return NULL;

  js_value_t *result;
  err = js_get_boolean(env, gtk_widget_grab_focus(widget), &result);
  assert(err == 0);

  return result;
}

static js_value_t *
bare_gtk_widget_root(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  GtkWidget *widget;
  err = bare_gobject_read_type(env, state->registry, argv[0], "widget", GTK_TYPE_WIDGET, (gpointer *) &widget);
  if (err < 0) return NULL;

  return bare_gtk__create_tag(env, state, gtk_widget_get_root(widget));
}

static js_value_t *
bare_gtk_widget_has_focus(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  GtkWidget *widget;
  err = bare_gobject_read_type(env, state->registry, argv[0], "widget", GTK_TYPE_WIDGET, (gpointer *) &widget);
  if (err < 0) return NULL;

  js_value_t *result;
  err = js_get_boolean(env, gtk_widget_has_focus(widget), &result);
  assert(err == 0);

  return result;
}

static js_value_t *
bare_gtk_root_focus(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  GtkRoot *root;
  err = bare_gobject_read_type(env, state->registry, argv[0], "root", GTK_TYPE_ROOT, (gpointer *) &root);
  if (err < 0) return NULL;

  if (argc == 1) return bare_gtk__create_tag(env, state, gtk_root_get_focus(root));

  GtkWidget *focus;
  err = bare_gtk__read_type_or_null(env, state->registry, argv[1], "focus", GTK_TYPE_WIDGET, (gpointer *) &focus);
  if (err < 0) return NULL;

  gtk_root_set_focus(root, focus);

  return NULL;
}

#endif // BARE_GTK_WIDGET_H