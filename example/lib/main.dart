import 'package:flutter/material.dart';
import 'package:flutter/services.dart';
import 'package:opengl_texture_test/opengl_texture_test.dart';

void main() {
  runApp(const MyApp());
}

class MyApp extends StatefulWidget {
  const MyApp({super.key});

  @override
  State<MyApp> createState() => _MyAppState();
}

class _MyAppState extends State<MyApp> {
  String _platformVersion = 'Unknown';
  final _openglTextureTestPlugin = OpenglTextureTest();
  int? _textureId;
  int? _textureId2;
  List<int>? _textureIds5;

  @override
  void initState() {
    super.initState();
    initPlatformState();
  }

  // Platform messages are asynchronous, so we initialize in an async method.
  Future<void> initPlatformState() async {
    String platformVersion;
    // Platform messages may fail, so we use a try/catch PlatformException.
    // We also handle the message potentially returning null.
    try {
      platformVersion =
          await _openglTextureTestPlugin.getPlatformVersion() ??
          'Unknown platform version';
    } on PlatformException {
      platformVersion = 'Failed to get platform version.';
    }

    // If the widget was removed from the tree while the asynchronous platform
    // message was in flight, we want to discard the reply rather than calling
    // setState to update our non-existent appearance.
    if (!mounted) return;

    setState(() {
      _platformVersion = platformVersion;
    });
  }

  Future<void> _createTexture() async {
    try {
      final id = await _openglTextureTestPlugin.createTexture();
      setState(() => _textureId = id);
      // After the Texture widget is in the tree, signal a frame so Flutter
      // requests populate() on the engine thread.
      WidgetsBinding.instance.addPostFrameCallback((_) async {
        try {
          await _openglTextureTestPlugin.markTexture();
        } catch (e) {
          debugPrint('Post-frame markTexture failed: $e');
        }
      });
      print("Created texture with ID: $id");
    } on PlatformException catch (e) {
      debugPrint('createTexture failed: $e');
    }
  }

  Future<void> _createTwoTextures() async {
    try {
      final ids = await _openglTextureTestPlugin.createTwoTextures();
      setState(() {
        _textureId = ids[0];
        _textureId2 = ids[1];
      });
      WidgetsBinding.instance.addPostFrameCallback((_) async {
        try {
          await _openglTextureTestPlugin.markTextures();
        } catch (e) {
          debugPrint('Post-frame markTextures failed: $e');
        }
      });
    } on PlatformException catch (e) {
      debugPrint('createTwoTextures failed: $e');
    }
  }

  Future<void> _createFiveTextures() async {
    try {
      final ids = await _openglTextureTestPlugin.createFiveTextures();
      setState(() => _textureIds5 = ids);
      WidgetsBinding.instance.addPostFrameCallback((_) async {
        try {
          await _openglTextureTestPlugin.markAllTextures();
        } catch (e) {
          debugPrint('Post-frame markAllTextures failed: $e');
        }
      });
    } on PlatformException catch (e) {
      debugPrint('createFiveTextures failed: $e');
    }
  }

  Future<void> _markTexture() async {
    try {
      await _openglTextureTestPlugin.markTexture();
    } on PlatformException catch (e) {
      debugPrint('markTexture failed: $e');
    }
  }

  Future<void> _updateChecker() async {
    try {
      await _openglTextureTestPlugin.updateChecker();
    } on PlatformException catch (e) {
      debugPrint('updateChecker failed: $e');
    }
  }

  @override
  Widget build(BuildContext context) {
    return MaterialApp(
      home: Scaffold(
        appBar: AppBar(title: const Text('Plugin example app')),
        body: Center(
          child: Column(
            mainAxisAlignment: MainAxisAlignment.center,
            children: [
              Text('Running on: $_platformVersion\n'),
              const SizedBox(height: 24),
              ElevatedButton(
                onPressed: _createTexture,
                child: const Text('Create checkerboard texture'),
              ),
              const SizedBox(height: 12),
              ElevatedButton(
                onPressed: _createTwoTextures,
                child: const Text('Create TWO textures'),
              ),
              const SizedBox(height: 12),
              ElevatedButton(
                onPressed: _createFiveTextures,
                child: const Text('Create FIVE textures (diagnostic)'),
              ),
              const SizedBox(height: 12),
              ElevatedButton(
                onPressed: _textureId != null ? _markTexture : null,
                child: const Text('Mark texture frame available'),
              ),
              const SizedBox(height: 12),
              ElevatedButton(
                onPressed: _textureId != null ? _updateChecker : null,
                child: const Text('Update checker (change frame)'),
              ),
              if (_textureId != null) ...[
                const SizedBox(height: 24),
                Container(
                  width: 128,
                  height: 128,
                  color: const Color.fromARGB(122, 244, 67, 54),
                  alignment: Alignment.center,
                  child: Texture(textureId: _textureId!),
                ),
                const SizedBox(height: 8),
                Text('Texture ID: \$_textureId',
                    style: const TextStyle(fontSize: 12, color: Colors.blue)),
              ],
              if (_textureId2 != null) ...[
                const SizedBox(height: 12),
                Container(
                  width: 128,
                  height: 128,
                  color: const Color.fromARGB(122, 33, 150, 243),
                  alignment: Alignment.center,
                  child: Texture(textureId: _textureId2!),
                ),
                const SizedBox(height: 8),
                Text('Texture2 ID: \$_textureId2',
                    style: const TextStyle(fontSize: 12, color: Colors.green)),
              ],
              if (_textureIds5 != null) ...[
                const SizedBox(height: 16),
                Text('Five texture IDs: \${_textureIds5!.join(", ")}',
                    style: const TextStyle(fontSize: 12, color: Colors.purple)),
                const SizedBox(height: 8),
                Wrap(
                  spacing: 8,
                  runSpacing: 8,
                  children: _textureIds5!
                      .map((id) => Container(
                            width: 96,
                            height: 96,
                            color: const Color.fromARGB(40, 0, 0, 0),
                            child: Texture(textureId: id),
                          ))
                      .toList(),
                ),
              ],
            ],
          ),
        ),
      ),
    );
  }
}
