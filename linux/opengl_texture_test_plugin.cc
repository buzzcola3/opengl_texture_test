#include "include/opengl_texture_test/opengl_texture_test_plugin.h"

#include <flutter_linux/flutter_linux.h>
#include <glib-object.h>
#include "opengl_rgba_texture.h"

#include "opengl_texture_test_plugin_private.h"

#define OPENGL_TEXTURE_TEST_PLUGIN(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST((obj), opengl_texture_test_plugin_get_type(), \
                              OpenglTextureTestPlugin))

struct _OpenglTextureTestPlugin {
  GObject parent_instance;
  FlTextureRegistrar *texture_registrar;
  TextureRGBA* texture;       // Owned TextureRGBA instance
  int64_t texture_id;         // Registered texture id
};

G_DEFINE_TYPE(OpenglTextureTestPlugin, opengl_texture_test_plugin, g_object_get_type())

// Called when a method call is received from Flutter.
static void opengl_texture_test_plugin_handle_method_call(
    OpenglTextureTestPlugin* self,
    FlMethodCall* method_call) {
  g_autoptr(FlMethodResponse) response = nullptr;

  const gchar* method = fl_method_call_get_name(method_call);

  if (strcmp(method, "createTexture") == 0) {
    // Minimal: create a checkerboard RGBA texture, register, and return id.
    if (self->texture_id == 0) {
      const int W = 128;
      const int H = 128;
      self->texture = texture_rgba_new(W, H);

      // Build a checkerboard buffer (RGBA8), 16x16 tiles
      GByteArray* buf = g_byte_array_sized_new(W * H * 4);
      g_byte_array_set_size(buf, W * H * 4);
      for (int y = 0; y < H; ++y) {
        for (int x = 0; x < W; ++x) {
          const gboolean on = ((x >> 4) ^ (y >> 4)) & 1;
          const int i = (y * W + x) * 4;
          buf->data[i + 0] = on ? 0x00 : 0xFF; // R toggle
          buf->data[i + 1] = on ? 0x80 : 0x00; // G
          buf->data[i + 2] = on ? 0xFF : 0x00; // B
          buf->data[i + 3] = 0xFF;             // A
        }
      }
      texture_rgba_set_frame(self->texture, buf->data, buf->len, W, H);
      g_byte_array_unref(buf);

      // Register texture and notify a frame is available
  self->texture_id = texture_rgba_register(self->texture, self->texture_registrar);
  texture_rgba_mark_frame_available(self->texture, self->texture_registrar);
    }
    response = FL_METHOD_RESPONSE(fl_method_success_response_new(
        fl_value_new_int(self->texture_id)));
  }
  else {
    response = FL_METHOD_RESPONSE(fl_method_not_implemented_response_new());
  }

  fl_method_call_respond(method_call, response, nullptr);
}

// Plugin exposes only createTexture.

static void opengl_texture_test_plugin_dispose(GObject* object) {
  OpenglTextureTestPlugin* self = OPENGL_TEXTURE_TEST_PLUGIN(object);
  if (self->texture) {
    g_object_unref(self->texture);
    self->texture = nullptr;
  }
  G_OBJECT_CLASS(opengl_texture_test_plugin_parent_class)->dispose(object);
}

// Registers the dispose function for the plugin class, ensuring proper cleanup when the plugin is destroyed.
static void opengl_texture_test_plugin_class_init(OpenglTextureTestPluginClass* klass) {
  G_OBJECT_CLASS(klass)->dispose = opengl_texture_test_plugin_dispose; // Set the dispose method for the class
}

// Instance initializer for the plugin. Currently does nothing, but required by GObject.
static void opengl_texture_test_plugin_init(OpenglTextureTestPlugin* self) {
  self->texture = nullptr;
  self->texture_id = 0;
}

// Callback invoked when a method call is received from Dart via the MethodChannel.
static void method_call_cb(FlMethodChannel* channel, FlMethodCall* method_call,
                           gpointer user_data) {
  OpenglTextureTestPlugin* plugin = OPENGL_TEXTURE_TEST_PLUGIN(user_data); // Cast user_data to plugin instance
  opengl_texture_test_plugin_handle_method_call(plugin, method_call); // Delegate to the main handler
}

// Registers the plugin with the Flutter engine and sets up the MethodChannel for Dart/native communication.
void opengl_texture_test_plugin_register_with_registrar(FlPluginRegistrar* registrar) {
  // Create a new instance of the plugin (GObject-based)
  OpenglTextureTestPlugin* plugin = OPENGL_TEXTURE_TEST_PLUGIN(
      g_object_new(opengl_texture_test_plugin_get_type(), nullptr));

  // Create a standard method codec for encoding/decoding method calls and responses
  g_autoptr(FlStandardMethodCodec) codec = fl_standard_method_codec_new();
  // Create a MethodChannel named "opengl_texture_test" for Dart/native communication
  g_autoptr(FlMethodChannel) channel =
      fl_method_channel_new(fl_plugin_registrar_get_messenger(registrar), // Messenger for sending/receiving messages
                            "opengl_texture_test",                      // Channel name (must match Dart side)
                            FL_METHOD_CODEC(codec));                     // Codec for encoding/decoding
  // Set the method call handler for the channel, passing the plugin instance as user_data

  plugin->texture_registrar = fl_plugin_registrar_get_texture_registrar(registrar);
  
  fl_method_channel_set_method_call_handler(channel, method_call_cb,
                                            g_object_ref(plugin),         // Retain plugin instance for handler
                                            g_object_unref);              // Release plugin instance when done
  g_object_unref(plugin);
}
