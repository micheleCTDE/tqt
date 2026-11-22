TQT_ROOT ?= $(abspath ../..)
BUILD_DIR ?= build
CXX ?= g++
CXXFLAGS ?= -g -O1
SANITIZERS ?= -fsanitize=address,undefined -fno-omit-frame-pointer

CPPFLAGS += -I$(TQT_ROOT)/include -I$(TQT_ROOT)/mkspecs/linux-g++
CXXFLAGS += -std=gnu++11 $(SANITIZERS)
LDFLAGS += $(SANITIZERS) -L$(TQT_ROOT)/lib -Wl,-rpath,$(TQT_ROOT)/lib
LDLIBS += -ltqt-mt

TEST := $(BUILD_DIR)/tqgcache_reentrancy
CACHE_IMPL := $(BUILD_DIR)/tqgcache.o $(BUILD_DIR)/tqglist.o $(BUILD_DIR)/tqgdict.o
CASES := normal-operations set-max-cost rejected-insert eviction-clear \
	clear-recursive eviction-insert eviction-insert-repeat eviction-reinsert-reject \
	eviction-find-promotion \
	reentrant-duplicate-key clear-insert clear-insert-repeat destructor-insert \
	recursive-operations string-ascii

.PHONY: all check clean

all: $(TEST)

$(BUILD_DIR):
	mkdir -p $@

$(BUILD_DIR)/%.o: $(TQT_ROOT)/src/tools/%.cpp | $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(TEST): tqgcache_reentrancy.cpp $(CACHE_IMPL)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $^ $(LDFLAGS) $(LDLIBS) -o $@

check: all
	@set -e; for case in $(CASES); do \
	  echo "CASE $$case"; \
	  ASAN_OPTIONS="$${ASAN_OPTIONS:-detect_leaks=1:halt_on_error=1}" \
	  UBSAN_OPTIONS="$${UBSAN_OPTIONS:-halt_on_error=1:print_stacktrace=1}" \
	  $(TEST) $$case; \
	done

clean:
	$(RM) $(TEST) $(CACHE_IMPL)
