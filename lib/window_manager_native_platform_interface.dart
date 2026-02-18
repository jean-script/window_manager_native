import 'package:plugin_platform_interface/plugin_platform_interface.dart';

import 'window_manager_native_method_channel.dart';

abstract class WindowManagerNativePlatform extends PlatformInterface {
  /// Constructs a WindowManagerNativePlatform.
  WindowManagerNativePlatform() : super(token: _token);

  static final Object _token = Object();

  static WindowManagerNativePlatform _instance = MethodChannelWindowManagerNative();

  /// The default instance of [WindowManagerNativePlatform] to use.
  ///
  /// Defaults to [MethodChannelWindowManagerNative].
  static WindowManagerNativePlatform get instance => _instance;

  /// Platform-specific implementations should set this with their own
  /// platform-specific class that extends [WindowManagerNativePlatform] when
  /// they register themselves.
  static set instance(WindowManagerNativePlatform instance) {
    PlatformInterface.verifyToken(instance, _token);
    _instance = instance;
  }

  Future<String?> getPlatformVersion() {
    throw UnimplementedError('platformVersion() has not been implemented.');
  }
}
