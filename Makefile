# =============================================================
#                           Makefile
# =============================================================

# ---- Compiler ----
CC = gcc

# ---- Language standard ----
CSTD = c11

# ---- Directories ----
SRC_DIR     = src
INCLUDE_DIR = include

# ---- Include paths ----
INCLUDES = \
  -I $(INCLUDE_DIR) \
  -I /usr/local/include

# ---- Sources ----
SRC = $(wildcard $(SRC_DIR)/*.c)

# ---- Build output ----
BUILD = ch8

# ---- Strict flags ----
WARNINGS_COMMON = \
  -pedantic-errors \
  -Wall -Wextra -Werror \
  -Wformat=2 -Wformat-security -Wformat-truncation -Wformat-overflow \
  -Wundef \
  -Wshadow \
  -Wcast-align -Wcast-qual -Wwrite-strings \
  -Wpointer-arith \
  -Wstrict-prototypes -Wmissing-prototypes -Wold-style-definition \
  -Wmissing-declarations -Wredundant-decls \
  -Wswitch-enum -Wswitch-default \
  -Wvla \
  -Wnull-dereference \
  -Wdouble-promotion \
  -Wconversion -Wsign-conversion \
  -Wno-unused-parameter

# ---- Debug flags ----
DEBUG_FLAGS = -g3 -O0 -fno-omit-frame-pointer

# ---- Compile flags ----
CFLAGS = $(INCLUDES) $(shell sdl2-config --cflags) -std=$(CSTD)

# ---- Link flags ----
LDFLAGS = $(shell sdl2-config --libs) -lncurses

# ============================================================
# Targets
# ============================================================

all: $(BUILD)

strict : CFLAGS += $(WARNINGS_COMMON)
strict : $(BUILD)

debug: CFLAGS += $(DEBUG_FLAGS)
debug: $(BUILD)

$(BUILD): $(SRC)
	$(CC) $(CFLAGS)  $^ $(LDFLAGS) -o $@

# =============================================================
# Cleanup
# =============================================================

clean:
	rm -rf $(BUILD)

.PHONY: all strict debug clean
