#include "opengl_triangle_texture.h"

#include <epoxy/gl.h>
#include <stdio.h>

struct _MyTextureGL {
  FlPixelBufferTexture parent_instance;
};

/* ---- pixel data ---- */
static uint8_t pixel[4] = {0x1f, 0x2f, 0x3f, 0x4f};

G_DEFINE_TYPE(MyTextureGL, my_texture_gl, fl_pixel_buffer_texture_get_type())

static gboolean
my_texture_gl_copy_pixels(FlPixelBufferTexture* texture,
                          const uint8_t**       out_buffer,
                          uint32_t*             out_width,
                          uint32_t*             out_height,
                          GError**              error) {
  g_print("[MyTextureGL] copy_pixels called\n");
  g_print("[MyTextureGL] pixel buffer address: %p\n", (void*)pixel);
  *out_buffer = pixel;
  *out_width  = 1;
  *out_height = 1;
  g_print("[MyTextureGL] returning 1x1 pixel\n");
  return TRUE;
}

static void
my_texture_gl_class_init(MyTextureGLClass* klass) {
  g_print("[MyTextureGL] class_init called\n");
  FlPixelBufferTextureClass* base_class = FL_PIXEL_BUFFER_TEXTURE_CLASS(klass);
  base_class->copy_pixels = my_texture_gl_copy_pixels;
  g_print("[MyTextureGL] copy_pixels set\n");
}

static void
my_texture_gl_init(MyTextureGL* self) {
  g_print("[MyTextureGL] instance init called\n");
}

int64_t my_texture_register_with_registrar(FlPluginRegistrar* registrar) {
  g_print("[MyTextureGL] Registering with registrar: %p\n", (void*)registrar);
  FlTextureRegistrar* tex_reg =
      fl_plugin_registrar_get_texture_registrar(registrar);
  g_print("[MyTextureGL] Got texture registrar: %p\n", (void*)tex_reg);

  MyTextureGL* tex = MY_TEXTURE_GL(
      g_object_new(my_texture_gl_get_type(), nullptr));
  g_print("[MyTextureGL] Created texture object: %p\n", (void*)tex);

  int64_t id = fl_texture_registrar_register_texture(tex_reg, FL_TEXTURE(tex));
  g_print("[MyTextureGL] Registered texture, got id: %ld\n", id);
  g_object_unref(tex);
  g_print("[MyTextureGL] Unref texture object\n");
  return id;
}
