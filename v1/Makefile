CXX := xcrun clang++
CXXFLAGS := -std=c++20 -arch arm64 -O3 -fno-fast-math -Wall -Wextra -isystem vendor/metal-cpp-main -mmacosx-version-min=14.0
LDLIBS := -framework Foundation -framework Metal -framework MetalFX -framework CoreText -framework CoreGraphics -framework CoreFoundation
all: build/probe build/sudirman build/score
build:
	mkdir -p build
build/%: src/%.cpp $(wildcard src/*.hpp) | build
	$(CXX) $(CXXFLAGS) $< -o $@ $(LDLIBS)
