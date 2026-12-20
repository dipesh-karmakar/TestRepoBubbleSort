# Bubble sort demo: build, unit tests, static analysis, coverage.
# Needs: gcc, g++, make, libgtest-dev; optional: cppcheck, clang-tidy, gcovr, clang-format.

CC       ?= gcc
CXX      ?= g++
BUILD    := build
REPORTS  := $(BUILD)/reports

# Strict warnings are part of the quality gate (MISRA-style hygiene).
CSTD     := -std=c99
WARN     := -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Wshadow \
            -Wcast-qual -Wcast-align -Wstrict-prototypes -Wmissing-prototypes \
            -Wundef -Wswitch-enum -Wformat=2 -Wnull-dereference -Wdouble-promotion
CFLAGS   := $(CSTD) $(WARN) -Werror -Iinclude -O0 -g
CXXFLAGS := -std=c++17 -Wall -Wextra -Iinclude -O0 -g
GTEST_LD := -lgtest -lgtest_main -pthread

LIB_SRC  := $(wildcard src/*.c)
LIB_OBJ  := $(LIB_SRC:src/%.c=$(BUILD)/obj/%.o)
TEST_SRC := $(wildcard tests/*.cpp)
TEST_BIN := $(BUILD)/test_runner

CPPCHECK_DIR := $(BUILD)/cppcheck
# Uses misra/misra.json (with your rule texts) when misra/rule_texts.txt exists,
# otherwise the plain addon, which reports rule numbers only.
ifneq ($(wildcard misra/rule_texts.txt),)
MISRA_ADDON := misra/misra.json
else
MISRA_ADDON := misra
endif

.PHONY: all test cppcheck misra tidy coverage format format-check analyze check clean help

all: $(LIB_OBJ)

$(BUILD)/obj/%.o: src/%.c | $(BUILD)/obj
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/obj:
	@mkdir -p $@

# ---- unit tests (GoogleTest, C code compiled with strict C flags) -----------
$(TEST_BIN): $(LIB_OBJ) $(TEST_SRC)
	$(CXX) $(CXXFLAGS) $(TEST_SRC) $(LIB_OBJ) $(GTEST_LD) -o $@

test: $(TEST_BIN)
	@mkdir -p $(REPORTS)
	$(TEST_BIN) --gtest_output=xml:$(REPORTS)/gtest.xml

# ---- static analysis ---------------------------------------------------------
cppcheck:
	@mkdir -p $(REPORTS) $(CPPCHECK_DIR)
	cppcheck --enable=warning,style,performance,portability --inconclusive \
	  --std=c99 --language=c --error-exitcode=2 --inline-suppr \
	  --suppress=missingIncludeSystem --cppcheck-build-dir=$(CPPCHECK_DIR) \
	  -Iinclude --xml --xml-version=2 src include 2> $(REPORTS)/cppcheck.xml
	@echo "cppcheck: clean (report: $(REPORTS)/cppcheck.xml)"

# Free MISRA C:2012 subset via the cppcheck addon. NOT a certified checker.
# NOTE: --enable=style is required. Without it cppcheck silently drops every
# addon finding and the check always looks clean.
misra:
	@mkdir -p $(REPORTS) $(CPPCHECK_DIR)
	@cppcheck --addon=$(MISRA_ADDON) --enable=style --std=c99 --language=c \
	  --suppress=missingIncludeSystem --cppcheck-build-dir=$(CPPCHECK_DIR) \
	  -Iinclude --template='{file}:{line}: [{id}] {message}' \
	  src include 2> $(REPORTS)/misra.txt; \
	  cat $(REPORTS)/misra.txt; \
	  n=$$(grep -c 'misra-c2012' $(REPORTS)/misra.txt || true); \
	  echo "misra: $$n finding(s)"; \
	  [ "$$n" -eq 0 ]

tidy:
	clang-tidy $(LIB_SRC) -- $(CSTD) -Iinclude

# ---- coverage ----------------------------------------------------------------
coverage:
	@rm -rf $(BUILD)/cov && mkdir -p $(BUILD)/cov $(REPORTS)
	$(CC) $(CFLAGS) --coverage -c src/bubble_sort.c -o $(BUILD)/cov/bubble_sort.o
	$(CXX) $(CXXFLAGS) --coverage $(TEST_SRC) $(BUILD)/cov/bubble_sort.o $(GTEST_LD) -o $(BUILD)/cov/test_cov
	$(BUILD)/cov/test_cov > /dev/null
	gcovr --root . --object-directory $(BUILD)/cov --filter 'src/' \
	  --print-summary --txt $(REPORTS)/coverage.txt \
	  --html-details $(REPORTS)/coverage.html --cobertura $(REPORTS)/coverage.xml \
	  --fail-under-line 90 --fail-under-branch 80
	@cat $(REPORTS)/coverage.txt

# ---- formatting --------------------------------------------------------------
format:
	clang-format -i $(LIB_SRC) include/*.h $(TEST_SRC)

format-check:
	clang-format --dry-run --Werror $(LIB_SRC) include/*.h

# ---- aggregate gates ---------------------------------------------------------
analyze: cppcheck misra

# Full quality gate used by the AI pipeline and Jenkins.
check:
	@scripts/run_checks.sh

clean:
	rm -rf $(BUILD)

help:
	@echo "make test       build + run GoogleTest suite (JUnit XML in $(REPORTS))"
	@echo "make cppcheck   general static analysis"
	@echo "make misra      free MISRA C:2012 subset (cppcheck addon)"
	@echo "make coverage   gcov/gcovr report with thresholds"
	@echo "make check      everything, writes $(REPORTS)/summary.md"

# ---- application and library --------------------------------------------------
APP_BIN := $(BUILD)/bubblesort_demo

.PHONY: app lib
app: $(LIB_OBJ) app/main.c
	$(CC) $(CFLAGS) app/main.c $(LIB_OBJ) -o $(APP_BIN)

lib: $(LIB_OBJ)
	ar rcs $(BUILD)/libbubblesort.a $(LIB_OBJ)
