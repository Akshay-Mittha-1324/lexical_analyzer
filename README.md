# 🔍 Command Line Lexical Analyzer

A fast, lightweight, and interactive Lexical Analyzer (Scanner) built entirely in C. This tool reads source code, breaks it down into meaningful lexemes, and classifies them into specific token categories. It features a beautifully formatted, table-driven command line interface for clear and structured token visualization.

## ✨ Features

- **Token Classification**: Accurately categorizes input strings into:
  - `KEYWORD` (Standard C keywords)
  - `IDENTIFIER` (Variables, Function names)
  - `NUMBER` (Integer values)
  - `OPERATOR` (`+`, `-`, `*`, `/`, `=`, `==`, etc.)
  - `PUNCTUATION` (`;`, `,`, `(`, `)`, `{`, `}`)
  - `STRING` (String literals enclosed in `""`)
  - `UNKNOWN` (Unrecognized symbols)
- **Formatted UI Output**: Renders tokens dynamically in a clean ASCII table.
- **Robust Error Handling**: Automatically skips redundant whitespaces and gracefully alerts the user if files are missing.
- **Summary Statistics**: Displays the total count of tokens generated upon completion.

## 🚀 Getting Started

### Prerequisites
You need a standard C compiler such as `gcc` installed on your machine.

### Compilation
Open your terminal and compile the project using `gcc`:

```bash
gcc main.c lexer.c -o lexer
```

### Usage
Run the generated executable and pass the target source code file as an argument:

#### Linux / macOS
```bash
./lexer <filename.c>
```

#### Windows
```cmd
.\lexer.exe <filename.c>
```

### Example
Suppose you have a file `input.txt` containing valid C syntax. Running the analyzer will display a table similar to this:

```text
  ╔═════════════════════════════════════════════════╗
  ║           🔍 LEXICAL ANALYZER 🔍                ║
  ╠═════════════════════════════════════════════════╣
  ║   File : input.txt                              ║
  ╚═════════════════════════════════════════════════╝

  ┌──────────────────────┬──────────────────────────┐
  │      TOKEN TYPE      │       TOKEN VALUE        │
  ├──────────────────────┼──────────────────────────┤
  │ KEYWORD              │ int                      │
  │ IDENTIFIER           │ main                     │
  │ PUNCTUATION          │ (                        │
  │ PUNCTUATION          │ )                        │
  │ PUNCTUATION          │ {                        │
  │ KEYWORD              │ return                   │
  │ NUMBER               │ 0                        │
  │ PUNCTUATION          │ ;                        │
  │ PUNCTUATION          │ }                        │
  │ EOF                  │ EOF                      │
  └──────────────────────┴──────────────────────────┘

  ╔═════════════════════════════════════════════════╗
  ║   Tokens Generated : 10                         ║
  ╚═════════════════════════════════════════════════╝
```

## 📂 Project Structure

- `main.c` - Entry point and UI logic.
- `lexer.h` - Lexer blueprints, data structures, and Token enums.
- `lexer.c` - Core string scanning and token identification logic.

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

---
**Author:** Akshay Mittha  
**Date:** June 2026
