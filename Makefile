CXX := clang++
TARGET := build/ome
SRC := $(wildcard src/*.cpp)
OBJ := $(patsubst src/%.cpp,build/%.o,$(SRC))

CPPFLAGS := -Iinclude -DNDEBUG
CXXFLAGS := -std=c++20 -O3 -mcpu=native -flto -fno-exceptions -fno-rtti \
	-Wall -Wextra -Wpedantic
LDFLAGS := -flto

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJ)
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) $^ -o $@

build/%.o: src/%.cpp include/types.h include/matching_engine.h include/ring_buffer.h
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build
