// Native Linux caption rendering (FreeType) and RGB24 PNG encoding (libavcodec).
// All caption text is generated from frame indices, times and peaks.
#include <ft2build.h>
#include FT_FREETYPE_H
#include <libavcodec/avcodec.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

enum {
    FRAMES_BAR_HEIGHT = 40,
    FRAMES_MAX_LABEL_WIDTH = 512,
    FRAMES_MAX_POINTS = 18,
    FRAMES_MAX_TEXT = 128,
    FRAMES_BG_R = 0x19,
    FRAMES_BG_G = 0x1a,
    FRAMES_BG_B = 0x1c,
};

static int64_t floor_div(int64_t a, int64_t b) {
    int64_t q = a / b;
    int64_t r = a % b;
    return (r < 0) ? (q - 1) : q;
}

static size_t decode_utf8(const uint8_t *text, size_t len, uint32_t *out, size_t cap) {
    size_t i = 0;
    size_t count = 0;
    while (i < len) {
        if (count >= cap) return 0;
        const uint8_t b0 = text[i];
        uint32_t cp = 0;
        size_t step = 0;
        if (b0 < 0x80u) {
            cp = b0;
            step = 1;
        } else if (b0 >= 0xC2u && b0 <= 0xDFu) {
            if (i + 1 >= len || (text[i + 1] & 0xC0u) != 0x80u) return 0;
            cp = ((uint32_t)(b0 & 0x1Fu) << 6) | (uint32_t)(text[i + 1] & 0x3Fu);
            step = 2;
        } else if (b0 >= 0xE0u && b0 <= 0xEFu) {
            if (i + 2 >= len || (text[i + 1] & 0xC0u) != 0x80u ||
                (text[i + 2] & 0xC0u) != 0x80u) return 0;
            cp = ((uint32_t)(b0 & 0x0Fu) << 12) |
                 ((uint32_t)(text[i + 1] & 0x3Fu) << 6) |
                 (uint32_t)(text[i + 2] & 0x3Fu);
            if (cp < 0x800u || (cp >= 0xD800u && cp <= 0xDFFFu)) return 0;
            step = 3;
        } else if (b0 >= 0xF0u && b0 <= 0xF4u) {
            if (i + 3 >= len || (text[i + 1] & 0xC0u) != 0x80u ||
                (text[i + 2] & 0xC0u) != 0x80u || (text[i + 3] & 0xC0u) != 0x80u) return 0;
            cp = ((uint32_t)(b0 & 0x07u) << 18) |
                 ((uint32_t)(text[i + 1] & 0x3Fu) << 12) |
                 ((uint32_t)(text[i + 2] & 0x3Fu) << 6) |
                 (uint32_t)(text[i + 3] & 0x3Fu);
            if (cp < 0x10000u || cp > 0x10FFFFu) return 0;
            step = 4;
        } else {
            return 0;
        }
        out[count++] = cp;
        i += step;
    }
    return count;
}

static void blend_glyph(const FT_Bitmap *bm, int64_t gx, int64_t gy,
                        uint8_t *pixels, size_t width) {
    if (!bm->buffer || bm->width == 0 || bm->rows == 0) return;
    const int64_t pitch = bm->pitch;
    const size_t stride = (size_t)(pitch >= 0 ? pitch : -pitch);
    for (unsigned int row = 0; row < bm->rows; ++row) {
        const int64_t dst_y = gy + (int64_t)row;
        if (dst_y < 0 || dst_y >= FRAMES_BAR_HEIGHT) continue;
        const size_t src_row = pitch >= 0 ? (size_t)row : (size_t)(bm->rows - 1u - row);
        const uint8_t *src = bm->buffer + src_row * stride;
        for (unsigned int col = 0; col < bm->width; ++col) {
            const int64_t dst_x = gx + (int64_t)col;
            if (dst_x < 0 || dst_x >= (int64_t)width) continue;
            uint32_t alpha = 0;
            if (bm->pixel_mode == FT_PIXEL_MODE_GRAY) {
                alpha = src[col];
            } else if (bm->pixel_mode == FT_PIXEL_MODE_MONO) {
                alpha = (src[col >> 3] & (0x80u >> (col & 7u))) ? 255u : 0u;
            } else {
                continue;
            }
            if (alpha == 0) continue;
            uint8_t *dst = pixels + ((size_t)dst_y * width + (size_t)dst_x) * 3u;
            const uint32_t inv = 255u - alpha;
            dst[0] = (uint8_t)((dst[0] * inv + 255u * alpha + 127u) / 255u);
            dst[1] = (uint8_t)((dst[1] * inv + 255u * alpha + 127u) / 255u);
            dst[2] = (uint8_t)((dst[2] * inv + 255u * alpha + 127u) / 255u);
        }
    }
}

