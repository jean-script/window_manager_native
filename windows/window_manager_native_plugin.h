#ifndef FLUTTER_PLUGIN_WINDOW_MANAGER_NATIVE_PLUGIN_H_
#define FLUTTER_PLUGIN_WINDOW_MANAGER_NATIVE_PLUGIN_H_

#include <flutter/method_channel.h>
#include <flutter/plugin_registrar_windows.h>
#include <memory>

namespace window_manager_native {

class WindowManagerNativePlugin : public flutter::Plugin {
 public:
  static void RegisterWithRegistrar(
      flutter::PluginRegistrarWindows* registrar);

  WindowManagerNativePlugin();
  ~WindowManagerNativePlugin() override;

  WindowManagerNativePlugin(const WindowManagerNativePlugin&) = delete;
  WindowManagerNativePlugin& operator=(const WindowManagerNativePlugin&) = delete;
};

}  // namespace window_manager_native

#endif
