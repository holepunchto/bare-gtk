#ifndef BARE_GTK_OBJECT_H
#define BARE_GTK_OBJECT_H

#include <assert.h>
#include <js.h>

#include <gtk/gtk.h>

#include "adjustment.h"
#include "bridging.h"
#include "editable.h"
#include "entry.h"
#include "event-controller-focus.h"
#include "event-controller-motion.h"
#include "frame-clock.h"
#include "gesture-click.h"
#include "gesture-drag.h"
#include "gesture.h"
#include "message-dialog.h"
#include "settings.h"
#include "switch.h"
#include "text-buffer.h"
#include "widget.h"
#include "window.h"

// The signals each type declares. An object gets those of every type it is,
// so the events of a type and of the types it derives from use different bits.
static const struct {
  GType (*type)(void);
  const bare_gtk_signal_t *signals;
  size_t len;
} bare_gtk__types[] = {
#define V(type, signals) {type, signals, G_N_ELEMENTS(signals)},
  V(gtk_widget_get_type, bare_gtk_widget_signals)
  V(gtk_window_get_type, bare_gtk_window_signals)
  V(gtk_dialog_get_type, bare_gtk_dialog_signals)
  V(gtk_editable_get_type, bare_gtk_editable_signals)
  V(gtk_entry_get_type, bare_gtk_entry_signals)
  V(gtk_switch_get_type, bare_gtk_switch_signals)
  V(gtk_text_buffer_get_type, bare_gtk_text_buffer_signals)
  V(gtk_adjustment_get_type, bare_gtk_adjustment_signals)
  V(gtk_event_controller_focus_get_type, bare_gtk_event_controller_focus_signals)
  V(gtk_event_controller_motion_get_type, bare_gtk_event_controller_motion_signals)
  V(gtk_gesture_get_type, bare_gtk_gesture_signals)
  V(gtk_gesture_click_get_type, bare_gtk_gesture_click_signals)
  V(gtk_gesture_drag_get_type, bare_gtk_gesture_drag_signals)
  V(gdk_frame_clock_get_type, bare_gtk_frame_clock_signals)
  V(gtk_settings_get_type, bare_gtk_settings_signals)
#undef V
};

static js_value_t *
bare_gtk_object_event_mask(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 2);

  GObject *object;
  err = bare_gobject_read_type(env, state->registry, argv[0], "object", G_TYPE_OBJECT, (gpointer *) &object);
  if (err < 0) return NULL;

  uint32_t events;
  err = bare_gtk__read_uint32(env, argv[1], "events", &events);
  if (err < 0) return NULL;

  for (size_t i = 0; i < G_N_ELEMENTS(bare_gtk__types); i++) {
    if (!G_TYPE_CHECK_INSTANCE_TYPE(object, bare_gtk__types[i].type())) continue;

    bare_gtk__connect(state, object, events, bare_gtk__types[i].signals, bare_gtk__types[i].len);
  }

  return NULL;
}

static js_value_t *
bare_gtk_object_type_names(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_gtk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  GObject *object;
  err = bare_gobject_read_type(env, state->registry, argv[0], "object", G_TYPE_OBJECT, (gpointer *) &object);
  if (err < 0) return NULL;

  js_value_t *result;
  err = js_create_array(env, &result);
  assert(err == 0);

  uint32_t i = 0;

  for (GType type = G_OBJECT_TYPE(object); type != 0; type = g_type_parent(type)) {
    js_value_t *name;
    err = js_create_string_utf8(env, (const utf8_t *) g_type_name(type), (size_t) -1, &name);
    assert(err == 0);

    err = js_set_element(env, result, i++, name);
    assert(err == 0);
  }

  return result;
}

#endif // BARE_GTK_OBJECT_H
