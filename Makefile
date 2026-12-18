CXX ?= g++
CXXFLAGS ?= -std=c++11 -Wall -Wextra -Werror -O2

SRC = src/main.cpp src/flight.cpp src/seats.cpp src/utils.cpp
TEST_SRC = tests/test_main.cpp src/flight.cpp src/seats.cpp src/utils.cpp

ifeq ($(OS),Windows_NT)
	EXT = .exe
	MKDIR = if not exist build mkdir build
	RM = if exist build rmdir /s /q build
else
	EXT =
	MKDIR = mkdir -p build
	RM = rm -rf build
endif

APP = build/airline_system$(EXT)
TEST_BIN = build/test_runner$(EXT)

.PHONY: all test run clean

all: $(APP)

$(APP): $(SRC) src/flight.h src/seats.h src/utils.h
	$(MKDIR)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(APP)

$(TEST_BIN): $(TEST_SRC) src/flight.h src/seats.h src/utils.h
	$(MKDIR)
	$(CXX) $(CXXFLAGS) $(TEST_SRC) -o $(TEST_BIN)

test: $(TEST_BIN)
	./$(TEST_BIN)

run: $(APP)
	./$(APP)

clean:
	$(RM)
