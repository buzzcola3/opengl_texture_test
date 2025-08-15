import 'package:plugin_platform_interface/plugin_platform_interface.dart';

import 'opengl_texture_test_method_channel.dart';

abstract class OpenglTextureTestPlatform extends PlatformInterface {
  /// Constructs a OpenglTextureTestPlatform.
  OpenglTextureTestPlatform() : super(token: _token);

  static final Object _token = Object();

  static OpenglTextureTestPlatform _instance = MethodChannelOpenglTextureTest();

  /// The default instance of [OpenglTextureTestPlatform] to use.
  ///
  /// Defaults to [MethodChannelOpenglTextureTest].
  static OpenglTextureTestPlatform get instance => _instance;

  /// Platform-specific implementations should set this with their own
  /// platform-specific class that extends [OpenglTextureTestPlatform] when
  /// they register themselves.
  static set instance(OpenglTextureTestPlatform instance) {
    PlatformInterface.verifyToken(instance, _token);
    _instance = instance;
  }

  Future<String?> getPlatformVersion() {
    throw UnimplementedError('platformVersion() has not been implemented.');
  }

  // Template: returns a texture id created on the native side.
  Future<int> createTexture() {
    throw UnimplementedError('createTexture() has not been implemented.');
  }

  Future<void> markTexture() {
    throw UnimplementedError('markTexture() has not been implemented.');
  }

  Future<void> updateChecker() {
    throw UnimplementedError('updateChecker() has not been implemented.');
  }

  Future<List<int>> createTwoTextures() {
    throw UnimplementedError('createTwoTextures() has not been implemented.');
  }

  Future<void> markTextures() {
    throw UnimplementedError('markTextures() has not been implemented.');
  }

  Future<List<int>> createFiveTextures() {
    throw UnimplementedError('createFiveTextures() has not been implemented.');
  }

  Future<void> markAllTextures() {
    throw UnimplementedError('markAllTextures() has not been implemented.');
  }
}
