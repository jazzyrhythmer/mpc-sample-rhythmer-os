# SPDX-License-Identifier: AGPL-3.0-only
# Copyright (C) 2026 Kerem Kilic (Ellic Studio)
# Makara for Rhythmer (README.md). Builds into build/makara/ from Makara's dsp/ at a commit (MAKARA_REV, default
# HEAD), or from a copy of its working tree (MAKARA_REV=WORKTREE).
#   make            the MPC Sample's Makara folder (aarch64 Linux, glibc 2.28, through zig) and the Mac bundle
#   make mpc        build/makara/mpc/makara/: makara.clap and an empty Presets folder
#   make mac        build/makara/mac/makara.clap (a macOS bundle, for clap-validator)
#   make screens    build/makara/screens/*.png: the panel's pages, drawn by the plug-in itself
#   make bench      render and draw times on this machine
#   make presets    the presets preset discovery finds, each loaded and played
#   make validate   clap-validator on the Mac bundle
ROOT := ../..
MAKARA_DIR ?= $(ROOT)/../lo-fly
MAKARA_REV ?= HEAD
OUT ?= $(ROOT)/build/makara
CLAP_INCLUDE ?= $(ROOT)/build/deps/clap/include
# National Park (SIL OFL 1.1), from Google Fonts' repository at a fixed commit: `make fonts`
FONT_DIR ?= $(OUT)/fonts
GFONTS_REV := 83c62e30d87daa70216dab6b984d00d20d96d585
NP_URL := https://raw.githubusercontent.com/google/fonts/$(GFONTS_REV)/ofl/nationalpark
PYTHON ?= python3
ZIG ?= zig
CXX_MAC ?= clang++
VALIDATOR ?= $(MAKARA_DIR)/.tools/clap-validator/bin/clap-validator

