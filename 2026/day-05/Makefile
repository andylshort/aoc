# clang++ by default, since -Weverything is clang-only; `make CXX=...` still
# overrides. (`CXX ?= ...` would never apply: make predefines CXX.)
ifeq ($(origin CXX),default)
CXX := clang++
endif

# Every warning, minus the ones that don't fit a C++23-only codebase:
#  - *compat*: complaints that code won't compile under older standards;
#  - unsafe-buffer-usage: flags normal idioms such as
#    std::from_chars(s.data(), s.data() + s.size(), ...).
WARNINGS := -Weverything -Werror \
            -Wno-c++98-compat-pedantic \
            -Wno-pre-c++14-compat-pedantic \
            -Wno-pre-c++17-compat-pedantic \
            -Wno-pre-c++20-compat-pedantic \
            -Wno-pre-c++23-compat-pedantic \
            -Wno-unsafe-buffer-usage

CXXFLAGS := -std=c++23 $(WARNINGS) -Isrc -MMD -MP

RELEASE_FLAGS := -O3 -march=native -DNDEBUG
DEBUG_FLAGS   := -O0 -g3 -fno-omit-frame-pointer -D_GLIBCXX_ASSERTIONS

# Tests run under ASan + UBSan by default; `make test SANITIZE=0` disables them.
# Each mode gets its own object dir, so toggling never needs a `make clean`.
SANITIZE ?= 1
ifeq ($(SANITIZE),1)
DEBUG_FLAGS += -fsanitize=address,undefined
DEBUG_DIR   := debug-san
else
DEBUG_DIR   := debug
endif

BUILD := build

# Solution logic, shared by the solver binary and the test binary.
LIB_SRCS  := src/solution.cpp src/buttons.cpp
MAIN_SRCS := src/main.cpp
TEST_SRCS := $(wildcard tests/*.cpp)

# Solver is built optimised; tests are built with sanitizers + assertions.
REL_OBJS  := $(patsubst %.cpp,$(BUILD)/release/%.o,$(LIB_SRCS) $(MAIN_SRCS))
TEST_OBJS := $(patsubst %.cpp,$(BUILD)/$(DEBUG_DIR)/%.o,$(LIB_SRCS) $(TEST_SRCS))

SOLVE_BIN := $(BUILD)/solve
TEST_BIN  := $(BUILD)/$(DEBUG_DIR)/run-tests

INPUT ?= input.txt

.PHONY: all run test clean
all: $(SOLVE_BIN) $(TEST_BIN)

run: $(SOLVE_BIN)
	./$(SOLVE_BIN) $(INPUT)

test: $(TEST_BIN)
	./$(TEST_BIN)

$(SOLVE_BIN): $(REL_OBJS)
	$(CXX) $(CXXFLAGS) $(RELEASE_FLAGS) $^ -o $@

$(TEST_BIN): $(TEST_OBJS)
	$(CXX) $(CXXFLAGS) $(DEBUG_FLAGS) $^ -o $@

$(BUILD)/release/%.o: %.cpp
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $(RELEASE_FLAGS) -c $< -o $@

$(BUILD)/$(DEBUG_DIR)/%.o: %.cpp
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $(DEBUG_FLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD)

-include $(REL_OBJS:.o=.d) $(TEST_OBJS:.o=.d)
