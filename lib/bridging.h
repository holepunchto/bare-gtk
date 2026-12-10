#ifndef BARE_GTK_BRIDGING_H
#define BARE_GTK_BRIDGING_H

#include <assert.h>
#include <glib.h>
#include <js.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <utf.h>

#include <gtk/gtk.h>

#include "registry.h"

// What the addon keeps between calls. It belongs to one instantiation, because
// an addon can be loaded more than once in a process. Bindings reach it through
// their data pointer, and signal handlers through the object they are connected
// to.
typedef struct {
  bare_gobject_registry_t *registry;
  js_env_t *env;

  GHashTable *events;

  // The wrappers of the windows that have not been destroyed, by window, and
  // the handler that notices when they are.
  GHashTable *windows;
  gulong toplevels_changed;
} bare_gtk_state_t;

// The signals an instantiation has connected on one object, as the bits of the
// events they report and a handler for each bit.
typedef struct {
  uint32_t events;
  gulong handlers[32];
} bare_gtk_observer_t;

// A signal that reports the event `event`, which is one bit.
typedef struct {
  uint32_t event;
  const char *signal;
  GCallback callback;
} bare_gtk_signal_t;

static void
bare_gtk__on_observed_gone(gpointer data, GObject *object);

static void
bare_gtk__on_state_release(js_env_t *env, void *data, void *finalize_hint) {
  bare_gtk_state_t *state = data;

  GHashTableIter iter;
  gpointer object;
  gpointer value;

  g_hash_table_iter_init(&iter, state->events);

  while (g_hash_table_iter_next(&iter, &object, &value)) {
    bare_gtk_observer_t *observer = value;

    for (int i = 0; i < 32; i++) {
      if (observer->handlers[i] != 0) g_signal_handler_disconnect(object, observer->handlers[i]);
    }

    g_object_weak_unref(G_OBJECT(object), bare_gtk__on_observed_gone, state);
  }

  g_hash_table_destroy(state->events);

  if (state->toplevels_changed != 0) {
    g_signal_handler_disconnect(gtk_window_get_toplevels(), state->toplevels_changed);
  }

  g_hash_table_iter_init(&iter, state->windows);

  while (g_hash_table_iter_next(&iter, &object, &value)) {
    int err = js_delete_reference(env, value);
    assert(err == 0);
  }

  g_hash_table_destroy(state->windows);

  bare_gobject_registry_release(state->registry);

  g_free(state);
}

static bare_gtk_state_t *
bare_gtk_state_create(js_env_t *env, js_value_t *exports) {
  int err;

  bare_gtk_state_t *state = g_new0(bare_gtk_state_t, 1);

  state->registry = bare_gobject_registry_create(env, exports);
  state->env = env;

  // The registry releases itself when `exports` is finalized too, which can
  // happen before the state is released.
  bare_gobject_registry_retain(state->registry);

  state->events = g_hash_table_new_full(NULL, NULL, NULL, g_free);

  state->windows = g_hash_table_new(NULL, NULL);

  err = js_add_finalizer(env, exports, state, bare_gtk__on_state_release, NULL, NULL);
  assert(err == 0);

  return state;
}

static int
bare_gtk__read_bool(js_env_t *env, js_value_t *value, const char *name, bool *result) {
  int err;

  bool is;
  err = js_is_boolean(env, value, &is);
  assert(err == 0);

  if (!is) {
    err = js_throw_type_errorf(env, NULL, "Expected '%s' to be a boolean", name);
    assert(err == 0);

    return -1;
  }

  err = js_get_value_bool(env, value, result);
  assert(err == 0);

  return 0;
}

static int
bare_gtk__read_number(js_env_t *env, js_value_t *value, const char *name) {
  int err;

  bool is;
  err = js_is_number(env, value, &is);
  assert(err == 0);

  if (!is) {
    err = js_throw_type_errorf(env, NULL, "Expected '%s' to be a number", name);
    assert(err == 0);

    return -1;
  }

  return 0;
}

static int
bare_gtk__read_int32(js_env_t *env, js_value_t *value, const char *name, int32_t *result) {
  int err;

  err = bare_gtk__read_number(env, value, name);
  if (err < 0) return err;

  err = js_get_value_int32(env, value, result);
  assert(err == 0);

  return 0;
}

