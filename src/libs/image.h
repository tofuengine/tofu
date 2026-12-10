/*
 * MIT License
 *
 * Copyright (c) 2019-2026 Marco Lizza
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#ifndef TOFU_LIBS_IMAGE_H
#define TOFU_LIBS_IMAGE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// "TOFUIMG!" is the proprietary image format designed for Tofu Engine.
//
// At it's core is a simple indexed-color format where each pixel occupies
// a single byte.
//
// Each pixel represents as index into a palette of up to 128 colors. This
// is due to the fact that the high bit of the pixel byte is reserved to
// indicate transparency. So, basically
//
//              +++++++---> palette index (0-127)
//              |||||||
//     pixel = 76543210
//             |
//             +--> transparency flag (0 or 1)
//
// The maximum palette size is 128 colors, which are more that enough for the
// kind of pixel-art graphics that Tofu Engine is designed to handle.
//
// The file format includes a header that limits the maximum image size to
// 65535x65535 pixels, which is more than enough for any scenario we can
// imagine.

#define IMG_PALETTE_MAX_COLORS 128

#define IMG_PIXEL_TO_PALETTE_INDEX(pixel) ((pixel) & 0x7F)
#define IMG_PIXEL_IS_TRANSPARENT(pixel) (((pixel) & 0x80) != 0)

// We limit the maximum image size to 8192x8192 pixels, which is more than
// enough for a practical point of view.
#define IMG_WIDTH_MAX 8192
#define IMG_HEIGHT_MAX 8192

typedef struct image_io_callbacks_s {
    size_t (*read)(void *user_data, void *buffer, size_t bytes_to_read);
    size_t (*write)(void *user_data, const void *buffer, size_t bytes_to_write);
    bool   (*seek)(void *user_data, long offset, int whence);
    long   (*tell)(void *user_data);
    bool   (*eof)(void *user_data);
} image_io_callbacks_t;

typedef struct image_io_callbacks_closure_s {
    const image_io_callbacks_t *callbacks;
    void *user_data;
} image_io_callbacks_closure_t;

/**
 * The image pixels are either raw RGBA data or indexed data. This can be
 * determined by the `palette` argument of the `on_allocate()` callback.
 * If `palette` is `NULL` then the pixels are raw 32bpp RGBA data, otherwise
 * they are 8bpp indexed data and the palette contains `palette_length` RGBA
 * entries (4 bytes each).
 *
 * *Note*: the `on_free()` callback is *always* called the the end of the
 *         decoding process.
 */
typedef struct image_decode_callbacks_s {
    bool (*on_allocate)(void *user_data, size_t width, size_t height, const uint8_t *palette, size_t palette_length);
    bool (*on_scanline)(void *user_data, size_t index, const void *pixels);
    void (*on_free)(void *user_data, bool success);
} image_decode_callbacks_t;

/**
 * The image pixels are always raw RGBA data.
 *
 * *Note*: the `on_deinitialize()` callback is *always* called the the end of the
 *         encoding process.
 *
 * TODO: implement support for indexed images (palette passed to `on_initialize()`?).
 */
typedef struct image_encode_callbacks_s {
    bool (*on_initialize)(void *user_data, size_t *width, size_t *height, const uint8_t *palette, size_t *palette_length);
    bool (*on_scanline)(void *user_data, size_t index, void *pixels);
    void (*on_deinitialize)(void *user_data, bool success);
} image_encode_callbacks_t;

extern bool image_decode_from_callbacks(const image_io_callbacks_t *io_callbacks, void *io_user_data,
                                        const image_decode_callbacks_t *decode_callbacks, void *decode_user_data);

extern bool image_encode_to_callbacks(const image_io_callbacks_t *io_callbacks, void *io_user_data,
                                      const image_encode_callbacks_t *encode_callbacks, void *encode_user_data);

#endif  /* TOFU_LIBS_IMAGE_H */
