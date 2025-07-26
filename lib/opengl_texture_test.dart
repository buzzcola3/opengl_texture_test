import 'opengl_texture_test_platform_interface.dart';

class OpenglTextureTest {
  Future<String?> getPlatformVersion() {
    return OpenglTextureTestPlatform.instance.getPlatformVersion();
  }

  Future<int> createTexture() {
    return OpenglTextureTestPlatform.instance.createTexture();
  }
}
