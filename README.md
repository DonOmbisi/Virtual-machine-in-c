# CVM

[![Build Status](https://img.shields.io/badge/build-passing-green)](https://example.com)  <!-- Placeholder badge -->

A deterministic, stack-based virtual machine written in C, designed for safe and efficient execution of custom bytecode.

## Table of Contents

- [Features](#features)
- [Architecture](#architecture)
- [Installation](#installation)
- [Usage](#usage)
- [Examples](#examples)
- [Testing](#testing)
- [Benchmarks](#benchmarks)
- [Contributing](#contributing)
- [License](#license)

## Features

- **Custom Bytecode Instruction Set**: Supports arithmetic, control flow, stack operations, and function calls.
- **Stack-Based Execution**: Value stack for operands, call stack for frames.
- **Function Support**: CALL/RET with frame pointers, recursive functions.
- **Static Verification**: WASM-style stack depth verification to prevent underflow.
- **Gas Metering**: EVM-style gas accounting to limit execution and prevent infinite loops.
- **Deterministic Mode**: Ensures reproducible execution, disallows side effects like PRINT.
- **Binary Bytecode Format**: Portable binary format for compiled programs.
- **Assembler**: Converts assembly code to bytecode.
- **State Hashing**: FNV-1a hashing for final state in deterministic mode.
- **Comprehensive Tests**: Unit and integration tests.
- **Benchmarking**: Compare VM performance vs. native C.

## Architecture

CVM follows a classic fetch-decode-execute cycle with instruction-level gas accounting and bounds checks.

Key components:

- **Execution Engine** (`src/vm/`): Core VM logic.
- **Value Stack** (`src/stack/`): Operand stack.
- **Call Stack + Frames** (`src/frame/`, `src/stack/callstack.c`): Function call management.
- **Static Verifier** (`src/verifier/`): Validates bytecode.
- **Assembler + Parser** (`src/assembler/`): Converts .asm to bytecode.
- **Binary Format** (`src/bytecode.c`): Load/save bytecode files.
- **Gas Model** (`src/vm/gas.c`): Opcode costs.
- **Deterministic Mode**: Enforced in execution.
- **State Hashing** (`src/vm/state_hash.c`): Final state hash.

## Installation

Clone the repository and build using Make.

```bash
make
```

This produces the following executables in `build/`:

- `cvm-asm.exe`: Assembler
- `cvm-run.exe`: VM runner
- `cvm-bench.exe`: Benchmark tool
- `test_runner.exe`: Test suite

## Usage

### Assembling Code

Compile assembly files to bytecode:

```bash
./build/cvm-asm.exe examples/functions/factorial_recursive.asm build/fact.cvm
```

### Running Programs

Execute bytecode with gas limit and deterministic flag:

```bash
./build/cvm-run.exe build/fact.cvm 4000000 1
```

Arguments:
- `<file.cvm>`: Bytecode file
- `<gas_limit>`: Maximum gas for execution
- `<deterministic_flag>`: 1 for deterministic mode (disables PRINT), 0 otherwise

### Deterministic Mode

- PRINT opcode disallowed
- Execution is fully deterministic
- Final state hashed for reproducibility

### Gas Model

Each opcode has a cost; execution halts on gas exhaustion.

### Verifier

Pre-execution validation:
- Stack depth simulation
- Underflow detection
- Control flow checks
- Max stack usage calculation

## Examples

See `examples/` directory for sample assembly code.

- **Basic**: add, countdown, branching
- **Functions**: recursive factorial, Fibonacci
- **Gas**: infinite loop (for testing)
- **Deterministic**: state hash demo

## Testing

Run the test suite:

```bash
./build/test_runner.exe
```

Tests cover:
- Stack operations
- Call stack
- Arithmetic
- Branching
- CALL/RET
- Verifier
- Gas
- State hashing
- Recursion
- Deterministic mode

## Benchmarks

Compare VM vs. native performance:

```bash
./build/cvm-bench.exe
```

Measures dispatch overhead, function call cost, gas tracking.

## Contributing

Contributions welcome! Please submit issues or pull requests.

## License

[MIT License](LICENSE)

---

For more details, see the `docs/` directory.