# 🔍 Lexical Analyser — C Token Recognition and Classification

## 📖 Overview

The **Lexical Analyser** project is a modular C application that reads a C source file, scans its contents character by character, identifies lexemes, and classifies them into token categories.

The application recognizes the following token types:

1. **Keywords** such as `int`, `char`, `if`, `else`, and `return`.
2. **Identifiers** such as variable names and function names.
3. **Constants** such as integer and decimal numeric values.
4. **Character Constants** such as `'A'` and supported escaped character forms.
5. **String Literals** such as `"Emertxe Info"`.
6. **Operators** such as `+`, `-`, `==`, `++`, and `&&`.
7. **Special Characters** such as `{`, `}`, `(`, `)`, `;`, and `,`.
8. **Preprocessor Directives** such as `#include` and `#define`.
9. **Unknown Tokens** for lexemes that do not match the implemented categories.

The lexer skips whitespace and comments, reads identifiers and numeric lexemes, handles quoted character and string literals, and checks one-, two-, and three-character operators. The application displays each recognized token and its token type in a formatted report, along with the total number of tokens.

The source file used by the current implementation is `sample.c`, which is opened by `initializeLexer()`.

## 🎯 Why This Project?

This project provides practical experience with the first stage of a compiler: lexical analysis. It demonstrates how a source program can be broken into meaningful tokens before syntax analysis.

Key concepts practiced include:

- Modular programming in C
- Lexical analysis and tokenization
- Character-by-character file scanning
- Structures and enumerations
- Keyword and identifier recognition
- Operator and special-character recognition
- Numeric constant validation
- Character constant and string literal validation
- Preprocessor directive recognition
- Single-line and multi-line comment handling
- Lookahead and character pushback using `fgetc()` and `ungetc()`
- File handling using `fopen()` and `fclose()`
- Token-length and buffer-overflow handling
- Token categorization and formatted output

## 🛠️ Technologies Used

| Technology / Concept | Usage |
| -------------------- | ----- |
| **C** | Core programming language |
| **Lexical Analysis** | Scans source code and identifies individual lexemes |
| **File Handling** | Reads the source file using `fopen()`, `fgetc()`, and `fclose()` |
| **Character Handling** | Uses character-classification functions such as `isspace()`, `isdigit()`, and `isalpha()` |
| **Structures** | Stores a token's lexeme and token type in the `Token` structure |
| **Enumerations** | Defines token categories using `TokenType` |
| **String Handling** | Compares keywords and validates identifiers, constants, and literals |
| **Lookahead and Pushback** | Uses `fgetc()` and `ungetc()` to recognize multi-character lexemes and operators |
| **Modular Programming** | Separates lexer scanning, keyword checking, token utilities, and main control flow |
| **ANSI Escape Codes** | Displays colored terminal headings, token reports, and error messages |

The project uses standard C headers including `stdio.h`, `ctype.h`, and `string.h`.

## 🏗️ System Architecture

```text
                       +---------------------------+
                       |          main.c           |
                       | Initialize Lexer          |
                       | Read and Display Tokens   |
                       | Count Total Tokens        |
                       +-------------+-------------+
                                     |
                                     v
                       +---------------------------+
                       |          lexer.c          |
                       | initializeLexer()         |
                       | getNextToken()            |
                       | closeLexer()              |
                       +-------------+-------------+
                                     |
              +----------------------+----------------------+
              |                      |                      |
              v                      v                      v
      +---------------+      +----------------+     +----------------+
      |  keyword.c    |      | token_utils.c  |     |   token.h      |
      | isKeyword()   |      | isOperator()   |     | Token          |
      | Keyword List  |      | isIdentifier() |     | TokenType      |
      +-------+-------+      | isConstant()   |     | Max Token Size |
              |              | Literal Checks |     +----------------+
              |              | Categorization |
              |              +-------+--------+
              |                      |
              +----------------------+
                                     |
                                     v
                       +---------------------------+
                       |       Token Structure     |
                       |       lexeme[]            |
                       |       TokenType           |
                       +-------------+-------------+
                                     |
                                     v
                       +---------------------------+
                       |       Token Report        |
                       | TOKEN | TOKEN TYPE        |
                       | Total Token Count         |
                       +---------------------------+

             +----------------+       +----------------+
             |   lexer.h      |       | keyword.h      |
             | Lexer APIs     |       | Keyword API    |
             +----------------+       +----------------+

                       +---------------------------+
                       |       token_utils.h       |
                       | Validation and            |
                       | Categorization Prototypes |
                       +---------------------------+

                       +---------------------------+
                       |          sample.c         |
                       |      Input C Source       |
                       +---------------------------+
```

