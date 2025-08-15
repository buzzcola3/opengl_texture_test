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
  final _openglTextureTestPlugin = OpenglTextureTest();
  int? _textureId;
  // Single texture only

  @override
  void initState() {
    super.initState();
  }

  Future<void> _createTexture() async {
    try {
      final id = await _openglTextureTestPlugin.createTexture();
      setState(() => _textureId = id);
      print("Created texture with ID: $id");
    } on PlatformException catch (e) {
      debugPrint('createTexture failed: $e');
    }
  }

  // Removed multi-texture diagnostic helpers



  @override
  Widget build(BuildContext context) {
    return MaterialApp(
      home: Scaffold(
        appBar: AppBar(title: const Text('Plugin example app')),
        body: Center(
          child: Column(
            mainAxisAlignment: MainAxisAlignment.center,
            children: [
              const SizedBox(height: 16),
              ElevatedButton(
                onPressed: _createTexture,
                child: const Text('Create checkerboard texture'),
              ),
              // Single-texture minimal controls (no explicit mark)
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
              // Only single texture preview remains
            ],
          ),
        ),
      ),
    );
  }
}
