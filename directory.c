#define _GNU_SOURCE
#include "viewer.h"

int is_image(const char *name) {
    size_t len = strlen(name);
    if (len < 4) return 0;
    const char *ext = name + len - 4;
    if (strcasecmp(ext, ".jpg") == 0 || strcasecmp(ext, ".png") == 0) return 1;
    if (len >= 5 && strcasecmp(name + len - 5, ".jpeg") == 0) return 1;
    return 0;
}

char** scan_directory(const char *dir, int *count) {
    DIR *d = opendir(dir);
    if (!d) { perror("opendir"); exit(EXIT_FAILURE); }

    int cap = 0, cnt = 0;
    struct dirent *entry;
    while ((entry = readdir(d)) != NULL) {
        if (entry->d_name[0] == '.') continue;
        if (is_image(entry->d_name)) cnt++;
    }
    rewinddir(d);

    char **files = calloc(cnt, sizeof(char*));
    if (!files) { perror("calloc"); exit(EXIT_FAILURE); }

    while ((entry = readdir(d)) != NULL) {
        if (entry->d_name[0] == '.') continue;
        if (is_image(entry->d_name)) {
            files[cap++] = strdup(entry->d_name);
        }
    }
    closedir(d);

    *count = cap;
    for (int i = 0; i < cap; i++) {
        for (int j = i + 1; j < cap; j++) {
            if (strcmp(files[i], files[j]) > 0) {
                char *tmp = files[i]; files[i] = files[j]; files[j] = tmp;
            }
        }
    }
    return files;
}
