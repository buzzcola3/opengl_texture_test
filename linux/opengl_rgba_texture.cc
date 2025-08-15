#include "opengl_rgba_texture.h"

#include <epoxy/gl.h>
#include <flutter_linux/flutter_linux.h>
#include <string.h>
#include <mutex>

struct _TextureRGBA {
	FlTextureGL parent_instance;

	GLuint gl_tex = 0;        // GL texture name
	int width = 0;
	int height = 0;

	GByteArray* pixels = nullptr; // RGBA8 buffer (width*height*4)
	int64_t registered_id = 0;    // Flutter texture id once registered

	std::mutex mutex; // protects pixels/width/height
};

struct _TextureRGBAClass {
	FlTextureGLClass parent_class;
};

G_DEFINE_TYPE(TextureRGBA, texture_rgba, fl_texture_gl_get_type())

static gboolean texture_rgba_populate(FlTextureGL* texture,
																			uint32_t* target,
																			uint32_t* name,
																			uint32_t* width,
																			uint32_t* height,
																			GError** error) {
	TextureRGBA* self = (TextureRGBA*)texture;

	if (self->gl_tex == 0) {
		glGenTextures(1, &self->gl_tex);
		glBindTexture(GL_TEXTURE_2D, self->gl_tex);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	} else {
		glBindTexture(GL_TEXTURE_2D, self->gl_tex);
	}

	// Safe for odd widths/strides
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

	// Guard reads with mutex to avoid races with set_frame
	std::unique_lock<std::mutex> lk(self->mutex);
	const int expected = self->width * self->height * 4;
	const gboolean have_frame = (self->pixels != nullptr && self->width > 0 && self->height > 0 && (int)self->pixels->len >= expected);

	if (have_frame) {
		glTexImage2D(GL_TEXTURE_2D,
					 0,
					 GL_RGBA8,
					 self->width,
					 self->height,
					 0,
					 GL_RGBA,
					 GL_UNSIGNED_BYTE,
					 self->pixels->data);
		*width = (uint32_t)self->width;
		*height = (uint32_t)self->height;
		lk.unlock();
	} else {
		lk.unlock();
		// Fallback: ensure at least 1px renders
		static const unsigned char one_px[4] = { 0xFF, 0x00, 0x00, 0xFF }; // Red
		glTexImage2D(GL_TEXTURE_2D,
					 0,
					 GL_RGBA8,
					 1,
					 1,
					 0,
					 GL_RGBA,
					 GL_UNSIGNED_BYTE,
					 one_px);
		*width = 1;
		*height = 1;
	}

	*target = GL_TEXTURE_2D;
	*name = self->gl_tex;
	return TRUE;
}

static void texture_rgba_dispose(GObject* obj) {
	TextureRGBA* self = TEXTURE_RGBA(obj);
	// Important: Only call OpenGL when Flutter has made a GL context current
	// (inside populate()). To respect that constraint, do not delete GL objects
	// here since dispose() may run without a current context. The GL texture will
	// be cleaned up when the context is torn down. If you need explicit cleanup,
	// add a flag and perform glDeleteTextures in the next populate() call.
	self->gl_tex = 0;
	if (self->pixels) {
		g_byte_array_unref(self->pixels);
		self->pixels = nullptr;
	}
	G_OBJECT_CLASS(texture_rgba_parent_class)->dispose(obj);
}

static void texture_rgba_class_init(TextureRGBAClass* klass) {
	FL_TEXTURE_GL_CLASS(klass)->populate = texture_rgba_populate;
	G_OBJECT_CLASS(klass)->dispose = texture_rgba_dispose;
}

static void texture_rgba_init(TextureRGBA* self) {
	self->pixels = g_byte_array_new();
}

TextureRGBA* texture_rgba_new(int width, int height) {
	TextureRGBA* self = TEXTURE_RGBA(g_object_new(TEXTURE_TYPE_RGBA, nullptr));
	self->width = width;
	self->height = height;
	const int cap = (width > 0 && height > 0) ? width * height * 4 : 0;
	if (cap > 0) g_byte_array_set_size(self->pixels, cap);
	return self;
}

int64_t texture_rgba_register(TextureRGBA* self, FlTextureRegistrar* registrar) {
	if (self->registered_id != 0) return self->registered_id;
	FlTexture* base = FL_TEXTURE(self);
	gboolean ok = fl_texture_registrar_register_texture(registrar, base);
	if (!ok) { self->registered_id = 0; return 0; }
	self->registered_id = fl_texture_get_id(base);
	return self->registered_id;
}

void texture_rgba_set_frame(TextureRGBA* self,
														const guint8* rgba_bytes,
														gsize length,
														int width,
														int height) {
	std::lock_guard<std::mutex> lk(self->mutex);
	self->width = width;
	self->height = height;
	const gsize needed = (gsize)width * (gsize)height * 4u;
	if (self->pixels->len != needed) {
		g_byte_array_set_size(self->pixels, needed);
	}
	if (rgba_bytes && length >= needed) {
		memcpy(self->pixels->data, rgba_bytes, needed);
	}
}

void texture_rgba_mark_frame_available(TextureRGBA* self,
																			 FlTextureRegistrar* registrar) {
	fl_texture_registrar_mark_texture_frame_available(registrar, FL_TEXTURE(self));
}

