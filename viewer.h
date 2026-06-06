#ifndef VIEWER_H
#define VIEWER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/mman.h>
#include <math.h>
#include <jpeglib.h>
#include <png.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/keysym.h>

#define SECURE_ZERO(ptr, size) do { \
    volatile unsigned char *p = (volatile unsigned char *)(ptr); \
    for (size_t i = 0; i < (size_t)(size); i++) p[i] = 0; \
} while(0)

typedef struct {
    Display *dpy;
    Window win;
    GC gc;
    XImage *ximg;
    unsigned char *pixels;
    int w, h;
    const char *dir;
    char **files;
    int count;
} Viewer;

// Memory management
unsigned char* alloc_locked_buf(size_t size);

// Image loading
unsigned char* load_jpeg(const char *path, int *w, int *h);
unsigned char* load_png(const char *path, int *w, int *h);

// Image utilities
void rgba_to_bgra(unsigned char *pixels, int width, int height);
unsigned char* scale_image(unsigned char* src, int src_w, int src_h, int dst_w, int dst_h);

// Directory operations
int is_image(const char *name);
char** scan_directory(const char *dir, int *count);

// Main viewer functions
void viewer_load_and_draw(Viewer *v, int idx);

#endif
