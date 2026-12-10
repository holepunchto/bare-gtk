#ifndef BARE_GTK_LAYOUT_CHILD_H
#define BARE_GTK_LAYOUT_CHILD_H

#include <assert.h>
#include <js.h>

#include <gtk/gtk.h>

#include "bridging.h"

// GTK points a layout child at its manager and its widget without holding
// them, and a wrapper can keep the layout child after both are gone, so the
// layout child watches them from when it is first handed out.
typedef struct {
  GWeakRef manager;
  GWeakRef widget;
} bare_gtk_layout_child_owners_t;

static void
bare_gtk_layout_child__on_owners_free(gpointer data) {
  bare_gtk_layout_child_owners_t *owners = data;

  g_weak_ref_clear(&owners->manager);
  g_weak_ref_clear(&owners->widget);

  g_free(owners);
}

static void
bare_gtk_layout_child__watch(GtkLayoutChild *layout_child) {
  if (g_object_get_data(G_OBJECT(layout_child), "bare-gtk-owners") != NULL) return;

  bare_gtk_layout_child_owners_t *owners = g_new(bare_gtk_layout_child_owners_t, 1);

  g_weak_ref_init(&owners->manager, gtk_layout_child_get_layout_manager(layout_child));
  g_weak_ref_init(&owners->widget, gtk_layout_child_get_child_widget(layout_child));

  g_object_set_data_full(G_OBJECT(layout_child), "bare-gtk-owners", owners, bare_gtk_layout_child__on_owners_free);
}

// Both return a new reference, or `NULL` once the owner is gone.
static GtkLayoutManager *
bare_gtk_layout_child__manager(GtkLayoutChild *layout_child) {
  bare_gtk_layout_child_owners_t *owners = g_object_get_data(G_OBJECT(layout_child), "bare-gtk-owners");
  assert(owners);

  return g_weak_ref_get(&owners->manager);
}

static GtkWidget *
bare_gtk_layout_child__widget(GtkLayoutChild *layout_child) {
  bare_gtk_layout_child_owners_t *owners = g_object_get_data(G_OBJECT(layout_child), "bare-gtk-owners");
  assert(owners);

  return g_weak_ref_get(&owners->widget);
}

static void
bare_gtk_layout_child__layout_changed(GtkLayoutChild *layout_child) {
  GtkLayoutManager *manager = bare_gtk_layout_child__manager(layout_child);

  if (manager == NULL) return;

  gtk_layout_manager_layout_changed(manager);

  g_object_unref(manager);
}

static js_value_t *
bare_gtk_layout_child_child_widget(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  GtkLayoutChild *layout_child;
  err = bare_gobject_read_type(env, state->registry, argv[0], "layoutChild", GTK_TYPE_LAYOUT_CHILD, (gpointer *) &layout_child);
  if (err < 0) return NULL;

  GtkWidget *widget = bare_gtk_layout_child__widget(layout_child);

  js_value_t *result = bare_gtk__create_tag(env, state, widget);

  if (widget) g_object_unref(widget);

  return result;
}

#endif // BARE_GTK_LAYOUT_CHILD_H
