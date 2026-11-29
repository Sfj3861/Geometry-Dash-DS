# Nintendo DS homebrew build (devkitPro / libnds)
.SUFFIXES:
.PHONY: all clean
TARGET := GeometryDashDS
BUILD := build
SOURCES := source
INCLUDES := include
CFILES := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.c)))
CPPFILES := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.cpp)))
OFILES := $(CFILES:.c=.o) $(CPPFILES:.cpp=.o)
CFLAGS := -O2 -Wall -Wextra -mcpu=arm9 -mtune=arm9tdmi -fomit-frame-pointer -I$(INCLUDES)
CXXFLAGS := $(CFLAGS) -fno-exceptions -fno-rtti
LDFLAGS :=
export DEVKITPRO
export DEVKITARM
include $(DEVKITPRO)/libnds/Makefile.nds
all: $(TARGET).nds
clean:
	rm -rf $(BUILD) $(TARGET).nds $(TARGET).elf $(TARGET).map
