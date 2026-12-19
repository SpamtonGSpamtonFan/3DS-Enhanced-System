
.SUFFIXES:

ifeq ($(strip $(DEVKITARM)),)
$(error "DEVKITARM is not set")
endif

TOPDIR := $(CURDIR)

TARGET := 3DS-ES
BUILD := build

SOURCES := src
DATA :=
INCLUDES :=

APP_TITLE := 3DS Enhanced System
APP_DESCRIPTION := Initial development test
APP_AUTHOR := 3DS-ES Project

ARCH := -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft

CFLAGS := -g -Wall -Wextra -O2 \
          -mword-relocations \
          -ffunction-sections \
          $(ARCH)

CFLAGS += $(INCLUDE) -D__3DS__

LDFLAGS := -specs=3dsx.specs -g $(ARCH) \
           -Wl,-Map,$(notdir $*.map)

LIBS := -lctru

include $(DEVKITARM)/3ds_rules
