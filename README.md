# Lexical-Analyzer
A command-line lexical analyzer in C that reads a .c file, breaks it into tokens (keywords, identifiers, constants, operators, symbols), and reports lexical errors and unmatched brackets with line numbers.

## Features

- Accepts only `.c` files and validates the filename and file access
- Removes comments (`//` and `/* */`) and extra spaces while keeping line numbers correct
- Identifies preprocessor directives, keywords, identifiers, arrays, constants, strings, operators and special symbols
- Handles decimal and float constants with suffixes (`U`, `L`, `F`) and exponents (`12.5e2`)
- Recognizes multi-character operators such as `++`, `<<=` and `->`
- Detects lexical errors and unbalanced brackets
- Colour-coded terminal output (green for tokens, red for errors)

## Project Structure

```
Lexical Analyzer/
├── main.c      # Input validation, file loading, comment and space removal
├── lexical.c   # Token recognition, error detection, bracket matching
├── lexical.h   # Structures, macros and function declarations
└── test.c      # Sample input with valid code and intentional errors
```

## How It Works

1. `main.c` checks the command-line argument and confirms the file ends with `.c`.
2. The file is read into memory, and comments and extra whitespace are removed.
3. `tokenize()` scans the text character by character and classifies each token.
4. Opening brackets are pushed on a stack and matched against closing ones.
5. Any unclosed bracket left at the end is reported as an error.

## Build and Run

```bash
gcc main.c lexical.c -o a.out
./a.out test.c
```

## Sample Output

```
LINE NO     TOKEN TYPE            LEXEME
--------------------------------------------------
1           PREPROCESSOR          #include <stdio.h>
9           KEYWORD               int
9           IDENTIFIER            main
10          IDENTIFIER            attempts
10          OPERATOR              =
10          DECIMAL CONSTANT      0
13          FLOAT CONSTANT        12.5e2
14          CHARACTER CONSTANT    '\x41'
18          ARRAY                 matrix[2][2]

Error [Line 32]: Lexical error - Invalid Identifier '4th_item'
Error [Line 33]: Lexical error - Invalid float literal '3.2.1'
Error [Line 34]: Lexical error - Multi-character constant ''XYZ''
Error [Line 35]: Lexical error - Unterminated string literal
Error [Line 36]: Lexical error - Unrecognized symbol '@'
```

## Errors Detected

| Error | Example |
|-------|---------|
| Identifier starting with a digit | `int 4th_item;` |
| Malformed float | `3.2.1` |
| Multi-character constant | `'XYZ'` |
| Unterminated string | `"hello` |
| Unrecognized symbol | `@` |
| Invalid `#include` | `#include <stdio.h` |
| Unmatched or missing bracket | `(`, `)`, `{`, `}`, `[`, `]` |

## Limitations

- Recognizes only the 32 C89 keywords
- Hexadecimal and octal literals are not handled specially
- Only `.c` files are accepted as input
