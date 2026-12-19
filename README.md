![cpuid-cli logo](images/logo.jpg)

# cpuid-cli

A lightweight C++17 command-line tool for querying and human-readably decoding x86-64 `CPUID` instructions on Linux and Windows.

## Overview

`cpuid-cli` executes the `CPUID` instruction directly via platform-specific assembly (`cpuid_func_linux.S` / `cpuid_func_windows.S`), encapsulates the returned register values (`RAX`, `RBX`, `RCX`, `RDX`), and decodes numerous basic and extended CPUID leaves (including subleaves) using modular parser classes.

### Core Components

* **`main.cpp`**: CLI entry point, hex argument parsing (`RAX` / optional `RCX`), `CPUID` execution, and output formatting.

* **`cpuid_func.*` / `*.S`**: Direct `CPUID` execution following the System V AMD64 ABI (Linux) and Microsoft x64 calling convention (Windows).

* **`cpuid_response.*`**: Representation of the 4 returned registers (`RAX`, `RBX`, `RCX`, `RDX`).

* **`bit_extractor.*`**: Helper class for extracting individual bits and bit ranges from register values.

* **`ParserDispatcher.*` & `IParser.h`**: Factory and interface layer for selecting the appropriate leaf parser.

* **`Parser_*` / `Parser_Ext_*`**: Specialized parsers for basic leaves (`0x00`–`0x17`) and extended leaves (`0x80000000`–`0x80000008`).

* **`CpuRegString.*` & `ParserString.*`**: Helper classes for decoding ASCII vendor/brand strings and formatting output text.

## Requirements

* **Architecture:** x86-64 (64-bit system required; enforced via `static_assert(sizeof(size_t) == 8, ...)`).

* **Compiler:** GCC with C++17 support (`Makefile.settings` enables strict GCC-specific warning flags such as `-Wall -Wextra -pedantic -Weffc++ -Werror`).

* **Build Tools:** `make` (Linux or MinGW/MSYS2 on Windows) and an assembler (GAS / `g++`).

## Building

The project uses a `Makefile`-based build system with `Makefile.settings` and `Makefile.files`.

### Linux

```
make linux

```

### Windows (x64, MinGW)

```
make windows

```

### Updating Dependencies

If `#include` directives change, regenerate the static header dependencies in `Makefile.files`:

```
make deps

```

## Usage

Pass the desired **CPUID leaf (`EAX`/`RAX`)** and an optional **subleaf (`ECX`/`RCX`)** as hexadecimal values:

```
./cpuid-cli <RAX_hex> [RCX_hex]

```

### Examples

```
# Query vendor string and maximum basic leaf (Leaf 0x0)
./cpuid-cli 0

# Processor version and feature flags (Leaf 0x1)
./cpuid-cli 1

# Structured extended feature flags (Leaf 0x7, Subleaf 0x0)
./cpuid-cli 7 0

# Deterministic cache parameters (Leaf 0x4, Subleaf 0x0)
./cpuid-cli 4 0

# Processor brand string (Extended leaves 0x80000002 to 0x80000004)
./cpuid-cli 80000002
./cpuid-cli 80000003
./cpuid-cli 80000004

```

## Supported CPUID Leaves

### Basic Leaves

* **`0x00`**: Maximum Basic Leaf & Vendor-ID String

* **`0x01`**: Version Information, Family/Model/Stepping & Feature Flags (ECX/EDX)

* **`0x02`**: Cache and TLB Descriptors

* **`0x03`**: Processor Serial Number

* **`0x04`**: Deterministic Cache Parameters

* **`0x05`**: MONITOR / MWAIT

* **`0x06`**: Thermal and Power Management

* **`0x07`**: Structured Extended Feature Flags (Subleaf `0`)

* **`0x09`**: Direct Cache Access Information

* **`0x0A`**: Architectural Performance Monitoring

* **`0x0B`**: Extended Topology Enumeration

* **`0x0D`**: Processor Extended State Enumeration (Subleaf `0`, `1`)

* **`0x0F`**: Platform QoS Monitoring / L3 Cache Monitoring (Subleaf `0`, `1`)

* **`0x10`**: Platform QoS / RDT Enumeration – L3 CAT, L2 CAT, MBA (Subleaf `0`–`3`)

* **`0x12`**: SGX Capabilities, Attributes & EPC Sections (Subleaf `0`–`2+`)

* **`0x14`**: Intel Processor Trace (Subleaf `0`, `1`)

* **`0x15`**: Time Stamp Counter / Core Crystal Clock

* **`0x16`**: Processor Frequency Information

* **`0x17`**: SoC Vendor Attribute Enumeration (Subleaf `0`, `1`–`3`)

### Extended Leaves

* **`0x80000000`**: Maximum Extended Function CPUID Information

* **`0x80000001`**: Extended Processor Signature and Feature Bits

* **`0x80000002` – `0x80000004`**: Processor Brand String (48 characters)

* **`0x80000006`**: Extended L2 Cache Features

* **`0x80000007`**: Advanced Power Management (including Invariant TSC)

* **`0x80000008`**: Physical / Linear Address Size & Capabilities

## Known Issues & Roadmap (from Code Analysis)

A static code analysis of the project identified the following bugs and modernization opportunities:

### Known Bugs / Limitations

* **`Parser_12_0` (Undefined Behavior on Shift):** Maximum SGX enclave size calculation uses `1U << shift` (32-bit). For shifts $\ge 32$, this causes undefined behavior and should be changed to `size_t{1} << shift` or `uint64_t{1} << shift`.

* **`Parser_B_0` (`parseRDX`):** The formatted `ParserString` for the `x2APIC ID` is constructed but never pushed via `m_result.push_back(pstr.str())`. Additionally, `EDX[31:0]` should not be left-shifted by `shift_value` (`EAX[4:0]`).

* **`Parser_10_3`:** `m_response_ok` is initialized in the constructor but not checked in `parse()`, causing unknown subleaves $> 3$ to be parsed as subleaf `3`.

* **`Parser_D_1` (`parseRBX`):** Minor typo in the output text (`"XCRO | IA32_XSS"` instead of `"XCR0 | IA32_XSS"`).

* **`Parser_2_0`:** Encoding artifact `"K-ľop"` instead of `"K-uop"` / `"K-μop"` in descriptor strings `0x70`–`0x72`.

* **Input Validation (`main.cpp`):** `str2hex` relies on `std::stringstream` and does not validate invalid characters or overflows (e.g., `"xyz"` is silently parsed as `0`).

### Planned Improvements (Refactoring)

* **Modern Memory Management:** Replace raw `IParser*` (`new`/`delete`) in `ParserDispatcher` and the subleaf chains (`m_next`) with `std::unique_ptr<IParser>` and direct dispatching on `(RAX, RCX)`.

* **Types & Efficiency:**

  * Use `std::uint32_t` for CPUID register values (instead of 64-bit `size_t`).

  * Switch `bit_extractor` to direct bitmasks/shifts instead of `std::bitset` loops, and add bounds checking.

  * Use `static const` / `constexpr std::array` instead of rebuilding local `std::map` tables on every `parse()` call and in `ParserDispatcher`.

  * Use `std::from_chars` (`<charconv>`) for fast, error-checked hex parsing in `main.cpp`.

* **Header Hygiene & Build System:**

  * Add complete, self-contained `#include` directives in all `.h` files (e.g., `#include "IParser.h"`, `#include <string>`).

  * Use explicit object lists (`$(FILES_OBJ) cpuid_func.o`) instead of `*.o` when linking, and add a separate debug profile (`-g -O0` / ASan / UBSan) to the `Makefile`.