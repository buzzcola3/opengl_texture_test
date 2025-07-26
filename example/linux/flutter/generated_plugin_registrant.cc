//
//  Generated file. Do not edit.
//

// clang-format off

#include "generated_plugin_registrant.h"

#include <opengl_texture_test/opengl_texture_test_plugin.h>

void fl_register_plugins(FlPluginRegistry* registry) {
  g_autoptr(FlPluginRegistrar) opengl_texture_test_registrar =
      fl_plugin_registry_get_registrar_for_plugin(registry, "OpenglTextureTestPlugin");
  opengl_texture_test_plugin_register_with_registrar(opengl_texture_test_registrar);
}
