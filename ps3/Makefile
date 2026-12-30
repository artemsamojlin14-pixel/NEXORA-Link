ifeq ($(strip $(PSL1GHT)),)
$(error "PSL1GHT is not set. Set PSL1GHT to the PS3DEV installation.")
endif

PS3_PROJECT_DIR := $(abspath $(dir $(firstword $(MAKEFILE_LIST))))

include $(PSL1GHT)/ppu_rules

# Branded XMB icon and bundled background artwork.
ICON0    := $(PS3_PROJECT_DIR)/assets/ICON0.PNG
PKGFILES := $(PS3_PROJECT_DIR)/assets/package

TARGET   := nexora_link
BUILD    := build
SOURCES  := source
INCLUDES := include

TITLE     := NEXORA Link
APPID     := NEX0RA001
CONTENTID := UP0001-$(APPID)_00-0000000000000000

CFLAGS   := -O2 -Wall -mcpu=cell $(MACHDEP) $(INCLUDE)
CXXFLAGS := $(CFLAGS)
LDFLAGS  := $(MACHDEP) -Wl,-Map,$(notdir $@).map
LIBS     := -lrsx -lgcm_sys -lio -lsysutil -lnet -lsysmodule -lrt -llv2 -lm
LIBDIRS  :=

ifneq ($(BUILD),$(notdir $(CURDIR)))
export OUTPUT   := $(CURDIR)/$(TARGET)
export VPATH    := $(CURDIR)/$(SOURCES)
export DEPSDIR  := $(CURDIR)/$(BUILD)
export BUILDDIR := $(CURDIR)/$(BUILD)

CPPFILES := $(notdir $(wildcard $(SOURCES)/*.cpp))
CFILES   := $(notdir $(wildcard $(SOURCES)/*.c))
sFILES   := $(notdir $(wildcard $(SOURCES)/*.s))
SFILES   := $(notdir $(wildcard $(SOURCES)/*.S))

ifeq ($(strip $(CPPFILES)),)
  export LD := $(CC)
else
  export LD := $(CXX)
endif

export OFILES := $(CPPFILES:.cpp=.o) $(CFILES:.c=.o) $(sFILES:.s=.o) $(SFILES:.S=.o)
export INCLUDE := $(foreach dir,$(INCLUDES),-I$(CURDIR)/$(dir)) $(LIBPSL1GHT_INC) -I$(CURDIR)/$(BUILD)
export LIBPATHS := $(LIBPSL1GHT_LIB)

.PHONY: all clean pkg
all: $(BUILD)

$(BUILD):
	@mkdir -p $@
	@$(MAKE) --no-print-directory -C $(BUILD) -f $(CURDIR)/Makefile $(OUTPUT).self

pkg: $(BUILD)
	@$(MAKE) --no-print-directory -C $(BUILD) -f $(CURDIR)/Makefile $(OUTPUT).pkg

clean:
	rm -rf $(BUILD) $(OUTPUT).elf $(OUTPUT).self $(OUTPUT).fake.self $(OUTPUT).pkg $(OUTPUT).gnpdrm.pkg

else
DEPENDS := $(OFILES:.o=.d)

$(OUTPUT).self: $(OUTPUT).elf

$(OUTPUT).elf: $(OFILES)

-include $(DEPENDS)
endif
