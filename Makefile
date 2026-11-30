TYPE ?= release
TARGET ?=

BUILD_DIR   := build
PROFILE_DIR := profiles
BINARY      := $(BUILD_DIR)/$(TARGET)
REPORT_BASE := $(PROFILE_DIR)/$(TARGET)_$(TYPE)
REPORT_FILE := $(REPORT_BASE).nsys-rep

NSYS_FLAGS := --trace=openacc,cuda,nvtx --sample=none --cpuctxsw=none --stats=true --force-overwrite=true

.PHONY: all build profile clean

all: profile

build:
	cmake --preset $(TYPE)
	cmake --build --preset $(TYPE) --target $(TARGET)

profile: build
	mkdir -p $(PROFILE_DIR)
	nsys profile $(NSYS_FLAGS) -o $(REPORT_BASE) $(BINARY)
	nsys-ui $(REPORT_FILE)

clean:
	rm -rf $(PROFILE_DIR)/*.nsys-rep $(PROFILE_DIR)/*.sqlite
