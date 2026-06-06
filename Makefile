# Makefile for viewer - Secure RAM-only JPEG/PNG Image Viewer
# Compile with: make
# Install with: sudo make install
# Uninstall with: sudo make uninstall

CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=c99
LDFLAGS = -ljpeg -lpng -lX11 -lm

TARGET = viewer
SOURCES = viewer.c memory.c image_loaders.c image_utils.c directory.c
HEADERS = viewer.h
OBJECTS = $(SOURCES:.c=.o)

# Default target
all: $(TARGET)

# Build the main executable
$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET) $(LDFLAGS)
	@echo "Built $(TARGET) successfully"

# Compile source files
%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

# Install the program globally
install: $(TARGET)
	@echo "Installing $(TARGET) to /usr/local/bin..."
	sudo cp $(TARGET) /usr/local/bin/
	sudo chmod 755 /usr/local/bin/$(TARGET)
	@echo "Installation complete. Use 'viewer' command to run."

# Uninstall the program
uninstall:
	@echo "Removing $(TARGET) from /usr/local/bin..."
	sudo rm -f /usr/local/bin/$(TARGET)
	@echo "Uninstallation complete."

# Clean build artifacts
clean:
	rm -f $(OBJECTS) $(TARGET)
	@echo "Cleaned build artifacts"

# Test build (compile only)
test: $(OBJECTS)
	@echo "Test compilation successful"

# Show help
help:
	@echo "Available targets:"
	@echo "  all        - Build the viewer program (default)"
	@echo "  install    - Install viewer globally to /usr/local/bin"
	@echo "  uninstall  - Remove viewer from /usr/local/bin"
	@echo "  clean      - Remove build artifacts"
	@echo "  test       - Test compilation only"
	@echo "  help       - Show this help message"

.PHONY: all install uninstall clean test help