uint64_t bloodshot_frames_label(const uint8_t *path, size_t n, const uint8_t *text, size_t len,
                                uint64_t width, uint64_t points, uint8_t *pixels, size_t capacity) {
    if (!path || !n || n >= 4096 || memchr(path, 0, n) || !text || !len || len >= FRAMES_MAX_TEXT ||
        memchr(text, 0, len) || !pixels || !width || width > FRAMES_MAX_LABEL_WIDTH ||
        !points || points > FRAMES_MAX_POINTS ||
        capacity != (size_t)width * FRAMES_BAR_HEIGHT * 3u) return 0;

    uint32_t codepoints[FRAMES_MAX_TEXT];
    const size_t count = decode_utf8(text, len, codepoints, FRAMES_MAX_TEXT);
    if (count == 0) return 0;

    char font[4096];
    memcpy(font, path, n);
    font[n] = 0;

    FT_Library lib = NULL;
    FT_Face face = NULL;
    uint64_t ok = 0;
    if (FT_Init_FreeType(&lib) != 0) return 0;
    if (FT_New_Face(lib, font, 0, &face) != 0) goto done;
    if (!face->charmap && FT_Select_Charmap(face, FT_ENCODING_UNICODE) != 0) goto done;
    if (FT_Set_Char_Size(face, 0, (FT_F26Dot6)(points * 64u), 72, 72) != 0) goto done;

    FT_UInt glyphs[FRAMES_MAX_TEXT];
    const int use_kerning = FT_HAS_KERNING(face) != 0;
    int64_t total_adv = 0;
    FT_UInt prev = 0;
    for (size_t i = 0; i < count; ++i) {
        const FT_UInt glyph = FT_Get_Char_Index(face, codepoints[i]);
        if (use_kerning && prev && glyph) {
            FT_Vector delta = {0, 0};
            if (FT_Get_Kerning(face, prev, glyph, FT_KERNING_DEFAULT, &delta) == 0) {
                total_adv += (int64_t)delta.x;
            }
        }
        if (FT_Load_Glyph(face, glyph, FT_LOAD_DEFAULT) != 0) goto done;
        glyphs[i] = glyph;
        total_adv += (int64_t)face->glyph->advance.x;
        prev = glyph;
    }

    const size_t w = (size_t)width;
    const size_t total_px = w * FRAMES_BAR_HEIGHT;
    for (size_t i = 0; i < total_px; ++i) {
        pixels[i * 3u + 0u] = FRAMES_BG_R;
        pixels[i * 3u + 1u] = FRAMES_BG_G;
        pixels[i * 3u + 2u] = FRAMES_BG_B;
    }

    // Center horizontally and vertically on the typographic line box (matching
    // image_mac.m). FreeType's descender is negative in 26.6 pixels.
    const int64_t line_w = floor_div(total_adv + 32, 64);
    int64_t pen_x = floor_div((int64_t)w - line_w, 2) * 64;
    const int64_t asc = (int64_t)face->size->metrics.ascender;
    const int64_t desc = (int64_t)face->size->metrics.descender;
    const int64_t baseline_y = floor_div((int64_t)FRAMES_BAR_HEIGHT * 64 + asc + desc + 64, 128);

    prev = 0;
    for (size_t i = 0; i < count; ++i) {
        const FT_UInt glyph = glyphs[i];
        if (use_kerning && prev && glyph) {
            FT_Vector delta = {0, 0};
            if (FT_Get_Kerning(face, prev, glyph, FT_KERNING_DEFAULT, &delta) == 0) {
                pen_x += (int64_t)delta.x;
            }
        }
        if (FT_Load_Glyph(face, glyph, FT_LOAD_DEFAULT) != 0 ||
            FT_Render_Glyph(face->glyph, FT_RENDER_MODE_NORMAL) != 0) {
            goto done;
        }
        const int64_t gx = floor_div(pen_x + 32, 64) + (int64_t)face->glyph->bitmap_left;
        const int64_t gy = baseline_y - (int64_t)face->glyph->bitmap_top;
        blend_glyph(&face->glyph->bitmap, gx, gy, pixels, w);
        pen_x += (int64_t)face->glyph->advance.x;
        prev = glyph;
    }
    ok = 1;

done:
    if (face) FT_Done_Face(face);
    if (lib) FT_Done_FreeType(lib);
    return ok;
}

// One encoder, one RGB24 image. Keep publication in Blood so a failed
// conversion or encode never replaces the previous PNG.
uint64_t bloodshot_frames_png(uint64_t width, uint64_t height, const uint8_t *pixels,
                              size_t size, uint8_t *output, size_t capacity) {
    if (!width || !height || width > 16384 || height > 16384 || width * height > 40000000 ||
        !pixels || size != width * height * 3 || !output || !capacity) return 0;
    const AVCodec *png = avcodec_find_encoder(AV_CODEC_ID_PNG);
    if (!png) return 0;
    AVCodecContext *ctx = avcodec_alloc_context3(png);
    AVPacket *packet = av_packet_alloc();
    AVFrame *frame = av_frame_alloc();
    size_t n = 0;
    if (!ctx || !frame || !packet) goto done;
    ctx->pix_fmt = AV_PIX_FMT_RGB24;
    ctx->width = (int)width;
    ctx->height = (int)height;
    ctx->time_base = (AVRational){1, 1};
    ctx->thread_count = 1;
    ctx->compression_level = 3;
    if (avcodec_open2(ctx, png, NULL) < 0) goto done;
    frame->format = ctx->pix_fmt;
    frame->width = ctx->width;
    frame->height = ctx->height;
    frame->data[0] = (uint8_t *)pixels;
    frame->linesize[0] = ctx->width * 3;
    frame->pts = 0;
    if (avcodec_send_frame(ctx, frame) < 0 || avcodec_receive_packet(ctx, packet) < 0 ||
        packet->size <= 0 || (size_t)packet->size > capacity) goto done;
    n = (size_t)packet->size;
    memcpy(output, packet->data, n);
done:
    av_frame_free(&frame);
    av_packet_free(&packet);
    avcodec_free_context(&ctx);
    return n;
}