## 🔄 Program Flow

```mermaid
flowchart TD
    A([Program Start]) --> B[Display Lexical Analyser Title]
    B --> C[Initialize Lexer with sample.c]
    C --> D{Source File Opened?}
    D -->|No| E[Display File Opening Error]
    E --> F[Get Token Status and Display]
    F --> Z([Program Exit])
    D -->|Yes| G[Display Lexical Analysis Report Header]
    G --> H[Read Next Character]
    H --> I{End of File?}
    I -->|Yes| J[Stop Token Scanning]
    I -->|No| K[Skip Whitespace]
    K --> L{Comment?}
    L -->|Single-line| M[Skip Until Newline or EOF]
    M --> H
    L -->|Multi-line| N[Skip Until Closing Comment Delimiter]
    N --> H
    L -->|No| O[Build Next Lexeme]
    O --> P{Lexeme Category}
    P -->|Identifier or Keyword| Q[Read Alphanumeric and Underscore]
    P -->|Number| R[Read Numeric Characters and Decimal Points]
    P -->|Character Literal| S[Read Quoted Character Sequence]
    P -->|String Literal| T[Read Quoted String Sequence]
    P -->|Preprocessor| U[Read Directive Beginning with #]
    P -->|Operator| V[Check One, Two, or Three Character Operator]
    P -->|Other Character| W[Store Character as Lexeme]
    Q --> X[Categorize Token]
    R --> X
    S --> X
    T --> X
    U --> X
    V --> X
    W --> X
    X --> Y[Display Token and Token Type]
    Y --> AA[Increment Token Count]
    AA --> H
    J --> AB[Close Lexer File]
    AB --> AC[Display Total Token Count]
    AC --> Z
```

## 📂 Project Structure

```text
Lexical-Analyser/
│
├── README.md
├── main.c
├── lexer.c
├── lexer.h
├── keyword.c
├── keyword.h
├── token_utils.c
├── token_utils.h
├── token.h
├── sample.c
│
└── Sample_Outputs/
    ├── File_Opening_Error.png
    ├── Output_1.png
    ├── Output_2.png
    ├── Output_3.png
    └── Output_4.png
```

## 🔑 Key Functions

### 🔎 Lexer Initialization and Token Scanning

The lexer initialization and scanning functions are implemented in `lexer.c`.

**`initializeLexer(const char *filename)`**

1. Checks whether the filename is `NULL`.
2. Closes a previously opened source file, if present.
3. Opens the specified source file in read mode.
4. Returns `SUCCESS` when the file is opened, otherwise returns `FAILURE`.

**`getNextToken(void)`**

1. Checks whether the source file is initialized.
2. Reads characters from the file using `fgetc()`.
3. Skips whitespace characters.
4. Identifies the beginning of a lexeme.
5. Reads the complete lexeme according to its form: identifier, number, character literal, string literal, preprocessor directive, operator, or single character.
6. Uses `ungetc()` to return lookahead characters that belong to the next token.
7. Marks a token as `UNKNOWN` if its lexeme exceeds the token buffer capacity.
8. Calls `categorizeToken()` to determine the token type.
9. Returns the completed `Token` structure.

**`closeLexer(void)`**

Closes the currently opened source file and resets the file pointer to `NULL`.

### 🗝️ Keyword Recognition

Keyword recognition is implemented in `keyword.c`.

**`isKeyword(const char *str)`**

1. Checks whether the input string is `NULL`.
2. Iterates through the predefined keyword array.
3. Compares the input lexeme with each keyword using `strcmp()`.
4. Returns `SUCCESS` when a match is found; otherwise returns `FAILURE`.

The keyword list contains 32 entries, including data types, storage-class specifiers, control-flow keywords, and other keywords defined in the source.

### 🧩 Token Validation and Categorization

The token utility functions are implemented in `token_utils.c`.

