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

  @override
  Future<int> createTexture() async {
    final textureId = await methodChannel.invokeMethod<int>('createTexture');
    if (textureId == null) {
      throw PlatformException(
        code: 'NULL_TEXTURE_ID',
        message: 'Failed to create texture: returned null textureId',
      );
    }
    return textureId;
  }

  Future<void> markTexture() async {
    await methodChannel.invokeMethod('markTexture');
  }

  Future<void> updateChecker() async {
    await methodChannel.invokeMethod('updateChecker');
  }

  Future<List<int>> createTwoTextures() async {
    final result = await methodChannel.invokeMethod<List<dynamic>>('createTwoTextures');
    if (result == null || result.length != 2) {
      throw PlatformException(code: 'CREATE_TWO_FAILED', message: 'Expected two texture IDs');
    }
    return result.map((e) => e as int).toList(growable: false);
  }

  Future<void> markTextures() async {
    await methodChannel.invokeMethod('markTextures');
  }

  Future<List<int>> createFiveTextures() async {
    final list = await methodChannel.invokeMethod<List<dynamic>>('createFiveTextures');
    if (list == null || list.length != 5) {
      throw PlatformException(code: 'CREATE_FIVE_FAILED', message: 'Expected five texture IDs');
    }
    return list.map((e) => e as int).toList(growable: false);
  }

  Future<void> markAllTextures() async {
    await methodChannel.invokeMethod('markAllTextures');
  }
}
