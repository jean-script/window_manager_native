import 'package:flutter/services.dart';

class WindowManagerNative {
  static const _channel = MethodChannel('samples.flutter.dev/manager');

  static Future<void> setSize(int width, int height) {
    return _channel.invokeMethod('setSize', {
      'largura': width,
      'altura': height,
    });
  }

  static Future<void> setPosition(int x, int y) {
    return _channel.invokeMethod('setPosition', {'x': x, 'y': y});
  }

  static Future<void> toggleFullscreen() {
    return _channel.invokeMethod('setFullscreen');
  }
}
