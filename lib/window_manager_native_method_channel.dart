import 'package:flutter/foundation.dart';
import 'package:flutter/services.dart';

import 'window_manager_native_platform_interface.dart';

/// An implementation of [WindowManagerNativePlatform] that uses method channels.
class MethodChannelWindowManagerNative extends WindowManagerNativePlatform {
  /// The method channel used to interact with the native platform.
  @visibleForTesting
  final methodChannel = const MethodChannel('window_manager_native');

  @override
  Future<String?> getPlatformVersion() async {
    final version = await methodChannel.invokeMethod<String>('getPlatformVersion');
    return version;
  }
}
