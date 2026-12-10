#ifndef BARE_GTK_LAYOUT_MANAGER_H
#define BARE_GTK_LAYOUT_MANAGER_H

#include <assert.h>
#include <js.h>

#include <gtk/gtk.h>

#include "bridging.h"
#include "layout-child.h"

static js_value_t *
bare_gtk_layout_manager_layout_child(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 2);

  GtkLayoutManager *manager;
  err = bare_gobject_read_type(env, state->registry, argv[0], "layoutManager", GTK_TYPE_LAYOUT_MANAGER, (gpointer *) &manager);
  if (err < 0) return NULL;

  GtkWidget *child;
  err = bare_gobject_read_type(env, state->registry, argv[1], "child", GTK_TYPE_WIDGET, (gpointer *) &child);
  if (err < 0) return NULL;

  if (gtk_widget_get_parent(child) == NULL) {
    err = js_throw_error(env, NULL, "Widget has no parent");
    assert(err == 0);

    return NULL;
  }

  if (gtk_layout_manager_get_widget(manager) != gtk_widget_get_parent(child)) {
    err = js_throw_error(env, NULL, "Widget is not a child of the widget of the layout manager");
    assert(err == 0);

    return NULL;
  }

  if (GTK_LAYOUT_MANAGER_GET_CLASS(manager)->layout_child_type == G_TYPE_INVALID) {
    err = js_throw_error(env, NULL, "Layout manager has no layout children");
    assert(err == 0);

    return NULL;
  }

  GtkLayoutChild *layout_child = gtk_layout_manager_get_layout_child(manager, child);

  if (layout_child) bare_gtk_layout_child__watch(layout_child);

  return bare_gtk__create_tag(env, state, layout_child);
}

#endif // BARE_GTK_LAYOUT_MANAGER_H
