#pragma once

#include <flutter_linux/flutter_linux.h>
#include <glib-object.h>

G_BEGIN_DECLS

#define MY_TYPE_TEXTURE_GL (my_texture_gl_get_type())
G_DECLARE_FINAL_TYPE(MyTextureGL, my_texture_gl, MY, TEXTURE_GL, FlTextureGL)

// Constructor function
MyTextureGL* my_texture_gl_new();

// Main function that your plugin calls
int64_t create_blue_pixel_texture(FlTextureRegistrar* registrar);

G_END_DECLS