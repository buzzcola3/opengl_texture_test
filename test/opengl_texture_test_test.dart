import 'package:flutter_test/flutter_test.dart';
import 'package:opengl_texture_test/opengl_texture_test.dart';
import 'package:opengl_texture_test/opengl_texture_test_platform_interface.dart';
import 'package:opengl_texture_test/opengl_texture_test_method_channel.dart';
import 'package:plugin_platform_interface/plugin_platform_interface.dart';

class MockOpenglTextureTestPlatform
    with MockPlatformInterfaceMixin
    implements OpenglTextureTestPlatform {

  @override
  Future<String?> getPlatformVersion() => Future.value('42');
}

void main() {
  final OpenglTextureTestPlatform initialPlatform = OpenglTextureTestPlatform.instance;

  test('$MethodChannelOpenglTextureTest is the default instance', () {
    expect(initialPlatform, isInstanceOf<MethodChannelOpenglTextureTest>());
  });

  test('getPlatformVersion', () async {
    OpenglTextureTest openglTextureTestPlugin = OpenglTextureTest();
    MockOpenglTextureTestPlatform fakePlatform = MockOpenglTextureTestPlatform();
    OpenglTextureTestPlatform.instance = fakePlatform;

    expect(await openglTextureTestPlugin.getPlatformVersion(), '42');
  });
}
