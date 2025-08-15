// Minimal C++ unit test to validate the plugin sources build and link.
#include <gtest/gtest.h>
#include "opengl_rgba_texture.h"

namespace opengl_texture_test {
namespace test {

TEST(OpenglTextureTestPlugin, Smoke_CreateAndDisposeTextureRGBA) {
  TextureRGBA* tex = texture_rgba_new(2, 2);
  ASSERT_NE(tex, nullptr);
  g_object_unref(tex);
}

}  // namespace test
}  // namespace opengl_texture_test