static int
bare_gtk__read_uint32(js_env_t *env, js_value_t *value, const char *name, uint32_t *result) {
  int err;

  err = bare_gtk__read_number(env, value, name);
  if (err < 0) return err;

  err = js_get_value_uint32(env, value, result);
  assert(err == 0);

  return 0;
}

static int
bare_gtk__read_double(js_env_t *env, js_value_t *value, const char *name, double *result) {
  int err;

  err = bare_gtk__read_number(env, value, name);
  if (err < 0) return err;

  err = js_get_value_double(env, value, result);
  assert(err == 0);

  return 0;
}

static int
bare_gtk__read_string(js_env_t *env, js_value_t *value, const char *name, char **result) {
  int err;

  bool is;
  err = js_is_string(env, value, &is);
  assert(err == 0);

  if (!is) {
    err = js_throw_type_errorf(env, NULL, "Expected '%s' to be a string", name);
    assert(err == 0);

    return -1;
  }

  size_t len;
  err = js_get_value_string_utf8(env, value, NULL, 0, &len);
  assert(err == 0);

  char *str = g_malloc(len + 1);

  err = js_get_value_string_utf8(env, value, (utf8_t *) str, len + 1, NULL);
  assert(err == 0);

  if (strlen(str) != len) {
    g_free(str);

    err = js_throw_type_errorf(env, NULL, "Expected '%s' to not contain null bytes", name);
    assert(err == 0);

    return -1;
  }

  *result = str;

  return 0;
}

static int
bare_gtk__read_string_or_null(js_env_t *env, js_value_t *value, const char *name, char **result) {
  int err;

  bool is;
  err = js_is_null(env, value, &is);
  assert(err == 0);

  if (is) {
    *result = NULL;

    return 0;
  }

  return bare_gtk__read_string(env, value, name, result);
}

// A GTK call that fails sets a `GError`, which becomes an `Error` with the
// message, code and domain of the `GError`.
static js_value_t *
bare_gtk__create_error(js_env_t *env, GError *error) {
  int err;

  js_value_t *message;
  err = js_create_string_utf8(env, (const utf8_t *) error->message, (size_t) -1, &message);
  assert(err == 0);

  js_value_t *result;
  err = js_create_error(env, NULL, message, &result);
  assert(err == 0);

  js_value_t *code;
  err = js_create_int32(env, error->code, &code);
  assert(err == 0);

  err = js_set_named_property(env, result, "code", code);
  assert(err == 0);

  js_value_t *domain;
  err = js_create_string_utf8(env, (const utf8_t *) g_quark_to_string(error->domain), (size_t) -1, &domain);
  assert(err == 0);

  err = js_set_named_property(env, result, "domain", domain);
  assert(err == 0);

  return result;
}

static int
bare_gtk__throw(js_env_t *env, GError *error) {
  int err = js_throw(env, bare_gtk__create_error(env, error));
  assert(err == 0);

  g_error_free(error);

  return -1;
}

static int
bare_gtk__read_type_or_null(js_env_t *env, bare_gobject_registry_t *registry, js_value_t *value, const char *name, GType type, gpointer *result) {
  int err;

  bool is;
  err = js_is_null(env, value, &is);
  assert(err == 0);

  if (is) {
    *result = NULL;

    return 0;
  }

  return bare_gobject_read_type(env, registry, value, name, type, result);
}

static js_value_t *
bare_gtk__create_tag(js_env_t *env, bare_gtk_state_t *state, gpointer object) {
  int err;

  js_value_t *result;

  if (object) {
    err = js_create_uint32(env, bare_gobject_tag(state->registry, object), &result);
  } else {
    err = js_get_null(env, &result);
  }

  assert(err == 0);

  return result;
}

