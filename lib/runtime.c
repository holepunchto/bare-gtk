#include <assert.h>
#include <bare.h>
#include <js.h>
#include <path.h>
#include <rlimit.h>
#include <signal.h>
#include <stdbool.h>
#include <unistd.h>
#include <uv.h>

#include <gtk/gtk.h>

static uv_barrier_t bare__platform_ready;
static uv_async_t bare__platform_shutdown;
static uv_thread_t bare__platform_thread;
static js_platform_t *bare__platform;

static uv_loop_t *bare__loop;
static uv_async_t bare__shutdown;
static bare_t *bare;

typedef struct {
  GSource source;
  gpointer poll;
} bare__source_t;

static GSource *bare__source;

static bool bare__exited;

GtkApplication *bare_gtk_app;

extern char __bare_identifier[] __attribute__((weak));

static void
bare__on_shutdown(uv_async_t *handle) {
  uv_close((uv_handle_t *) handle, NULL);
}

static void
bare__on_platform_thread(void *data) {
  int err;

  uv_loop_t loop;
  err = uv_loop_init(&loop);
  assert(err == 0);

  err = uv_async_init(&loop, &bare__platform_shutdown, bare__on_shutdown);
  assert(err == 0);

  err = js_create_platform(&loop, NULL, &bare__platform);
  assert(err == 0);

  uv_barrier_wait(&bare__platform_ready);

  err = uv_run(&loop, UV_RUN_DEFAULT);
  assert(err == 0);

  err = js_destroy_platform(bare__platform);
  assert(err == 0);

  err = uv_run(&loop, UV_RUN_DEFAULT);
  assert(err == 0);

  err = uv_loop_close(&loop);
  assert(err == 0);
}

static gboolean
bare__on_prepare(GSource *source, gint *timeout) {
  if (bare__exited) {
    *timeout = -1;

    return FALSE;
  }

  uv_update_time(bare__loop);

  *timeout = uv_backend_timeout(bare__loop);

  return *timeout == 0;
}

static gboolean
bare__on_check(GSource *source) {
  if (bare__exited) return FALSE;

  bare__source_t *self = (bare__source_t *) source;

  if (g_source_query_unix_fd(source, self->poll) & G_IO_IN) return TRUE;

  uv_update_time(bare__loop);

  return uv_backend_timeout(bare__loop) == 0;
}

static gboolean
bare__on_dispatch(GSource *source, GSourceFunc callback, gpointer data) {
  int err;

  err = bare_run(bare, UV_RUN_NOWAIT);
  assert(err >= 0);

  return G_SOURCE_CONTINUE;
}

static GSourceFuncs bare__source_funcs = {
  .prepare = bare__on_prepare,
  .check = bare__on_check,
  .dispatch = bare__on_dispatch,
};

static void
bare__on_exit(bare_t *bare, void *data) {
  bare__exited = true;

  g_application_quit(G_APPLICATION(bare_gtk_app));
}

static void
bare__on_activate(GtkApplication *app, gpointer data) {}

static void
bare__on_window_added(GtkApplication *app, GtkWindow *window, gpointer data) {
  g_signal_handlers_disconnect_by_func(app, bare__on_window_added, data);

  g_application_release(G_APPLICATION(app));
}

static void
bare__on_startup(GtkApplication *app, gpointer data) {
  int err;

  // An application without windows quits as soon as it starts, so it is held
  // until the first window holds it instead. Like on macOS, it then quits when
  // its last window closes.
  g_application_hold(G_APPLICATION(app));

  g_signal_connect(app, "window-added", G_CALLBACK(bare__on_window_added), NULL);

  size_t len;

  char bin[4096];
  len = sizeof(bin);

  err = uv_exepath(bin, &len);
  assert(err == 0);

  size_t dir;
  err = path_dirname(bin, &dir, path_behavior_system);
  assert(err == 0);

  char entry[4096];
  len = 4096;

  err = path_join(
    (const char *[]) {bin, "..", "..", "share", &bin[dir], "app.bundle", NULL},
    entry,
    &len,
    path_behavior_system
  );
  assert(err == 0);

  err = bare_load(bare, entry, NULL, NULL);
  (void) err;

  bare__source = g_source_new(&bare__source_funcs, sizeof(bare__source_t));

  bare__source_t *self = (bare__source_t *) bare__source;

  self->poll = g_source_add_unix_fd(bare__source, uv_backend_fd(bare__loop), G_IO_IN);

  g_source_attach(bare__source, NULL);
}

int
main(int argc, char *argv[]) {
  int err;

#ifdef SIGPIPE
  signal(SIGPIPE, SIG_IGN);
#endif

  err = rlimit_set(rlimit_open_files, rlimit_infer);
  assert(err == 0);

  uv_disable_stdio_inheritance();

  argv = uv_setup_args(argc, argv);

  err = uv_barrier_init(&bare__platform_ready, 2);
  assert(err == 0);

  err = uv_thread_create(&bare__platform_thread, bare__on_platform_thread, NULL);
  assert(err == 0);

  uv_barrier_wait(&bare__platform_ready);

  uv_barrier_destroy(&bare__platform_ready);

  bare__loop = uv_default_loop();

  size_t len;

  char bin[4096];
  len = sizeof(bin);

  err = uv_exepath(bin, &len);
  assert(err == 0);

  size_t dir;
  err = path_dirname(bin, &dir, path_behavior_system);
  assert(err == 0);

  char preflight[4096];
  len = 4096;

  err = path_join(
    (const char *[]) {bin, "..", "..", "share", &bin[dir], "preflight.bundle", NULL},
    preflight,
    &len,
    path_behavior_system
  );
  assert(err == 0);

  uv_fs_t fs;
  err = uv_fs_access(bare__loop, &fs, preflight, R_OK, NULL);

  if (err == 0) {
    err = bare_setup(bare__loop, bare__platform, NULL, argc, (const char **) argv, NULL, &bare);
    assert(err == 0);

    err = bare_load(bare, preflight, NULL, NULL);
    (void) err;

    err = bare_run(bare, UV_RUN_DEFAULT);
    assert(err == 0);

    int exit_code;
    err = bare_teardown(bare, UV_RUN_DEFAULT, &exit_code);
    assert(err == 0);

    if (exit_code != 0) _exit(exit_code);
  }

  err = uv_async_init(bare__loop, &bare__shutdown, bare__on_shutdown);
  assert(err == 0);

  err = bare_setup(bare__loop, bare__platform, NULL, argc, (const char **) argv, NULL, &bare);
  assert(err == 0);

  err = bare_on_exit(bare, bare__on_exit, NULL);
  assert(err == 0);

  GtkApplication *app = bare_gtk_app = gtk_application_new(__bare_identifier, 0);

  g_signal_connect(app, "activate", G_CALLBACK(bare__on_activate), NULL);

  g_signal_connect(app, "startup", G_CALLBACK(bare__on_startup), NULL);

  g_application_run(G_APPLICATION(app), argc, argv);

  g_source_destroy(bare__source);

  g_source_unref(bare__source);

  err = uv_async_send(&bare__shutdown);
  assert(err == 0);

  if (!bare__exited) {
    err = bare_terminate(bare);
    assert(err == 0);

    err = bare_run(bare, UV_RUN_DEFAULT);
    assert(err == 0);
  }

  int exit_code;
  err = bare_teardown(bare, UV_RUN_DEFAULT, &exit_code);
  assert(err == 0);

  err = uv_loop_close(bare__loop);
  assert(err == 0);

  err = uv_async_send(&bare__platform_shutdown);
  assert(err == 0);

  uv_thread_join(&bare__platform_thread);

  return exit_code;
}
