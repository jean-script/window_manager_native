#include "include/window_manager_native/window_manager_native_plugin_c_api.h"

#include <flutter/plugin_registrar_windows.h>

#include "window_manager_native_plugin.h"

void WindowManagerNativePluginCApiRegisterWithRegistrar(
    FlutterDesktopPluginRegistrarRef registrar) {
  window_manager_native::WindowManagerNativePlugin::RegisterWithRegistrar(
      flutter::PluginRegistrarManager::GetInstance()
          ->GetRegistrar<flutter::PluginRegistrarWindows>(registrar));
}