// Create a plain object with a number for each name, such as a struct or the
// out parameters of a call.
static js_value_t *
bare_gtk__create_numbers(js_env_t *env, size_t len, const char *const names[], const double values[]) {
  int err;

  js_value_t *result;
  err = js_create_object(env, &result);
  assert(err == 0);

  for (size_t i = 0; i < len; i++) {
    js_value_t *value;
    err = js_create_double(env, values[i], &value);
    assert(err == 0);

    err = js_set_named_property(env, result, names[i], value);
    assert(err == 0);
  }

  return result;
}

// Create the out parameters of a call that gets the bounds of a selection,
// with whether the selection is not empty as `result`.
static js_value_t *
bare_gtk__create_selection_bounds(js_env_t *env, bool selected, const char *start_name, double start, const char *end_name, double end) {
  int err;

  js_value_t *result = bare_gtk__create_numbers(env, 2, (const char *[]) {start_name, end_name}, (const double[]) {start, end});

  js_value_t *value;
  err = js_get_boolean(env, selected, &value);
  assert(err == 0);

  err = js_set_named_property(env, result, "result", value);
  assert(err == 0);

  return result;
}

// Each instantiation connects its own signals on an object, because objects
// such as `GtkSettings` are shared by the whole process. The weak reference
// removes the entry when the object goes away, which disconnects its signals.
static void
bare_gtk__on_observed_gone(gpointer data, GObject *object) {
  bare_gtk_state_t *state = data;

  g_hash_table_remove(state->events, object);
}

// Connect the signals among `signals` whose events are in `events`, and
// disconnect the others. The handlers get the state as their data.
static void
bare_gtk__connect(bare_gtk_state_t *state, gpointer object, uint32_t events, const bare_gtk_signal_t signals[], size_t len) {
  bare_gtk_observer_t *observer = g_hash_table_lookup(state->events, object);

  if (observer == NULL) {
    observer = g_new0(bare_gtk_observer_t, 1);

    g_hash_table_insert(state->events, object, observer);

    g_object_weak_ref(G_OBJECT(object), bare_gtk__on_observed_gone, state);
  }

  for (size_t i = 0; i < len; i++) {
    const bare_gtk_signal_t *signal = &signals[i];

    if (((observer->events ^ events) & signal->event) == 0) continue;

    gulong *handler = &observer->handlers[g_bit_nth_lsf(signal->event, -1)];

    if (events & signal->event) {
      *handler = g_signal_connect(object, signal->signal, signal->callback, state);

      observer->events |= signal->event;
    } else {
      g_signal_handler_disconnect(object, *handler);

      *handler = 0;

      observer->events &= ~signal->event;
    }
  }
}

// JavaScript cannot be called while an exception is pending, as that exception
// belongs to the call that is still running.
static bool
bare_gtk__can_call(js_env_t *env) {
  bool pending;
  int err = js_is_exception_pending(env, &pending);
  assert(err == 0);

  return !pending;
}

// A listener or an answer cannot throw into GTK, so what it throws is reported
// as an uncaught exception. When the call came from the main loop, libjs has
// reported it already.
static int
bare_gtk__call(js_env_t *env, js_value_t *receiver, js_value_t *fn, size_t argc, js_value_t *const argv[], js_value_t **result) {
  int err = js_call_function(env, receiver, fn, argc, argv, result);

  if (err == js_pending_exception) {
    js_value_t *error;
    err = js_get_and_clear_last_exception(env, &error);
    assert(err == 0);

    err = js_fatal_exception(env, error);
    assert(err == 0);

    return -1;
  }

  return err < 0 ? -1 : 0;
}

static void
bare_gtk__report_type_error(js_env_t *env, const char *message) {
  int err;

  js_value_t *string;
  err = js_create_string_utf8(env, (const utf8_t *) message, (size_t) -1, &string);
  assert(err == 0);

  js_value_t *error;
  err = js_create_type_error(env, NULL, string, &error);
  assert(err == 0);

  err = js_fatal_exception(env, error);
  assert(err == 0);
}

static void
bare_gtk__call_method(bare_gtk_state_t *state, gpointer object, const char *name, size_t argc, js_value_t *const argv[]) {
  int err;

  js_env_t *env = state->env;

  js_value_t *wrapper = bare_gobject_lookup(env, state->registry, object);

  if (wrapper == NULL) return;

  js_value_t *fn;
  err = js_get_named_property(env, wrapper, name, &fn);
  assert(err == 0);

  bare_gtk__call(env, wrapper, fn, argc, argv, NULL);
}

