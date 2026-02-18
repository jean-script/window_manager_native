#include "include/window_manager_native/window_manager_native_plugin.h"

#include <flutter_linux/flutter_linux.h>
#include <gtk/gtk.h>

#include <cstring>

#define WINDOW_MANAGER_NATIVE_PLUGIN(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST((obj), window_manager_native_plugin_get_type(), \
                              WindowManagerNativePlugin))

struct _WindowManagerNativePlugin {
  GObject parent_instance;
  GtkWindow* window;
  gboolean is_fullscreen;
};

G_DEFINE_TYPE(WindowManagerNativePlugin,
              window_manager_native_plugin,
              g_object_get_type())

// ============================================================
// 🧠 UTIL
// ============================================================

static int get_int_arg(FlValue* args, const char* key) {
  if (!args) return 0;

  FlValue* value = fl_value_lookup_string(args, key);
  if (!value) return 0;

  if (fl_value_get_type(value) == FL_VALUE_TYPE_INT)
    return fl_value_get_int(value);

  if (fl_value_get_type(value) == FL_VALUE_TYPE_STRING)
    return atoi(fl_value_get_string(value));

  return 0;
}

// ============================================================
// 🪟 WINDOW CONTROL
// ============================================================

static void handle_set_size(WindowManagerNativePlugin* self,
                            FlValue* args) {
  int altura = get_int_arg(args, "altura");
  int largura = get_int_arg(args, "largura");

  gtk_window_resize(self->window, largura, altura);
}

static void handle_set_position(WindowManagerNativePlugin* self,
                                FlValue* args) {
  int x = get_int_arg(args, "x");
  int y = get_int_arg(args, "y");

  // ⚠️ Wayland pode ignorar
  gtk_window_move(self->window, x, y);
}

static void handle_fullscreen(WindowManagerNativePlugin* self) {
  if (self->is_fullscreen) {
    gtk_window_unfullscreen(self->window);
    self->is_fullscreen = FALSE;
  } else {
    gtk_window_fullscreen(self->window);
    self->is_fullscreen = TRUE;
  }
}

// ============================================================
// 📡 METHOD HANDLER
// ============================================================

static void handle_method_call(
    WindowManagerNativePlugin* self,
    FlMethodCall* method_call) {

  const gchar* method = fl_method_call_get_name(method_call);
  FlValue* args = fl_method_call_get_args(method_call);

  g_autoptr(FlMethodResponse) response = nullptr;

  if (strcmp(method, "setSize") == 0) {
    handle_set_size(self, args);
    response = FL_METHOD_RESPONSE(fl_method_success_response_new(nullptr));

  } else if (strcmp(method, "setPosition") == 0) {
    handle_set_position(self, args);
    response = FL_METHOD_RESPONSE(fl_method_success_response_new(nullptr));

  } else if (strcmp(method, "setFullscreen") == 0) {
    handle_fullscreen(self);
    response = FL_METHOD_RESPONSE(fl_method_success_response_new(nullptr));

  } else {
    response =
        FL_METHOD_RESPONSE(fl_method_not_implemented_response_new());
  }

  fl_method_call_respond(method_call, response, nullptr);
}

static void method_call_cb(FlMethodChannel* channel,
                           FlMethodCall* method_call,
                           gpointer user_data) {
  WindowManagerNativePlugin* plugin =
      WINDOW_MANAGER_NATIVE_PLUGIN(user_data);
  handle_method_call(plugin, method_call);
}

// ============================================================
// 🔌 REGISTER
// ============================================================

void window_manager_native_plugin_register_with_registrar(
    FlPluginRegistrar* registrar) {

  WindowManagerNativePlugin* plugin =
      WINDOW_MANAGER_NATIVE_PLUGIN(
          g_object_new(window_manager_native_plugin_get_type(), nullptr));

  plugin->is_fullscreen = FALSE;

  // 🔥 PEGAR A VIEW DO FLUTTER
  FlView* view =
      fl_plugin_registrar_get_view(registrar);

  // 🔥 CONVERTER PARA GtkWidget
  GtkWidget* widget = GTK_WIDGET(view);

  // 🔥 PEGAR A JANELA REAL DO RUNNER
  GtkWidget* toplevel =
      gtk_widget_get_toplevel(widget);

  plugin->window = GTK_WINDOW(toplevel);

  g_autoptr(FlStandardMethodCodec) codec =
      fl_standard_method_codec_new();

  g_autoptr(FlMethodChannel) channel =
      fl_method_channel_new(
          fl_plugin_registrar_get_messenger(registrar),
          "window_manager_native",
          FL_METHOD_CODEC(codec));

  fl_method_channel_set_method_call_handler(
      channel,
      method_call_cb,
      g_object_ref(plugin),
      g_object_unref);

  g_object_unref(plugin);
}

// ============================================================
// 🧱 GOBJECT BOILERPLATE
// ============================================================

static void window_manager_native_plugin_dispose(GObject* object) {
  G_OBJECT_CLASS(window_manager_native_plugin_parent_class)
      ->dispose(object);
}

static void window_manager_native_plugin_class_init(
    WindowManagerNativePluginClass* klass) {
  G_OBJECT_CLASS(klass)->dispose =
      window_manager_native_plugin_dispose;
}

static void window_manager_native_plugin_init(
    WindowManagerNativePlugin* self) {}
