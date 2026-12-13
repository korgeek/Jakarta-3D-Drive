CXX := xcrun clang++
CXXFLAGS := -std=c++20 -arch arm64 -O3 -fno-fast-math -Wall -Wextra -isystem vendor/metal-cpp-main -mmacosx-version-min=14.0
LDLIBS := -framework Foundation -framework Metal -framework MetalFX -framework CoreText -framework CoreGraphics -framework CoreFoundation
all: build/probe build/sudirman
build:
	mkdir -p build
build/%: src/%.cpp $(wildcard src/*.hpp src/*.inc) | build
	$(CXX) $(CXXFLAGS) $< -o $@ $(LDLIBS)
build/revised: src/sudirman.cpp $(wildcard src/*.hpp src/*.inc) | build
	$(CXX) $(CXXFLAGS) $< -o $@ $(LDLIBS)
