# Makefile for tu-core framework examples
# Builds Teensy 3.2 firmware via PlatformIO.
#
# Usage:
#   make                          — build all examples
#   make display_test             — build one example
#   make flash EXAMPLE=display_test [PIO=~/.local/bin/pio]
#
# Prerequisites:
#   PlatformIO CLI: pipx install platformio

ifeq ($(OS),Windows_NT)
  NULL     := /dev/null
  PIO_DEFAULT := py -3 -m platformio
else
  NULL     := /dev/null
  PIO_DEFAULT := pio
endif

PIO     ?= $(PIO_DEFAULT)
EXAMPLE ?= display_test

EXAMPLE_DIRS := $(wildcard examples/*/platformio.ini)
EXAMPLES     := $(patsubst examples/%/platformio.ini,%,$(EXAMPLE_DIRS))

.PHONY: all $(EXAMPLES) flash clean help

all:
	@for ex in $(EXAMPLES); do \
	  echo ">>> Building example: $$ex"; \
	  $(PIO) run -d examples/$$ex || exit 1; \
	done

$(EXAMPLES):
	$(PIO) run -d examples/$@

flash:
	@echo "Flashing example: $(EXAMPLE)"
	$(PIO) run -d examples/$(EXAMPLE) -t upload

clean:
	@for ex in $(EXAMPLES); do \
	  rm -rf examples/$$ex/.pio 2>$(NULL) || true; \
	done

help:
	@echo "Examples: $(EXAMPLES)"
	@echo "Usage: make flash EXAMPLE=<name> [PIO=<path>]"
