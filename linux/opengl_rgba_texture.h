#pragma once

// A minimal GObject/C++ template for a Flutter Linux RGBA texture based on FlTextureGL.
//
// Usage overview:
// - Create with texture_rgba_new(width, height)
// - Register with Flutter using texture_rgba_register(registrar)
// - Push new RGBA frames with texture_rgba_set_frame(self, data, len, w, h)
// - After pushing a frame, notify Flutter with texture_rgba_mark_frame_available(self, registrar)
//
// Pixel format: RGBA8, tightly packed (row stride = width * 4), origin top-left.

#include <flutter_linux/flutter_linux.h>
#include <glib-object.h>

G_BEGIN_DECLS

#define TEXTURE_TYPE_RGBA (texture_rgba_get_type())
G_DECLARE_FINAL_TYPE(TextureRGBA, texture_rgba, TEXTURE, RGBA, FlTextureGL)

// Create an RGBA texture placeholder of initial size (width x height).
// Width/height can change later via texture_rgba_set_frame.
TextureRGBA* texture_rgba_new(int width, int height);

// Register the texture with the Flutter engine and return its texture ID.
// Call once; subsequent calls return the same ID.
int64_t texture_rgba_register(TextureRGBA* self, FlTextureRegistrar* registrar);

// Copy an RGBA frame into the texture object. The data is copied immediately.
// The actual GL upload occurs on the Flutter GPU thread during populate().
// Call texture_rgba_mark_frame_available() after this to trigger a frame.
void texture_rgba_set_frame(TextureRGBA* self,
                            const guint8* rgba_bytes,
                            gsize length,
                            int width,
                            int height);

// Notify Flutter that a new frame is available for this texture.
void texture_rgba_mark_frame_available(TextureRGBA* self,
                                       FlTextureRegistrar* registrar);

G_END_DECLS
