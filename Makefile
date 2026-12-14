CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -O2

BIN_DIR := bin
PREPROCESSOR := $(BIN_DIR)/preprocessor
PREPROCESSOR_SOURCE := src/preprocessor/main.c

.PHONY: all run

all: $(PREPROCESSOR)

run: $(PREPROCESSOR)
	cd src/preprocessor && ../../$(PREPROCESSOR)

$(PREPROCESSOR): $(PREPROCESSOR_SOURCE)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) $(PREPROCESSOR_SOURCE) -o $@