static void
bare_gtk__emit(bare_gtk_state_t *state, gpointer object, const char *event, size_t argc, const double args[]) {
  int err;

  js_env_t *env = state->env;

  if (!bare_gtk__can_call(env)) return;

  js_handle_scope_t *scope;
  err = js_open_handle_scope(env, &scope);
  assert(err == 0);

  js_value_t *argv[8];

  assert(argc + 1 <= 8);

  err = js_create_string_utf8(env, (const utf8_t *) event, (size_t) -1, &argv[0]);
  assert(err == 0);

  for (size_t i = 0; i < argc; i++) {
    err = js_create_double(env, args[i], &argv[i + 1]);
    assert(err == 0);
  }

  bare_gtk__call_method(state, object, "emit", argc + 1, argv);

  err = js_close_handle_scope(env, scope);
  assert(err == 0);
}

// Emits `event` with an argument for each character of `format`: `s` for a
// string, which may be `NULL`, `i` for an `int` and `d` for a `double`.
static void
bare_gtk__emitf(bare_gtk_state_t *state, gpointer object, const char *event, const char *format, ...) {
  int err;

  js_env_t *env = state->env;

  if (!bare_gtk__can_call(env)) return;

  js_handle_scope_t *scope;
  err = js_open_handle_scope(env, &scope);
  assert(err == 0);

  js_value_t *argv[8];

  size_t argc = strlen(format) + 1;

  assert(argc <= 8);

  err = js_create_string_utf8(env, (const utf8_t *) event, (size_t) -1, &argv[0]);
  assert(err == 0);

  va_list args;
  va_start(args, format);

  for (size_t i = 1; i < argc; i++) {
    switch (format[i - 1]) {
    case 's': {
      const char *string = va_arg(args, const char *);

      if (string == NULL) err = js_get_null(env, &argv[i]);
      else err = js_create_string_utf8(env, (const utf8_t *) string, (size_t) -1, &argv[i]);
      break;
    }
    case 'i':
      err = js_create_int32(env, va_arg(args, int), &argv[i]);
      break;
    case 'd':
      err = js_create_double(env, va_arg(args, double), &argv[i]);
      break;
    default:
      assert(false);
    }

    assert(err == 0);
  }

  va_end(args);

  bare_gtk__call_method(state, object, "emit", argc, argv);

  err = js_close_handle_scope(env, scope);
  assert(err == 0);
}

// Defines `fn` as a handler of `notify` that emits `event` with no arguments.
#define BARE_GTK_NOTIFY(fn, event) \
  static void \
  fn(GObject *object, GParamSpec *spec, gpointer data) { \
    bare_gtk__emit(data, object, event, 0, NULL); \
  }

// Calls the method `name` of the wrapper of `object` for a boolean answer, or
// returns `fallback` if there is no wrapper or no boolean answer.
static gboolean
bare_gtk__answer_boolean(bare_gtk_state_t *state, gpointer object, const char *name, gboolean fallback) {
  int err;

  js_env_t *env = state->env;

  if (!bare_gtk__can_call(env)) return fallback;

  js_handle_scope_t *scope;
  err = js_open_handle_scope(env, &scope);
  assert(err == 0);

  bool answer = fallback;

  js_value_t *wrapper = bare_gobject_lookup(env, state->registry, object);

  if (wrapper) {
    js_value_t *fn;
    err = js_get_named_property(env, wrapper, name, &fn);
    assert(err == 0);

    js_value_t *result;
    err = bare_gtk__call(env, wrapper, fn, 0, NULL, &result);

    if (err == 0) {
      bool is;
      err = js_is_boolean(env, result, &is);
      assert(err == 0);

      if (is) {
        err = js_get_value_bool(env, result, &answer);
        assert(err == 0);
      } else {
        bare_gtk__report_type_error(env, "Expected the answer to be a boolean");
      }
    }
  }

  err = js_close_handle_scope(env, scope);
  assert(err == 0);

  return answer;
}

#endif // BARE_GTK_BRIDGING_H
