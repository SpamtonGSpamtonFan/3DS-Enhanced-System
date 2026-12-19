
# ==========================================
# 3DS Enhanced System (3DS-ES)
# Build configuration
# ==========================================

TARGET      := 3DS-ES
BUILD       := build

SOURCES     := src
DATA        :=
INCLUDES    :=

ARCH        := -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft

CFLAGS      := -g -Wall -Wextra -O2 \
               -mword-relocations \
               -ffunction-sections \
               $(ARCH)

CFLAGS      += $(INCLUDE) -D__3DS__

LDFLAGS     := -specs=3dsx.specs -g $(ARCH) \
               -Wl,-Map,$(notdir $*).map

LIBS        := -lctru

# ==========================================
# devkitPro 3DS build rules
# ==========================================

include $(DEVKITPRO)/3ds_rules
