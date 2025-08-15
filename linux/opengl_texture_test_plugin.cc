#include "include/opengl_texture_test/opengl_texture_test_plugin.h"

#include <flutter_linux/flutter_linux.h>
#include <glib-object.h>
#include "opengl_rgba_texture.h"
#include <sys/utsname.h>

// <cstring> not needed in bare plugin

#include "opengl_texture_test_plugin_private.h"

#define OPENGL_TEXTURE_TEST_PLUGIN(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST((obj), opengl_texture_test_plugin_get_type(), \
                              OpenglTextureTestPlugin))

struct _OpenglTextureTestPlugin {
  GObject parent_instance;
  FlTextureRegistrar *texture_registrar;
  TextureRGBA* texture;       // Owned TextureRGBA instance
  int64_t texture_id;         // Registered texture id
  TextureRGBA* texture2;      // Second texture
  int64_t texture_id2;        // Second texture id
  // Diagnostic pool: up to 5 independent textures
  TextureRGBA* textures5[5];
  int64_t texture_ids5[5];
};

G_DEFINE_TYPE(OpenglTextureTestPlugin, opengl_texture_test_plugin, g_object_get_type())

// Called when a method call is received from Flutter.
static void opengl_texture_test_plugin_handle_method_call(
    OpenglTextureTestPlugin* self,
    FlMethodCall* method_call) {
  g_autoptr(FlMethodResponse) response = nullptr;

  const gchar* method = fl_method_call_get_name(method_call);

  if (strcmp(method, "getPlatformVersion") == 0) {
    response = get_platform_version();
  } else if (strcmp(method, "createTexture") == 0) {
    // Minimal: create a checkerboard RGBA texture, register, and return id.
  printf("[Plugin] createTexture() called\n");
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
  printf("[Plugin] Registered texture id=%lld\n", (long long)self->texture_id);
  texture_rgba_mark_frame_available(self->texture, self->texture_registrar);
  printf("[Plugin] mark_texture_frame_available() sent\n");
    }
    response = FL_METHOD_RESPONSE(fl_method_success_response_new(
        fl_value_new_int(self->texture_id)));
  } else if (strcmp(method, "markTexture") == 0) {
    // Explicitly signal a new frame is available for the existing texture.
    g_print("[Plugin] markTexture() called\n");
    if (self->texture && self->texture_registrar) {
  printf("[Plugin] markTexture() forwarding to registrar (id=%lld)\n", (long long)self->texture_id);
  texture_rgba_mark_frame_available(self->texture, self->texture_registrar);
      response = FL_METHOD_RESPONSE(
          fl_method_success_response_new(fl_value_new_bool(TRUE)));
    } else {
      response = FL_METHOD_RESPONSE(
          fl_method_error_response_new("NO_TEXTURE",
                                       "No texture to mark",
                                       nullptr));
    }
  }
  else if (strcmp(method, "createTwoTextures") == 0) {
    printf("[Plugin] createTwoTextures() called\n");
    const int W = 128, H = 128;
    // First texture
    if (self->texture_id == 0) {
      self->texture = texture_rgba_new(W, H);
      GByteArray* buf1 = g_byte_array_sized_new(W * H * 4);
      g_byte_array_set_size(buf1, W * H * 4);
      for (int y = 0; y < H; ++y) {
        for (int x = 0; x < W; ++x) {
          const gboolean on = ((x >> 4) ^ (y >> 4)) & 1;
          const int i = (y * W + x) * 4;
          buf1->data[i + 0] = on ? 0x00 : 0xFF; // R toggle
          buf1->data[i + 1] = on ? 0x80 : 0x00; // G
          buf1->data[i + 2] = on ? 0xFF : 0x00; // B
          buf1->data[i + 3] = 0xFF;             // A
        }
      }
      texture_rgba_set_frame(self->texture, buf1->data, buf1->len, W, H);
      g_byte_array_unref(buf1);
      self->texture_id = texture_rgba_register(self->texture, self->texture_registrar);
      printf("[Plugin] Registered texture1 id=%lld\n", (long long)self->texture_id);
    }

    // Second texture
    if (self->texture_id2 == 0) {
      self->texture2 = texture_rgba_new(W, H);
      GByteArray* buf2 = g_byte_array_sized_new(W * H * 4);
      g_byte_array_set_size(buf2, W * H * 4);
      for (int y = 0; y < H; ++y) {
        for (int x = 0; x < W; ++x) {
          // Different pattern/colors so it's easy to distinguish
          const gboolean on = (((x + 8) >> 4) ^ ((y + 8) >> 4)) & 1;
          const int i = (y * W + x) * 4;
          buf2->data[i + 0] = on ? 0xFF : 0x00; // R
          buf2->data[i + 1] = on ? 0x20 : 0xFF; // G
          buf2->data[i + 2] = on ? 0x20 : 0x00; // B
          buf2->data[i + 3] = 0xFF;             // A
        }
      }
      texture_rgba_set_frame(self->texture2, buf2->data, buf2->len, W, H);
      g_byte_array_unref(buf2);
      self->texture_id2 = texture_rgba_register(self->texture2, self->texture_registrar);
      printf("[Plugin] Registered texture2 id=%lld\n", (long long)self->texture_id2);
    }

    // Mark both available
    if (self->texture) texture_rgba_mark_frame_available(self->texture, self->texture_registrar);
    if (self->texture2) texture_rgba_mark_frame_available(self->texture2, self->texture_registrar);

    g_autoptr(FlValue) list = fl_value_new_list();
    fl_value_append_take(list, fl_value_new_int(self->texture_id));
    fl_value_append_take(list, fl_value_new_int(self->texture_id2));
    response = FL_METHOD_RESPONSE(fl_method_success_response_new(list));
  }
  else if (strcmp(method, "markTextures") == 0) {
    printf("[Plugin] markTextures() called\n");
    if (self->texture || self->texture2) {
      if (self->texture) texture_rgba_mark_frame_available(self->texture, self->texture_registrar);
      if (self->texture2) texture_rgba_mark_frame_available(self->texture2, self->texture_registrar);
      response = FL_METHOD_RESPONSE(fl_method_success_response_new(fl_value_new_bool(TRUE)));
    } else {
      response = FL_METHOD_RESPONSE(fl_method_error_response_new("NO_TEXTURES", "No textures to mark", nullptr));
    }
  }
  else if (strcmp(method, "createFiveTextures") == 0) {
    printf("[Plugin] createFiveTextures() called\n");
    const int W = 128, H = 128;
    for (int t = 0; t < 5; ++t) {
      if (self->texture_ids5[t] == 0) {
        self->textures5[t] = texture_rgba_new(W, H);
        GByteArray* buf = g_byte_array_sized_new(W * H * 4);
        g_byte_array_set_size(buf, W * H * 4);
        // Different colors/patterns per index t
        for (int y = 0; y < H; ++y) {
          for (int x = 0; x < W; ++x) {
            const gboolean on = (((x + (t * 3)) >> 4) ^ ((y + (t * 5)) >> 4)) & 1;
            const int i = (y * W + x) * 4;
            buf->data[i + 0] = on ? (guint8)(50 * t) : 0xFF;   // R varies with t
            buf->data[i + 1] = on ? (guint8)(255 - 40 * t) : 0x00; // G varies
            buf->data[i + 2] = on ? (guint8)(30 * t) : 0x80;   // B varies
            buf->data[i + 3] = 0xFF;                           // A
          }
        }
        texture_rgba_set_frame(self->textures5[t], buf->data, buf->len, W, H);
        g_byte_array_unref(buf);
        self->texture_ids5[t] = texture_rgba_register(self->textures5[t], self->texture_registrar);
        printf("[Plugin] Registered textures5[%d] id=%lld (obj=%p)\n", t, (long long)self->texture_ids5[t], (void*)self->textures5[t]);
        texture_rgba_mark_frame_available(self->textures5[t], self->texture_registrar);
      }
    }
    g_print("[Plugin] Registered all textures5\n");
    g_autoptr(FlValue) list = fl_value_new_list();
    for (int t = 0; t < 5; ++t) {
      fl_value_append_take(list, fl_value_new_int(self->texture_ids5[t]));
    }
    response = FL_METHOD_RESPONSE(fl_method_success_response_new(list));
  }
  else if (strcmp(method, "markAllTextures") == 0) {
    printf("[Plugin] markAllTextures() called\n");
    if (self->texture) texture_rgba_mark_frame_available(self->texture, self->texture_registrar);
    if (self->texture2) texture_rgba_mark_frame_available(self->texture2, self->texture_registrar);
    for (int t = 0; t < 5; ++t) {
      if (self->textures5[t]) texture_rgba_mark_frame_available(self->textures5[t], self->texture_registrar);
    }
    response = FL_METHOD_RESPONSE(fl_method_success_response_new(fl_value_new_bool(TRUE)));
  }
  else if (strcmp(method, "updateChecker") == 0) {

    g_print("[Plugin] updateChecker() called\n");
    if (self->texture && self->texture_registrar) {
      const int W = 128, H = 128;
      // Slightly shift the checkerboard to see a visual change
      GByteArray* buf = g_byte_array_sized_new(W * H * 4);
      g_byte_array_set_size(buf, W * H * 4);
      static int frame = 0; frame++;
      for (int y = 0; y < H; ++y) {
        for (int x = 0; x < W; ++x) {
          const gboolean on = (((x + frame) >> 4) ^ (y >> 4)) & 1;
          const int i = (y * W + x) * 4;
          buf->data[i + 0] = on ? 0x00 : 0xFF;
          buf->data[i + 1] = on ? 0x80 : 0x00;
          buf->data[i + 2] = on ? 0xFF : 0x00;
          buf->data[i + 3] = 0xFF;
        }
      }
      texture_rgba_set_frame(self->texture, buf->data, buf->len, W, H);
      g_byte_array_unref(buf);
      texture_rgba_mark_frame_available(self->texture, self->texture_registrar);
      response = FL_METHOD_RESPONSE(
          fl_method_success_response_new(fl_value_new_bool(TRUE)));
    } else {
      response = FL_METHOD_RESPONSE(
          fl_method_error_response_new("NO_TEXTURE",
                                       "No texture to update",
                                       nullptr));
    }
  }
  else {
    response = FL_METHOD_RESPONSE(fl_method_not_implemented_response_new());
  }

  fl_method_call_respond(method_call, response, nullptr);
}

FlMethodResponse* get_platform_version() {
  struct utsname uname_data = {};
  uname(&uname_data);
  g_autofree gchar *version = g_strdup_printf("Linux %s", uname_data.version);
  g_autoptr(FlValue) result = fl_value_new_string(version);
  return FL_METHOD_RESPONSE(fl_method_success_response_new(result));
}

static void opengl_texture_test_plugin_dispose(GObject* object) {
  OpenglTextureTestPlugin* self = OPENGL_TEXTURE_TEST_PLUGIN(object);
  if (self->texture) {
    g_object_unref(self->texture);
    self->texture = nullptr;
  }
  if (self->texture2) {
    g_object_unref(self->texture2);
    self->texture2 = nullptr;
  }
  for (int t = 0; t < 5; ++t) {
    if (self->textures5[t]) {
      g_object_unref(self->textures5[t]);
      self->textures5[t] = nullptr;
      self->texture_ids5[t] = 0;
    }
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
  self->texture2 = nullptr;
  self->texture_id2 = 0;
  for (int t = 0; t < 5; ++t) {
    self->textures5[t] = nullptr;
    self->texture_ids5[t] = 0;
  }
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