| Function | Purpose |
| -------- | ------- |
| `isOperator()` | Checks whether a lexeme matches one of the supported operators |
| `isSpecialCharacter()` | Checks whether a character belongs to the predefined special-character list |
| `isIdentifier()` | Validates an identifier beginning with an alphabetic character or underscore, followed by letters, digits, or underscores |
| `isConstant()` | Validates an integer or decimal numeric lexeme with at least one digit and no more than one decimal point |
| `isCharacterConstant()` | Checks quoted character constants and the supported escape-character forms |
| `isStringLiteral()` | Checks double-quoted strings and validates supported escape sequences |
| `categorizeToken()` | Assigns the appropriate token type to a token |
| `getTokenTypeName()` | Returns the display name corresponding to a `TokenType` value |

The categorization function checks for preprocessor directives, keywords, identifiers, numeric constants, character constants, string literals, operators, and single-character special symbols. Lexemes that do not match these categories are marked as `UNKNOWN`.

### 🧱 Token Structure and Types

The token definitions are maintained in `token.h`.

The `Token` structure contains:

- `lexeme[MAX_TOKEN_SIZE]` — stores the token text.
- `type` — stores the corresponding token category.

The `TokenType` enumeration defines:

- `KEYWORD`
- `OPERATOR`
- `SPECIAL_CHARACTER`
- `CONSTANT`
- `CHARACTER_CONSTANT`
- `STRING_LITERAL`
- `IDENTIFIER`
- `UNKNOWN`
- `PREPROCESSOR`
- `END_OF_FILE`

The maximum token buffer size is defined by `MAX_TOKEN_SIZE` as 100.

### 🛡️ Validation and Error Handling

The implementation includes checks for:

1. A `NULL` filename during lexer initialization.
2. Failure to open the source file.
3. A `NULL` input string in keyword and token-validation functions.
4. Invalid identifier, numeric constant, character constant, and string literal formats.
5. Token lexemes that exceed the available token buffer size.
6. Unterminated block comments, which are returned as `UNKNOWN` tokens.

The lexer also uses `END_OF_FILE` to indicate that scanning has reached the end of the source file.

## 💾 File Handling

### 📥 Source File Reading

```text
        sample.c
            |
            v
Initialize Lexer
            |
            v
Open Source File in Read Mode
            |
            v
Read Characters Using fgetc()
            |
            v
Build and Categorize Tokens
            |
            v
Display Token and Token Type
            |
            v
Continue Until END_OF_FILE
            |
            v
Close Source File
```

The lexer reads the source file in text mode. It processes the input character by character and uses `ungetc()` to push back lookahead characters when they are not part of the current lexeme. Single-line and multi-line comments are skipped during scanning.

The current `main.c` implementation initializes the lexer with the fixed filename `sample.c`; it does not accept a source filename through command-line arguments.

## 🚀 How to Run

### 🔧 Compile

Compile all source files together from the project directory:

```bash
gcc main.c lexer.c keyword.c token_utils.c -o lexer
```

### ▶️ Run

Make sure `sample.c` is present in the same working directory as the executable, then run:

```bash
./lexer
```

The program reads `sample.c`, displays each recognized token with its token type, and prints the total token count.

### ❌ File Opening Error

If `sample.c` is missing or cannot be opened, the program displays a file-opening error.

```text
File opening failed!
```

To avoid this error, check that `sample.c` exists in the current working directory and that the program has permission to read it.

## 📚 Learnings & Outcomes

- Improved understanding of lexical analysis and the role of a lexer in a compiler.
- Practiced modular C programming by separating scanning, keyword recognition, and token utilities.
- Learned to scan source code character by character.
- Implemented token recognition for keywords, identifiers, constants, operators, and special characters.
- Practiced validating character constants and string literals, including supported escape sequences.
- Implemented recognition of preprocessor directives.
- Learned to skip single-line and multi-line comments during lexical scanning.
- Strengthened file handling using `fopen()`, `fgetc()`, `ungetc()`, and `fclose()`.
- Practiced structures and enumerations to represent tokens and token categories.
- Improved string handling, input validation, and token buffer management.
- Gained practical experience in building a modular lexical analyser in C.

## ⭐ Project Summary

> **Lexical Analyser** is a modular command-line C application that scans a C source file and classifies its lexemes into token categories such as keywords, identifiers, constants, operators, special characters, character constants, string literals, and preprocessor directives. It demonstrates character-by-character scanning, token validation, file handling, structures, enumerations, and modular programming.

## 👨‍💻 Author

**Naveenkumar Kammar**
