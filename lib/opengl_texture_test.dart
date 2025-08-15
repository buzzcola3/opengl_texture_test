import 'opengl_texture_test_platform_interface.dart';

class OpenglTextureTest {
  Future<String?> getPlatformVersion() {
    return OpenglTextureTestPlatform.instance.getPlatformVersion();
  }

  // Template: forwards to native 'createTexture' and returns a texture id.
  Future<int> createTexture() {
    return OpenglTextureTestPlatform.instance.createTexture();
  }

  Future<void> markTexture() {
    return OpenglTextureTestPlatform.instance.markTexture();
  }

  Future<void> updateChecker() {
    return OpenglTextureTestPlatform.instance.updateChecker();
  }

  Future<List<int>> createTwoTextures() {
    return OpenglTextureTestPlatform.instance.createTwoTextures();
  }

  Future<void> markTextures() {
    return OpenglTextureTestPlatform.instance.markTextures();
  }

  Future<List<int>> createFiveTextures() {
    return OpenglTextureTestPlatform.instance.createFiveTextures();
  }

  Future<void> markAllTextures() {
    return OpenglTextureTestPlatform.instance.markAllTextures();
  }
}
