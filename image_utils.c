#include "viewer.h"

void rgba_to_bgra(unsigned char *pixels, int width, int height) {
    for (int i = 0; i < width * height; i++) {
        int idx = i * 4;
        // Swap R and B channels: RGBA -> BGRA
        unsigned char tmp = pixels[idx];
        pixels[idx] = pixels[idx + 2];
        pixels[idx + 2] = tmp;
        // Alpha stays at idx+3
    }
}

unsigned char* scale_image(unsigned char* src, int src_w, int src_h, int dst_w, int dst_h) {
    if (src_w == dst_w && src_h == dst_h) return src;
    unsigned char *dst = alloc_locked_buf(dst_w * dst_h * 4);
    for (int y = 0; y < dst_h; y++) {
        float sy = (float)y * src_h / dst_h;
        int y0 = (int)sy;
        int y1 = (y0 + 1 < src_h) ? y0 + 1 : y0;
        float fy = sy - y0;
        for (int x = 0; x < dst_w; x++) {
            float sx = (float)x * src_w / dst_w;
            int x0 = (int)sx;
            int x1 = (x0 + 1 < src_w) ? x0 + 1 : x0;
            float fx = sx - x0;
            int idx00 = (y0 * src_w + x0) * 4;
            int idx01 = (y0 * src_w + x1) * 4;
            int idx10 = (y1 * src_w + x0) * 4;
            int idx11 = (y1 * src_w + x1) * 4;
            for (int c = 0; c < 4; c++) {
                float top = src[idx00 + c] * (1.0f - fx) + src[idx01 + c] * fx;
                float bot = src[idx10 + c] * (1.0f - fx) + src[idx11 + c] * fx;
                dst[(y * dst_w + x) * 4 + c] = (unsigned char)(top * (1.0f - fy) + bot * fy);
            }
        }
    }
    SECURE_ZERO(src, src_w * src_h * 4);
    munlock(src, src_w * src_h * 4);
    free(src);
    return dst;
}
