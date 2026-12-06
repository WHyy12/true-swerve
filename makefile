# VEXcode makefile 2019_03_26_01

# show compiler output
VERBOSE = 0

# include toolchain options
include vex/mkenv.mk

# location of the project source cpp c, and h files
SRC_C  = $(wildcard src/*.cpp) 
SRC_C += $(wildcard src/*.c)
SRC_C += $(wildcard src/*/*.cpp) 
SRC_C += $(wildcard src/*/*.c)
SRC_H  = $(wildcard include/*.h)
SRC_H += $(wildcard include/*/*.h)
SRC_H += $(wildcard src/*.h)
SRC_H += $(wildcard src/*/*.h)

OBJ = $(addprefix $(BUILD)/, $(addsuffix .o, $(basename $(SRC_C))) )


# additional dependancies
SRC_A  = makefile

# project header file locations
INC_F  = include src

# build targets
all: $(BUILD)/$(PROJECT).bin

# --- SHARED HOST TESTING CONFIG ---
HOST_CXX = g++
HOST_CXXFLAGS = -std=c++11 -Wall -Wextra -Iinclude -Isrc

# Exclude main.cpp (which initializes VEX Brain hardware/competition tasks)
TESTABLE_SRC = src/util/math_utils.cpp \
               src/util/pid_controller.cpp \
               src/util/vector2d.cpp

# --- MANUAL / SIMULATION TESTS ---
SIM_SRC = $(filter-out tests/doctest_main.cpp $(wildcard tests/doctest*.cpp) $(wildcard tests/doctest*/*.cpp), $(wildcard tests/*.cpp) $(wildcard tests/*/*.cpp))
SIM_TARGET = $(BUILD)/run_sim_tests

test: $(SIM_TARGET)
	./$(SIM_TARGET)

$(SIM_TARGET): $(SIM_SRC) $(TESTABLE_SRC)
ifeq ($(OS),Windows_NT)
	@if not exist "$(subst /,\,$(BUILD))" mkdir "$(subst /,\,$(BUILD))"
else
	@mkdir -p $(BUILD)
endif

	$(HOST_CXX) $(HOST_CXXFLAGS) $^ -o $@

# --- DOCTEST UNIT TESTS ---
UNIT_SRC = $(wildcard tests/doctest*.cpp) $(wildcard tests/doctest*/*.cpp)
UNIT_TARGET = $(BUILD)/run_unit_tests

doctest: $(UNIT_TARGET)
	./$(UNIT_TARGET)

$(UNIT_TARGET): $(UNIT_SRC) $(TESTABLE_SRC)
ifeq ($(OS),Windows_NT)
	@if not exist "$(subst /,\,$(BUILD))" mkdir "$(subst /,\,$(BUILD))"
else
	@mkdir -p $(BUILD)
endif
	$(HOST_CXX) $(HOST_CXXFLAGS) $^ -o $@

.PHONY: test doctest

# include build rules
include vex/mkrules.mk