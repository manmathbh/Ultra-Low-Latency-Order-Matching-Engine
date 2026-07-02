CXX := clang++
TARGET := build/ome
BENCH := build/bench
TEST := build/test
HDR := include/types.h include/matching_engine.h include/ring_buffer.h

CPPFLAGS := -Iinclude -DNDEBUG
TEST_CPPFLAGS := -Iinclude
CXXFLAGS := -std=c++20 -O3 -mcpu=native -flto -fno-exceptions -fno-rtti \
	-Wall -Wextra -Wpedantic
LDFLAGS := -flto

.PHONY: all clean run bench test

all: $(TARGET)

$(TARGET): build/main.o
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) $^ -o $@

$(BENCH): build/bench.o
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) $^ -o $@

$(TEST): build/test.o
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) $^ -o $@

build/%.o: src/%.cpp $(HDR)
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

build/test.o: tests/test.cpp $(HDR)
	@mkdir -p $(@D)
	$(CXX) $(TEST_CPPFLAGS) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

bench: $(BENCH)
	./$(BENCH)

test: $(TEST)
	./$(TEST)

clean:
	rm -rf build
