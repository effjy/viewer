#include "viewer.h"

void viewer_load_and_draw(Viewer *v, int idx) {
    // Secure wipe previous frame
    if (v->pixels) {
        SECURE_ZERO(v->pixels, v->w * v->h * 4);
        munlock(v->pixels, v->w * v->h * 4);
        free(v->pixels);
        v->pixels = NULL;
    }
    if (v->ximg) {
        v->ximg->data = NULL; // Prevent XDestroyImage from freeing our managed buffer
        XDestroyImage(v->ximg);
        v->ximg = NULL;
    }

    char path[1024];
    snprintf(path, sizeof(path), "%s/%s", v->dir, v->files[idx]);

    unsigned char *temp_pixels = NULL;
    int temp_w = 0, temp_h = 0;
    const char *ext = strrchr(path, '.');
    if (ext && (strcasecmp(ext, ".jpg") == 0 || strcasecmp(ext, ".jpeg") == 0)) {
        temp_pixels = load_jpeg(path, &temp_w, &temp_h);
    } else {
        temp_pixels = load_png(path, &temp_w, &temp_h);
    }

    int screen = DefaultScreen(v->dpy);
    int screen_w = XDisplayWidth(v->dpy, screen);
    int screen_h = XDisplayHeight(v->dpy, screen);
    int max_w = (int)(screen_w * 0.95f);
    int max_h = (int)(screen_h * 0.95f);

    v->w = temp_w;
    v->h = temp_h;
    if (v->w > max_w || v->h > max_h) {
        float scale = fmin((float)max_w / v->w, (float)max_h / v->h);
        v->w = (int)(v->w * scale);
        v->h = (int)(v->h * scale);
    }

    // Scale image if needed
    v->pixels = scale_image(temp_pixels, temp_w, temp_h, v->w, v->h);

    // Convert RGBA -> BGRA for X11 TrueColor visuals (LSBFirst systems)
    rgba_to_bgra(v->pixels, v->w, v->h);

    if (!v->win) {
        v->win = XCreateSimpleWindow(v->dpy, DefaultRootWindow(v->dpy), 0, 0, v->w, v->h, 0,
                                     BlackPixel(v->dpy, screen), WhitePixel(v->dpy, screen));
        XSelectInput(v->dpy, v->win, ExposureMask | KeyPressMask | StructureNotifyMask);
        Atom wm_del = XInternAtom(v->dpy, "WM_DELETE_WINDOW", True);
        XSetWMProtocols(v->dpy, v->win, &wm_del, 1);
        XMapWindow(v->dpy, v->win);
    } else {
        XResizeWindow(v->dpy, v->win, v->w, v->h);
    }

    char title[512];
    snprintf(title, sizeof(title), "%s [%d/%d] %dx%d", v->files[idx], idx + 1, v->count, v->w, v->h);
    XStoreName(v->dpy, v->win, title);

    v->ximg = XCreateImage(v->dpy, DefaultVisual(v->dpy, screen), DefaultDepth(v->dpy, screen),
                           ZPixmap, 0, (char*)v->pixels, v->w, v->h, 32, v->w * 4);
    if (!v->ximg) {
        fprintf(stderr, "[-] XCreateImage failed\n");
        exit(EXIT_FAILURE);
    }

    XPutImage(v->dpy, v->win, v->gc, v->ximg, 0, 0, 0, 0, v->w, v->h);
    XFlush(v->dpy);
}

int main(int argc, char **argv) {
    const char *dir = (argc > 1) ? argv[1] : ".";
    int img_count = 0;
    char **file_list = scan_directory(dir, &img_count);

    if (img_count == 0) {
        fprintf(stderr, "[-] No supported images (.jpg, .jpeg, .png) found in %s\n", dir);
        return EXIT_FAILURE;
    }

    Viewer v = {0};
    v.dir = dir;
    v.files = file_list;
    v.count = img_count;

    v.dpy = XOpenDisplay(NULL);
    if (!v.dpy) { fprintf(stderr, "[-] Cannot open X display\n"); return EXIT_FAILURE; }
    
    // FIX: v is a struct, not a pointer. Use . instead of ->
    v.gc = DefaultGC(v.dpy, DefaultScreen(v.dpy));

    int idx = 0;
    viewer_load_and_draw(&v, idx);

    printf("[*] Navigation: [n]ext | [p]rev | [q]uit | Close window\n");

    XEvent ev;
    char buf[32];
    KeySym sym;
    int running = 1;

    while (running) {
        XNextEvent(v.dpy, &ev);
        if (ev.type == Expose) {
            XPutImage(v.dpy, v.win, v.gc, v.ximg, 0, 0, 0, 0, v.w, v.h);
        } else if (ev.type == ClientMessage) {
            running = 0;
        } else if (ev.type == KeyPress) {
            XLookupString(&ev.xkey, buf, sizeof(buf), &sym, NULL);
            if (sym == XK_q || sym == XK_Escape) running = 0;
            else if (sym == XK_n || sym == XK_N) {
                idx = (idx + 1) % v.count;
                viewer_load_and_draw(&v, idx);
            } else if (sym == XK_p || sym == XK_P) {
                idx = (idx - 1 + v.count) % v.count;
                viewer_load_and_draw(&v, idx);
            }
        }
    }

    // Secure & Safe Teardown
    XSync(v.dpy, False); // Flush pending X11 requests before closing

    if (v.ximg) {
        v.ximg->data = NULL; // Isolate our locked buffer from Xlib
        XDestroyImage(v.ximg);
        v.ximg = NULL;
    }
    if (v.win) {
        // FIX: v is a struct, use . instead of ->
        XDestroyWindow(v.dpy, v.win);
        v.win = 0;
    }
    if (v.dpy) {
        XCloseDisplay(v.dpy);
        v.dpy = NULL;
    }

    if (v.pixels && v.w > 0 && v.h > 0) {
        SECURE_ZERO(v.pixels, v.w * v.h * 4);
        munlock(v.pixels, v.w * v.h * 4);
        free(v.pixels);
        v.pixels = NULL;
    }

    for (int i = 0; i < img_count; i++) free(file_list[i]);
    free(file_list);

    printf("[*] Session ended. Memory securely wiped.\n");
    return EXIT_SUCCESS;
}
