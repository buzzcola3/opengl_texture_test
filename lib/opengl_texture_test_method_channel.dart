import 'package:flutter/foundation.dart';
import 'package:flutter/services.dart';

import 'opengl_texture_test_platform_interface.dart';

/// An implementation of [OpenglTextureTestPlatform] that uses method channels.
class MethodChannelOpenglTextureTest extends OpenglTextureTestPlatform {
  /// The method channel used to interact with the native platform.
  @visibleForTesting
  final methodChannel = const MethodChannel('opengl_texture_test');

  @override
  Future<String?> getPlatformVersion() async {
    final version = await methodChannel.invokeMethod<String>(
      'getPlatformVersion',
    );
    return version;
  }
}
