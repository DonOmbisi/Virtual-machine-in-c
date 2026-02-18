# ===== CVM Makefile (MSYS2 / Windows-friendly) =====

CC      := gcc
CFLAGS  := -Iinclude -std=c11 -O2 -Wall -Wextra
LDFLAGS :=

BUILD   := build

# Core sources (no CLIs, no benchmarks, no tests)
SRC_CORE := \
  src/vm/vm.c \
  src/vm/execution.c \
  src/vm/dispatcher.c \
  src/vm/gas.c \
  src/vm/state_hash.c \
  src/vm/deterministic.c \
  src/stack/stack.c \
  src/stack/callstack.c \
  src/frame/frame.c \
  src/verifier/verifier.c \
  src/assembler/lexer.c \
  src/assembler/parser.c \
  src/assembler/symbol_table.c \
  src/assembler/assembler.c \
  src/memory/memory.c \
  src/utils/error.c \
  src/utils/logger.c \
  src/bytecode.c \


# CLI entrypoints (edit names if your repo uses different tool filenames)
SRC_ASM := src/tools_asm.c
SRC_RUN := src/tools_run.c

# Benchmarks
SRC_BENCH_VM := benchmarks/benchmark_vm_vs_native.c
SRC_BENCH_DISPATCH := benchmarks/benchmark_dispatch.c

# Tests
SRC_TESTS := \
  tests/test_runner.c \
  tests/unit/test_stack.c \
  tests/unit/test_callstack.c \
  tests/unit/test_vm_arithmetic.c \
  tests/unit/test_branching.c \
  tests/unit/test_calls.c \
  tests/unit/test_verifier.c \
  tests/unit/test_gas.c \
  tests/unit/test_state_hash.c \
  tests/integration/test_factorial.c \
  tests/integration/test_recursion_depth.c \
  tests/integration/test_deterministic_mode.c

.PHONY: all clean dirs asm run bench test

all: dirs asm run bench test

dirs:
	@mkdir -p $(BUILD)

# --- Tools ---
asm: dirs
	$(CC) $(CFLAGS) $(SRC_CORE) $(SRC_ASM) -o $(BUILD)/cvm-asm.exe $(LDFLAGS)

run: dirs
	$(CC) $(CFLAGS) $(SRC_CORE) $(SRC_RUN) -o $(BUILD)/cvm-run.exe $(LDFLAGS)

# --- Benchmarks ---
bench: dirs
	$(CC) $(CFLAGS) $(SRC_CORE) $(SRC_BENCH_VM) -o $(BUILD)/cvm-bench-vm-vs-native.exe $(LDFLAGS)
	$(CC) $(CFLAGS) $(SRC_CORE) $(SRC_BENCH_DISPATCH) -o $(BUILD)/cvm-bench-dispatch.exe $(LDFLAGS)

# --- Tests ---
test: dirs
	$(CC) $(CFLAGS) $(SRC_CORE) $(SRC_TESTS) -o $(BUILD)/test_runner.exe $(LDFLAGS)

clean:
	rm -rf $(BUILD)
	rm -f examples/*.cvm