ifeq ($(MAKARA_REV),WORKTREE)
# The working tree's dsp/ as it is now, copied again on every make (times kept, so only changed files rebuild).
SRC := $(OUT)/makara-worktree
DSP := $(basename $(notdir $(wildcard $(MAKARA_DIR)/dsp/src/*.cpp)))
EXPORT_WHEN := FORCE
else
REV := $(shell git -C $(MAKARA_DIR) rev-parse --short=12 $(MAKARA_REV))
SRC := $(OUT)/makara-$(REV)
DSP := $(basename $(notdir $(filter %.cpp,$(shell git -C $(MAKARA_DIR) ls-tree --name-only $(REV) dsp/src/))))
EXPORT_WHEN :=
endif
OWN := plugin panel

INCLUDES := -I$(SRC)/dsp/include -I$(ROOT)/sdk/rhythmer-screen -I$(CLAP_INCLUDE) -I$(OUT)/gen
FLAGS := -std=c++20 -O2 -MMD -MP -fPIC -fvisibility=hidden -fvisibility-inlines-hidden -DNDEBUG $(INCLUDES)
WARN := -Wall -Wextra -Wno-unused-parameter
MPC_FLAGS := -target aarch64-linux-gnu.2.28 -mcpu=cortex_a55 -Wno-nullability-completeness

# Makara's factory presets, its presets/factory/*.makarapreset as C++ (its cmake/EmbedPresets.cmake).
GEN := factory_presets
MAC_OBJ := $(addprefix $(OUT)/mac/obj/,$(addsuffix .o,$(DSP) $(GEN) $(OWN)))
MPC_OBJ := $(addprefix $(OUT)/mpc/obj/,$(addsuffix .o,$(DSP) $(GEN) $(OWN)))
BUNDLE := $(OUT)/mac/makara.clap

all: mpc mac
mpc: $(OUT)/mpc/makara/makara.clap
mac: $(BUNDLE)/Contents/MacOS/makara $(BUNDLE)/Contents/Info.plist

$(SRC)/.exported: $(EXPORT_WHEN)
	@test -d $(MAKARA_DIR)/dsp || (echo "makara not found at $(MAKARA_DIR)"; exit 1)
	mkdir -p $(SRC)
ifeq ($(MAKARA_REV),WORKTREE)
	rsync -a --delete $(MAKARA_DIR)/dsp/ $(SRC)/dsp/
	rsync -a --delete $(MAKARA_DIR)/presets/factory/ $(SRC)/presets/factory/
	mkdir -p $(SRC)/cmake && cp $(MAKARA_DIR)/cmake/EmbedPresets.cmake $(SRC)/cmake/
else
	git -C $(MAKARA_DIR) archive $(REV) dsp presets/factory cmake/EmbedPresets.cmake | tar -x -C $(SRC)
endif
	touch $@
$(SRC)/dsp/src/%.cpp: | $(SRC)/.exported ;
.PRECIOUS: $(SRC)/dsp/src/%.cpp
$(SRC)/gen/factory_presets.cpp: $(SRC)/.exported
	cmake -DDIR=$(SRC)/presets/factory -DOUT=$@ -P $(SRC)/cmake/EmbedPresets.cmake

$(OUT)/gen/fonts.h: fonts.py $(FONT_DIR)/NationalPark.ttf
	$(PYTHON) fonts.py $(FONT_DIR)/NationalPark.ttf $@

fonts: $(FONT_DIR)/NationalPark.ttf
$(FONT_DIR)/NationalPark.ttf:
	@mkdir -p $(FONT_DIR)
	curl -sfL -o $(FONT_DIR)/NationalPark-OFL.txt $(NP_URL)/OFL.txt
	curl -sfL -o $@ '$(NP_URL)/NationalPark%5Bwght%5D.ttf'

HEADERS := store.h panel.h $(ROOT)/sdk/rhythmer-screen/rhythmer_screen.h

$(OUT)/mac/obj/%.o: $(SRC)/dsp/src/%.cpp | $(SRC)/.exported
	@mkdir -p $(@D)
	$(CXX_MAC) $(FLAGS) -c $< -o $@
$(OUT)/mac/obj/%.o: $(SRC)/gen/%.cpp
	@mkdir -p $(@D)
	$(CXX_MAC) $(FLAGS) -c $< -o $@
$(OUT)/mac/obj/%.o: %.cpp $(HEADERS) $(OUT)/gen/fonts.h | $(SRC)/.exported
	@mkdir -p $(@D)
	$(CXX_MAC) $(FLAGS) $(WARN) -c $< -o $@
$(OUT)/mpc/obj/%.o: $(SRC)/dsp/src/%.cpp | $(SRC)/.exported
	@mkdir -p $(@D)
	$(ZIG) c++ $(MPC_FLAGS) $(FLAGS) -c $< -o $@
$(OUT)/mpc/obj/%.o: $(SRC)/gen/%.cpp
	@mkdir -p $(@D)
	$(ZIG) c++ $(MPC_FLAGS) $(FLAGS) -c $< -o $@
$(OUT)/mpc/obj/%.o: %.cpp $(HEADERS) $(OUT)/gen/fonts.h | $(SRC)/.exported
	@mkdir -p $(@D)
	$(ZIG) c++ $(MPC_FLAGS) $(FLAGS) $(WARN) -c $< -o $@

# -z nodelete: the library stays mapped after the host's dlclose. Its statically linked libc++ leaves exit handlers
# behind that would otherwise call into unmapped code when the host exits (a crash, seen with any zig-built CLAP).
$(OUT)/mpc/makara/makara.clap: $(MPC_OBJ) makara.map $(OUT)/mpc/makara/FONTS.txt
	@mkdir -p $(@D)/Presets
	$(ZIG) c++ $(MPC_FLAGS) -shared -Wl,--version-script=makara.map -Wl,-z,nodelete -Wl,-s $(MPC_OBJ) -o $@
# The panel's type is drawn from National Park: its licence goes with the plug-in.
$(OUT)/mpc/makara/FONTS.txt: $(FONT_DIR)/NationalPark.ttf
	@mkdir -p $(@D)
	{ echo "Makara's panel draws its text from National Park, under the SIL Open Font License 1.1."; \
	  echo; cat $(FONT_DIR)/NationalPark-OFL.txt; } > $@

$(BUNDLE)/Contents/MacOS/makara: $(MAC_OBJ)
	@mkdir -p $(@D)
	$(CXX_MAC) -bundle $(MAC_OBJ) -o $@
$(BUNDLE)/Contents/Info.plist: Info.plist
	@mkdir -p $(@D)
	cp Info.plist $@

$(OUT)/mac/preview: preview.cpp $(MAC_OBJ)
	$(CXX_MAC) $(FLAGS) $(WARN) preview.cpp $(MAC_OBJ) -o $@

screens: $(OUT)/mac/preview
	@mkdir -p $(OUT)/screens
	$(OUT)/mac/preview $(OUT)/screens
bench: $(OUT)/mac/preview
	$(OUT)/mac/preview --bench
presets: $(OUT)/mac/preview
	$(OUT)/mac/preview --presets
validate: mac
	$(VALIDATOR) validate $(BUNDLE)

clean:
	rm -rf $(OUT)

-include $(MAC_OBJ:.o=.d) $(MPC_OBJ:.o=.d)
# The compiler writes the .d files; make never builds one.
%.d: ;

FORCE:
.PHONY: all mpc mac fonts screens bench presets validate clean FORCE
