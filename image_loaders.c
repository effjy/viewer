#include "viewer.h"

unsigned char* load_jpeg(const char *path, int *w, int *h) {
    FILE *f = fopen(path, "rb");
    if (!f) { perror("fopen JPEG"); exit(EXIT_FAILURE); }

    struct jpeg_decompress_struct cinfo;
    struct jpeg_error_mgr jerr;
    cinfo.err = jpeg_std_error(&jerr);
    jpeg_create_decompress(&cinfo);
    jpeg_stdio_src(&cinfo, f);
    jpeg_read_header(&cinfo, TRUE);
    jpeg_start_decompress(&cinfo);

    *w = cinfo.output_width;
    *h = cinfo.output_height;
    unsigned char *out = alloc_locked_buf((*w) * (*h) * 4);
    JSAMPROW row = malloc(cinfo.output_width * cinfo.output_components);
    if (!row) { perror("malloc row"); exit(EXIT_FAILURE); }

    while (cinfo.output_scanline < cinfo.output_height) {
        jpeg_read_scanlines(&cinfo, &row, 1);
        int y = cinfo.output_scanline - 1;
        int comp = cinfo.output_components;
        for (int x = 0; x < *w; x++) {
            int dst = (y * *w + x) * 4;
            out[dst]   = row[x * comp];
            out[dst+1] = (comp > 1) ? row[x * comp + 1] : row[x * comp];
            out[dst+2] = (comp > 2) ? row[x * comp + 2] : row[x * comp];
            out[dst+3] = 0xFF;
        }
    }
    free(row);
    jpeg_finish_decompress(&cinfo);
    jpeg_destroy_decompress(&cinfo);
    fclose(f);
    return out;
}

unsigned char* load_png(const char *path, int *w, int *h) {
    FILE *f = fopen(path, "rb");
    if (!f) { perror("fopen PNG"); exit(EXIT_FAILURE); }

    png_structp png = png_create_read_struct(PNG_LIBPNG_VER_STRING, NULL, NULL, NULL);
    if (!png) { fprintf(stderr, "PNG init failed\n"); exit(EXIT_FAILURE); }
    png_infop info = png_create_info_struct(png);
    if (!info) { png_destroy_read_struct(&png, NULL, NULL); exit(EXIT_FAILURE); }
    if (setjmp(png_jmpbuf(png))) { fprintf(stderr, "PNG decode error\n"); exit(EXIT_FAILURE); }

    png_init_io(png, f);
    png_read_info(png, info);
    *w = png_get_image_width(png, info);
    *h = png_get_image_height(png, info);

    if (png_get_bit_depth(png, info) == 16) png_set_strip_16(png);
    if (png_get_color_type(png, info) == PNG_COLOR_TYPE_GRAY) png_set_expand_gray_1_2_4_to_8(png);
    if (png_get_valid(png, info, PNG_INFO_tRNS)) png_set_tRNS_to_alpha(png);
    png_read_update_info(png, info);

    size_t row_bytes = png_get_rowbytes(png, info);
    int channels = png_get_channels(png, info);
    unsigned char *out = alloc_locked_buf((*w) * (*h) * 4);
    png_bytepp rows = malloc(*h * sizeof(png_bytep));
    for (int y = 0; y < *h; y++) rows[y] = malloc(row_bytes);

    png_read_image(png, rows);

    for (int y = 0; y < *h; y++) {
        for (int x = 0; x < *w; x++) {
            int dst = (y * *w + x) * 4;
            out[dst]   = rows[y][x * channels];
            out[dst+1] = (channels > 1) ? rows[y][x * channels + 1] : rows[y][x * channels];
            out[dst+2] = (channels > 2) ? rows[y][x * channels + 2] : rows[y][x * channels];
            out[dst+3] = (channels == 4) ? rows[y][x * channels + 3] : 0xFF;
        }
        free(rows[y]);
    }
    free(rows);
    png_destroy_read_struct(&png, &info, NULL);
    fclose(f);
    return out;
}
