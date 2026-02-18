#include "window_manager_native_plugin.h"

#include <windows.h>

#include <flutter/method_channel.h>
#include <flutter/plugin_registrar_windows.h>
#include <flutter/standard_method_codec.h>

using flutter::EncodableMap;
using flutter::EncodableValue;

namespace window_manager_native {

// Construtor / destrutor
WindowManagerNativePlugin::WindowManagerNativePlugin() {}

WindowManagerNativePlugin::~WindowManagerNativePlugin() {}


// ===============================
// REGISTRO DO PLUGIN
// ===============================

void WindowManagerNativePlugin::RegisterWithRegistrar(
    flutter::PluginRegistrarWindows* registrar) {

  auto plugin = std::make_unique<WindowManagerNativePlugin>();

  auto channel =
      std::make_unique<flutter::MethodChannel<EncodableValue>>(
          registrar->messenger(),
          "window_manager_native",
          &flutter::StandardMethodCodec::GetInstance());

  HWND hwnd = registrar->GetView()->GetNativeWindow();

  channel->SetMethodCallHandler(
      [hwnd](const flutter::MethodCall<EncodableValue>& call,
             std::unique_ptr<flutter::MethodResult<EncodableValue>> result) {

        if (call.method_name() == "setSize") {

          const auto* args =
              std::get_if<EncodableMap>(call.arguments());

          if (!args) {
            result->Error("INVALID_ARGS");
            return;
          }

          auto w = args->find(EncodableValue("largura"));
          auto h = args->find(EncodableValue("altura"));

          if (w == args->end() || h == args->end()) {
            result->Error("MISSING_ARGS");
            return;
          }

          int width = std::get<int>(w->second);
          int height = std::get<int>(h->second);

          SetWindowPos(hwnd, NULL, 0, 0,
                       width, height,
                       SWP_NOMOVE | SWP_NOZORDER);

          result->Success();
        }

        else if (call.method_name() == "setPosition") {

          const auto* args =
              std::get_if<EncodableMap>(call.arguments());

          if (!args) {
            result->Error("INVALID_ARGS");
            return;
          }

          auto x_it = args->find(EncodableValue("x"));
          auto y_it = args->find(EncodableValue("y"));

          if (x_it == args->end() || y_it == args->end()) {
            result->Error("MISSING_ARGS");
            return;
          }

          int x = std::get<int>(x_it->second);
          int y = std::get<int>(y_it->second);

          RECT rect;
          GetWindowRect(hwnd, &rect);

          SetWindowPos(hwnd, NULL,
                       x, y,
                       rect.right - rect.left,
                       rect.bottom - rect.top,
                       SWP_NOZORDER);

          result->Success();
        }

        else if (call.method_name() == "setFullscreen") {

          static bool is_fullscreen = false;
          static WINDOWPLACEMENT previous =
              { sizeof(WINDOWPLACEMENT) };

          if (!is_fullscreen) {

            GetWindowPlacement(hwnd, &previous);

            SetWindowLong(hwnd, GWL_STYLE,
                          WS_POPUP | WS_VISIBLE);

            MONITORINFO mi = { sizeof(mi) };
            GetMonitorInfo(
                MonitorFromWindow(hwnd,
                MONITOR_DEFAULTTONEAREST),
                &mi);

            SetWindowPos(hwnd, HWND_TOP,
                         mi.rcMonitor.left,
                         mi.rcMonitor.top,
                         mi.rcMonitor.right -
                         mi.rcMonitor.left,
                         mi.rcMonitor.bottom -
                         mi.rcMonitor.top,
                         SWP_FRAMECHANGED);

            is_fullscreen = true;
          } else {

            SetWindowLong(hwnd, GWL_STYLE,
                          WS_OVERLAPPEDWINDOW | WS_VISIBLE);

            SetWindowPlacement(hwnd, &previous);

            SetWindowPos(hwnd, NULL, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE |
                         SWP_NOZORDER | SWP_FRAMECHANGED);

            is_fullscreen = false;
          }

          result->Success();
        }

        else {
          result->NotImplemented();
        }
      });

  registrar->AddPlugin(std::move(plugin));
}

}  // namespace window_manager_native
