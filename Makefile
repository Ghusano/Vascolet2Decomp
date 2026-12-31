# Used by build.sh. Rebuilds only what changed.
CXX      := g++
CXXFLAGS := -std=c++17 -O2 -mfpmath=sse -msse2 -Wall -DUNICODE -D_UNICODE -Isrc -MMD -MP
LDFLAGS  := -static
LDLIBS   := -ld3d9 -ld3dx9_43 -ldinput8 -ldxguid -lwinmm -lgdi32 -lole32 -lshell32 -luser32

GAME   := $(wildcard src/*.cpp src/*/*.cpp src/*/*/*.cpp)
ENGINE := $(wildcard src/engine/*.cpp)
obj     = $(patsubst %.cpp,build/obj/%.o,$(1))

game: build/vascolet2.exe
demo: build/engine_demo.exe
test: build/engine_test.exe
	build/engine_test.exe

build/vascolet2.exe: $(call obj,$(GAME))
	$(CXX) $(LDFLAGS) -mwindows -o $@ $^ $(LDLIBS)
build/engine_demo.exe: $(call obj,$(ENGINE) tests/engine_demo.cpp)
	$(CXX) $(LDFLAGS) -mwindows -o $@ $^ $(LDLIBS)
build/engine_test.exe: $(call obj,$(ENGINE) tests/engine_test.cpp)
	$(CXX) $(LDFLAGS) -o $@ $^ $(LDLIBS)

build/obj/%.o: %.cpp
	@mkdir -p $(@D)
	@echo $<
	@$(CXX) $(CXXFLAGS) -c -o $@ $<

.PHONY: game demo test
.SECONDARY:
-include $(patsubst %.o,%.d,$(call obj,$(GAME) $(wildcard tests/*.cpp)))
