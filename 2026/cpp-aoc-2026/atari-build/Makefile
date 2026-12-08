# Cross-compile the solutions (and tests) for the Atari ST with the cross-mint toolchain,
# and run them headlessly in Hatari.
#   make               build aoc.tos and aoc_test.ttp
#   make test          run aoc_test.ttp in Hatari (exit status = test result)
#   make run           run aoc.tos (all days) in Hatari
#   make clean

TOOLCHAIN ?= $(HOME)/opt/crossmint/gcc-15.2.0-mintelf-20250810-bin-macos/opt/cross-mint
PREFIX    ?= $(TOOLCHAIN)/bin/m68k-atari-mintelf-
CXX       := $(PREFIX)g++

# Where the Atari binaries look for input files, relative to the current directory there.
AOC_INPUT_DIR ?= .

# The 68000 build runs on every Atari. Later CPUs (e.g. -m68030) link libraries that need
# an FPU, so won't start on machines without one, such as a stock Falcon.
CPU      ?= -m68000
CXXFLAGS ?= -O2 $(CPU)
CXXFLAGS += -std=c++23 -Wall -Wextra -I../src -Isrc -MMD -MP
LDFLAGS  += $(CPU) -s

LIB_SRCS  := $(filter-out ../src/main.cpp,$(wildcard ../src/*.cpp)) $(wildcard src/*.cpp)
TEST_SRCS := $(wildcard ../test/*.cpp)

LIB_OBJS  := $(patsubst %.cpp,obj/%.o,$(subst ../,,$(LIB_SRCS)))
MAIN_OBJ  := obj/src/main.o
TEST_OBJS := $(patsubst ../test/%.cpp,obj/test/%.o,$(TEST_SRCS))

all: aoc.tos aoc_test.ttp

aoc.tos: $(MAIN_OBJ) $(LIB_OBJS)
	$(CXX) $(LDFLAGS) -o $@ $^

aoc_test.ttp: $(TEST_OBJS) $(LIB_OBJS)
	$(CXX) $(LDFLAGS) -o $@ $^

obj/src/main.o: CXXFLAGS += -DWAIT_FOR_KEYPRESS_BEFORE_QUIT
obj/src/util.o: CXXFLAGS += -DAOC_INPUT_DIR=\"$(AOC_INPUT_DIR)\"

# Atari-only sources (atari-build/src) and shared sources (../src) both land in obj/src.
obj/src/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

obj/src/%.o: ../src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

obj/test/%.o: ../test/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -isystem ../third_party/doctest \
		-DDOCTEST_CONFIG_NO_MULTITHREADING -DDOCTEST_CONFIG_NO_POSIX_SIGNALS \
		-DDOCTEST_CONFIG_COLORS_NONE -c $< -o $@

# --- Running in Hatari ---------------------------------------------------------------
# The program and the puzzle inputs are copied into hd/, which Hatari mounts as drive C:
# and autostarts the program from. The program quits Hatari via NatFeats when it's done;
# HATARI_MAX_VBLS is just a safety net in case it hangs (50 VBLs = 1 emulated second).

HATARI          ?= $(HOME)/GitProjects/hatari/cmake-build-release/src/Hatari.app/Contents/MacOS/Hatari
TOS             ?= $(HOME)/Dropbox/AtariST/TOS/emutos-1024k-1.1.1/etos1024k.img
INPUTS          ?= ../../../advent-of-code-input/2026
HATARI_MACHINE  ?= st
HATARI_MEMSIZE  ?= 4
HATARI_CPUCLOCK ?= 256
HATARI_MAX_VBLS ?= 180000
HATARI_FLAGS    ?= --log-level error --sound off --fast-forward on --fast-boot on \
                   --tos $(TOS) --machine $(HATARI_MACHINE) --memsize $(HATARI_MEMSIZE) \
                   --cpuclock $(HATARI_CPUCLOCK) --conout 2 --natfeats on \
                   --run-vbls $(HATARI_MAX_VBLS)
HATARI_ENV      := SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy

# Copy whichever program is being run, plus the inputs, into hd/.
hd/%: % FORCE
	@rm -rf hd && mkdir -p hd
	@cp $< hd/
	@cp $(INPUTS)/*.txt hd/ 2>/dev/null || true

test: hd/aoc_test.ttp
	$(HATARI_ENV) $(HATARI) $(HATARI_FLAGS) hd/aoc_test.ttp

run: hd/aoc.tos
	$(HATARI_ENV) $(HATARI) $(HATARI_FLAGS) hd/aoc.tos

clean:
	rm -rf obj hd aoc.tos aoc_test.ttp

.PHONY: all test run clean FORCE

-include $(LIB_OBJS:.o=.d) $(MAIN_OBJ:.o=.d) $(TEST_OBJS:.o=.d)
