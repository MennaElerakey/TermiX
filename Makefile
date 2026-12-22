CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude -MMD -MP
SRCS     = src/main.cpp src/parser.cpp src/executor.cpp src/builtins.cpp
OBJS     = $(SRCS:src/%.cpp=build/%.o)
TARGET   = termix

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET)

build/%.o: src/%.cpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) -c $< -o $@

test: all
	sh tests/smoke.sh

clean:
	rm -rf build $(TARGET)

-include $(OBJS:.o=.d)

.PHONY: all test clean
