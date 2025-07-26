#ifndef OPENGL_TRIANGLE_TEXTURE_H_
#define OPENGL_TRIANGLE_TEXTURE_H_

#include <flutter_linux/flutter_linux.h>
#include <glib-object.h>

G_BEGIN_DECLS

// Defines: 
// - struct _MyTextureGL
// - struct _MyTextureGLClass
// - typedefs MyTextureGL, MyTextureGLClass
// - my_texture_gl_get_type()
// - MY_TEXTURE_GL(obj)
G_DECLARE_FINAL_TYPE(MyTextureGL, my_texture_gl, MY, TEXTURE_GL, FlPixelBufferTexture)

// Function to register texture and return texture ID
int64_t my_texture_register_with_registrar(FlPluginRegistrar* registrar);

G_END_DECLS

#endif  // OPENGL_TRIANGLE_TEXTURE_H_
