#include "include/opengl_texture_test/opengl_texture_test_plugin.h"
#include "opengl_triangle_texture.h"

#include <flutter_linux/flutter_linux.h>
#include <gtk/gtk.h>
#include <glib-object.h>
#include <sys/utsname.h>
#include <stdio.h>

#include <cstring>

#include "opengl_texture_test_plugin_private.h"

#define OPENGL_TEXTURE_TEST_PLUGIN(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST((obj), opengl_texture_test_plugin_get_type(), \
                              OpenglTextureTestPlugin))

struct _OpenglTextureTestPlugin {
  GObject parent_instance;
  int64_t texture_id;
  FlTextureRegistrar* texture_registrar;
  FlPluginRegistrar* opengl_texture_test_registrar;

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
    self->texture_id = create_blue_pixel_texture(self->texture_registrar);
    response = FL_METHOD_RESPONSE(fl_method_success_response_new(
        fl_value_new_int(self->texture_id))); // Return the texture ID
  } else {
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
  G_OBJECT_CLASS(opengl_texture_test_plugin_parent_class)->dispose(object);
}

// Registers the dispose function for the plugin class, ensuring proper cleanup when the plugin is destroyed.
static void opengl_texture_test_plugin_class_init(OpenglTextureTestPluginClass* klass) {
  G_OBJECT_CLASS(klass)->dispose = opengl_texture_test_plugin_dispose; // Set the dispose method for the class
}

// Instance initializer for the plugin. Currently does nothing, but required by GObject.
static void opengl_texture_test_plugin_init(OpenglTextureTestPlugin* self) {}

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
  fl_method_channel_set_method_call_handler(channel, method_call_cb,
                                            g_object_ref(plugin),         // Retain plugin instance for handler
                                            g_object_unref);              // Release plugin instance when done

  plugin->texture_registrar = fl_plugin_registrar_get_texture_registrar(registrar);
  plugin->opengl_texture_test_registrar = registrar; // Store the registrar for later use

  plugin->texture_id = create_blue_pixel_texture(plugin->texture_registrar);
  //std::cout << "Texture ID: " << plugin->texture_id << std::endl;
  // Release the plugin instance now that the channel holds a reference
  g_object_unref(plugin);
}
