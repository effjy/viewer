<div align="center">

<a href="https://github.com/effjy/viewer/"><img src="titles/viewer-secure-ram-only-image-viewer-title.svg" height="52" alt="Viewer (Secure RAM-only Image Viewer)"></a>

[![Language: C](https://img.shields.io/badge/language-C-blue.svg)](https://en.wikipedia.org/wiki/C_(programming_language))
[![Platform: Linux](https://img.shields.io/badge/platform-Linux-lightgrey.svg)](https://www.linux.org/)
[![License: MIT](https://img.shields.io/badge/license-MIT-green.svg)](https://opensource.org/licenses/MIT)
[![Dependencies: X11/libjpeg/libpng](https://img.shields.io/badge/dependencies-X11%20%7C%20libjpeg%20%7C%20libpng-orange.svg)]()
[![Security: mlock & secure zero](https://img.shields.io/badge/security-mlock%20%26%20secure%20zero-red.svg)]()

</div>

**Viewer** is a lightweight, security-focused image viewer for X11 systems. It is specifically designed to handle sensitive images by ensuring that pixel data is locked in physical RAM and securely wiped after use, preventing leaks to persistent storage (swap) or memory forensic artifacts.

## Features

- **Secure Memory Management**: Uses `mlock()` to prevent image data from being written to swap space.
- **Safe Teardown**: Automatically overwrites memory with zeros (`SECURE_ZERO`) before freeing it.
- **Format Support**: Handles JPEG and PNG images.
- **Dynamic Scaling**: Automatically scales large images to fit 95% of your screen dimensions while maintaining aspect ratio.
- **Minimal Dependencies**: Built on standard X11, libjpeg, and libpng.

## Prerequisites

Before building, ensure you have the necessary development libraries installed. On Debian/Ubuntu-based systems, you can install them with:

```bash
sudo apt-get update
sudo apt-get install build-essential libjpeg-dev libpng-dev libx11-dev
```

### Required Components:
- **GCC**: C compiler (C99 standard).
- **Make**: Build automation tool.
- **libjpeg**: For JPEG decoding.
- **libpng**: For PNG decoding.
- **libX11**: For windowing and display.

## Installation

1. **Clone or Navigate to the Directory**:
   ```bash
   cd ~/data/utils/viewer
   ```

2. **Build the Program**:
   ```bash
   make
   ```

3. **Install Globally (Optional)**:
   This will copy the binary to `/usr/local/bin/`.
   ```bash
   sudo make install
   ```

## Usage

Run the viewer by passing a directory path. If no path is provided, it defaults to the current directory.

```bash
# View images in the current directory
viewer

# View images in a specific directory
viewer /path/to/my/images
```

### Controls

| Key | Action |
|-----|--------|
| `n` | Next image |
| `p` | Previous image |
| `q` | Quit viewer |
| `Esc`| Quit viewer |

## Security Note

This program uses `mlock()` to pin memory. On some systems, there may be limits on how much memory a non-root user can lock. If you encounter errors with large images, you may need to increase your `RLIMIT_MEMLOCK` or run with appropriate privileges, though the program is designed to be used as a standard user.

## Uninstallation

To remove the program from your system:

```bash
sudo make uninstall
