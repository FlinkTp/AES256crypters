# AES-256 Implementation

This project provides a C++ implementation of the AES-256 encryption algorithm. It includes a core library, an API DLL, and a command-line interface (CLI) for encrypting and decrypting files.

## Features

- **Algorithm**: AES-256
- **Modes of Operation**:
  - ECB (Electronic Codebook)
  - CBC (Cipher Block Chaining) - uses a random IV attached to the ciphertext
- **Padding Schemes**:
  - PKCS#7
  - ISO/IEC 7816-4
  - ANSI X.923
  - ZeroPadding (Not recommended for general use)
- **Architecture**:
  - Modular design with `core.dll` and `api.dll`.
  - CLI tool (`main.exe`) loads the API library dynamically at runtime.

## Prerequisites

- **Compiler**: Microsoft Visual C++ (MSVC) `cl.exe`.
- **Build Tool**: `make` (e.g., GNU Make for Windows) or compatible tool that allows running the provided `makefile`.
- **OS**: Windows (due to `windows.h`, `LoadLibrary`, and MSVC usage).

## Build Instructions

1. Open a terminal (e.g., Developer Command Prompt for VS).
2. Navigate to the project root directory.
3. Run `make` to build the project:

```sh
make
```

This will create a `build/` directory containing:
- `main.exe`: The CLI executable.
- `api.dll`: The high-level API library.
- `core.dll`: The core encryption library.
- Intermediate object files and libraries.

To clean the build artifacts:

```sh
make clean
```

## Usage

1. Run the `main.exe` executable from the `build` directory.
   *Note: Ensure `api.dll` and `core.dll` are in the same directory as `main.exe` or in the system PATH.*

```sh
cd build
main.exe
```

2. Follow the on-screen prompts to perform encryption or decryption:

   - **Function**: Choose between Encrypt (1) or Decrypt (2).
   - **Mode**: Choose AES256-ECB (1) or AES256-CBC (2).
   - **Padding**: Select a padding mode (e.g., PKCS#7).
   - **Files**:
     - `Input file name`: Path to the file you want to process.
     - `Output file name`: Path where the result will be saved.
     - `Key file name`: Path to a file containing the 32-byte (256-bit) key.

### Example

```text
-- Choose AES256 function --
 1. encrypt
 2. decrypt
CHOOSE: 1
-- Choose AES256 encrypt/decrypt mode --
 1. AES256-ECB
 2. AES256-CBC (random IV, attatched to ciphertext)
CHOOSE: 2
-- Choose AES256 Padding mode --
 1. PKCS#7
 2. ISO-IEC 7816-4
 3. ANSI X.923
 4. ZeroPadding(DO NOT RECOMMEND)
CHOOSE: 1
Input file name(with extension) : plain.txt
Output file name(with extension): cipher.enc
Key file name (with extension)  : key.txt
```

## Project Structure

- `src/`: Source code (`.cpp`, `.def`).
- `include/`: Header files (`.hpp`).
- `build/`: Output directory for executables and libraries (created during build).
- `makefile`: Build configuration.
