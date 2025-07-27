#include "opengl_triangle_texture.h"
#include <flutter_linux/flutter_linux.h>
#include <epoxy/gl.h>

// Structure definitions
struct _MyTextureGL {
  FlTextureGL parent_instance;
  GLuint texture_id;
};

struct _MyTextureGLClass {
  FlTextureGLClass parent_class;
};

// Type definition and convenience macros
#define MY_TYPE_TEXTURE_GL (my_texture_gl_get_type())
#define MY_TEXTURE_GL(obj) (G_TYPE_CHECK_INSTANCE_CAST((obj), MY_TYPE_TEXTURE_GL, MyTextureGL))

G_DEFINE_TYPE(MyTextureGL, my_texture_gl, fl_texture_gl_get_type())

// Populate function implementation
static gboolean
my_texture_gl_populate(FlTextureGL *texture,
                       uint32_t *target,
                       uint32_t *name,
                       uint32_t *width,
                       uint32_t *height,
                       GError **error) {
  MyTextureGL *self = MY_TEXTURE_GL(texture);
  
  if (self->texture_id == 0) {
    glGenTextures(1, &self->texture_id);
    glBindTexture(GL_TEXTURE_2D, self->texture_id);
    // Set texture parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  } else {
    glBindTexture(GL_TEXTURE_2D, self->texture_id);
  }
  
  // Create a 20x20 texture buffer
  const int TEXTURE_SIZE = 20;
  const int BUFFER_SIZE = TEXTURE_SIZE * TEXTURE_SIZE * 4; // 4 bytes per pixel (RGBA)
  static unsigned char buffer[BUFFER_SIZE];
  
  // Fill the buffer with a pattern
  for (int y = 0; y < TEXTURE_SIZE; y++) {
    for (int x = 0; x < TEXTURE_SIZE; x++) {
      int index = (y * TEXTURE_SIZE + x) * 4;
      
      // Create a checkerboard pattern with blue and white
      if ((x + y) % 2 == 0) {
        // Blue squares
        buffer[index + 0] = 0x00; // R
        buffer[index + 1] = 0x00; // G  
        buffer[index + 2] = 0xFF; // B
        buffer[index + 3] = 0xFF; // A
      } else {
        // White squares
        buffer[index + 0] = 0xFF; // R
        buffer[index + 1] = 0xFF; // G
        buffer[index + 2] = 0xFF; // B
        buffer[index + 3] = 0xFF; // A
      }
    }
  }
  
  // Upload the 20x20 texture
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, TEXTURE_SIZE, TEXTURE_SIZE, 0, GL_RGBA,
               GL_UNSIGNED_BYTE, buffer);
  
  *target = GL_TEXTURE_2D;
  *name = self->texture_id;
  *width = TEXTURE_SIZE;
  *height = TEXTURE_SIZE;
  
  return TRUE;
}

// Class initialization
static void 
my_texture_gl_class_init(MyTextureGLClass* klass) {
  FL_TEXTURE_GL_CLASS(klass)->populate = my_texture_gl_populate;
}

// Instance initialization
static void 
my_texture_gl_init(MyTextureGL* self) {
  self->texture_id = 0;
}

// Constructor function
MyTextureGL* 
my_texture_gl_new() {
  return MY_TEXTURE_GL(g_object_new(MY_TYPE_TEXTURE_GL, NULL));
}

// Function to create a blue pixel texture and return texture ID
int64_t
create_blue_pixel_texture(FlTextureRegistrar* registrar) {
  MyTextureGL* texture = my_texture_gl_new();
  FlTextureGL* fl_texture = FL_TEXTURE_GL(texture);
  
  // Register the texture with Flutter and return the texture ID
  int64_t texture_id = fl_texture_registrar_register_texture(registrar, FL_TEXTURE(fl_texture));
  
  return texture_id;
}