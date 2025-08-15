import 'opengl_texture_test_platform_interface.dart';

class OpenglTextureTest {
  Future<String?> getPlatformVersion() {
    return OpenglTextureTestPlatform.instance.getPlatformVersion();
  }

  // Template: forwards to native 'createTexture' and returns a texture id.
  Future<int> createTexture() {
    return OpenglTextureTestPlatform.instance.createTexture();
  }
}
