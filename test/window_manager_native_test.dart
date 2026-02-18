// import 'package:flutter_test/flutter_test.dart';
// import 'package:window_manager_native/window_manager_native.dart';
// import 'package:window_manager_native/window_manager_native_platform_interface.dart';
// import 'package:window_manager_native/window_manager_native_method_channel.dart';
// import 'package:plugin_platform_interface/plugin_platform_interface.dart';

// class MockWindowManagerNativePlatform
//     with MockPlatformInterfaceMixin
//     implements WindowManagerNativePlatform {

//   @override
//   Future<String?> getPlatformVersion() => Future.value('42');
// }

// void main() {
//   final WindowManagerNativePlatform initialPlatform = WindowManagerNativePlatform.instance;

//   test('$MethodChannelWindowManagerNative is the default instance', () {
//     expect(initialPlatform, isInstanceOf<MethodChannelWindowManagerNative>());
//   });

//   test('getPlatformVersion', () async {
//     WindowManagerNative windowManagerNativePlugin = WindowManagerNative();
//     MockWindowManagerNativePlatform fakePlatform = MockWindowManagerNativePlatform();
//     WindowManagerNativePlatform.instance = fakePlatform;

//     expect(await windowManagerNativePlugin.getPlatformVersion(), '42');
//   });
// }
