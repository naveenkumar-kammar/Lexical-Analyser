# 🔍 Lexical Analyser — C Token Identification and Classification

## 📖 Overview

The **Lexical Analyser** project is a command-line based C application that reads a C source file, identifies individual tokens, classifies them into token categories, and displays a lexical analysis report.

The application accepts a C source filename through command-line arguments and scans the file character by character. It recognizes supported C keywords, identifiers, operators, integer constants, floating-point constants, character constants, string literals, special characters, and preprocessor directives. Tokens that do not match the supported categories are classified as **UNKNOWN**.

After scanning the source file, the program displays each token with its type, the total number of tokens processed, and a summary containing the count of each token category.

## 🎯 Why This Project?

This project provides practical experience in understanding how a lexical analyser reads source code and separates it into meaningful tokens. It demonstrates the initial stage of compiler design, where source characters are grouped and classified before further processing.

Key concepts practiced include:

- Command-line argument handling using `argc` and `argv`
- Modular programming in C
- File handling using `fopen()`, `fgetc()`, `ungetc()`, and `fclose()`
- Character-by-character input scanning
- Token and lexeme identification
- Keyword and identifier recognition
- Integer and floating-point constant validation
- Character constant and string literal validation
- Operator and special-character recognition
- Preprocessor directive identification
- Single-line and multi-line comment handling
- Lookahead and character pushback
- Token buffer and overflow handling
- Structures and enumerations
- Input validation and error handling
- Terminal formatting using ANSI escape codes

## 🛠️ Technologies Used

| Technology / Concept | Usage |
| -------------------- | ----- |
| **C** | Core programming language |
| **Command-Line Arguments** | Accepts the C source filename to be analysed |
| **File Handling** | Reads the source file using `fopen()`, `fgetc()`, `ungetc()`, and `fclose()` |
| **Lexical Analysis** | Scans source code and identifies individual tokens |
| **Tokenization** | Groups input characters into lexemes |
| **Structures** | Stores each token's lexeme and token category |
| **Enumerations** | Defines the available token types |
| **String Handling** | Compares and validates keywords, identifiers, and literals |
| **Character Handling** | Uses character classification functions such as `isalpha()`, `isdigit()`, and `isspace()` |
| **Lookahead and Pushback** | Uses `fgetc()` and `ungetc()` to inspect and return characters during scanning |
| **ANSI Escape Codes** | Displays colored terminal messages and reports |
| **Modular Programming** | Separates token scanning, keyword lookup, token validation, and main control flow |

The project uses standard C headers including `stdio.h`, `ctype.h`, and `string.h`.

## 🏗️ System Architecture

```text
                         +---------------------------+
                         |           main.c          |
                         | Command-Line Arguments    |
                         | File Initialization       |
                         | Token Processing          |
                         | Token Counts and Report   |
                         +-------------+-------------+
                                       |
                                       v
                         +---------------------------+
                         |          lexer.c          |
                         | Source File Scanning      |
                         | Character-by-Character    |
                         | Token / Lexeme Extraction |
                         +-------------+-------------+
                                       |
                         +-------------+-------------+
                         |                           |
                         v                           v
                +----------------+          +------------------+
                | token_utils.c  |          |   keyword.c      |
                | Token Checking |          | Keyword Lookup   |
                | Classification |          | Supported Words  |
                | Validation     |          +------------------+
                +--------+-------+
                         |
             +-----------+------------+
             |           |            |
             v           v            v
       +-----------+ +-----------+ +----------------+
       | token.h   | | lexer.h   | | token_utils.h  |
       | Token     | | Lexer     | | Utility        |
       | Structure | | Functions | | Prototypes     |
       | TokenType | |           | |                |
       +-----------+ +-----------+ +----------------+
                                       |
                                       v
                           +-----------------------+
                           | Token Classification  |
                           +-----------+-----------+
                                       |
                                       v
                           +-----------------------+
                           | Lexical Analysis      |
                           | Report and Summary    |
                           +-----------------------+

                    Input: C Source File (.c)
                    Output: Token / Token Type / Counts
```

## 🔄 Program Flow

```mermaid
flowchart TD
    A([Program Start]) --> B[Display Lexical Analyser Title]
    B --> C{Exactly One Filename Argument?}
    C -->|No| D[Display Command-Line Usage Error]
    D --> Z([Program Exit])
    C -->|Yes| E[Initialize Lexer and Open Source File]
    E --> F{File Opened Successfully?}
    F -->|No| G[Display File Opening Error]
    G --> Z
    F -->|Yes| H[Display Lexical Analysis Report Heading]
    H --> I[Read Next Character from Source File]
    I --> J[Skip Whitespace]
    J --> K{End of File?}
    K -->|Yes| L[Close Source File]
    K -->|No| M[Identify Token Beginning]
    M --> N[Scan Identifier, Number, Literal, Directive, Operator or Special Character]
    N --> O[Classify Token]
    O --> P[Display Lexeme and Token Type]
    P --> Q[Update Token Category Counter]
    Q --> I
    L --> R[Display Total Token Count]
    R --> S[Display Analysis Summary]
    S --> Z
```

## 📂 Project Structure

```text
Lexical-Analyser_Naveenkumar-Kammar/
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
    ├── Cmd_Line_Argument_Error.png
    ├── File_Opening_Error(2).png
    ├── Sample_Output1.png
    └── Sample_Output2.png
```

## 🔑 Key Functions

### 🔍 Lexer Initialization

The lexer is initialized using the source filename:

```c
initializeLexer(const char *filename);
```

The initialization process:

1. Checks whether the filename is `NULL`.
2. Closes a previously opened source file, if one exists.
3. Opens the supplied source file in read mode using `fopen()`.
4. Returns `SUCCESS` if the file is opened successfully; otherwise, returns `FAILURE`.

### 🧩 Token Extraction

The `getNextToken()` function scans the source file and returns the next token.

The token extraction process:

1. Reads characters from the source file using `fgetc()`.
2. Skips whitespace characters.
3. Checks for the end of the file.
4. Identifies the beginning of a token.
5. Reads the remaining characters belonging to that token.
6. Uses lookahead and `ungetc()` where required to return delimiter characters to the input stream.
7. Checks whether the token exceeds the maximum token buffer size.
8. Calls `categorizeToken()` to determine the token category.
9. Returns the completed token to the main function.

The lexer handles identifiers, numeric constants, character constants, string literals, preprocessor directives, comments, operators, and special characters.

### 🔑 Keyword Identification

The `isKeyword()` function compares a lexeme against the supported keyword list.

The keyword identification process:

1. Checks whether the input string is `NULL`.
2. Determines the number of supported keywords.
3. Compares the input string with each keyword using `strcmp()`.
4. Returns `SUCCESS` when a match is found; otherwise, returns `FAILURE`.

### 🛠️ Token Validation and Classification

The `token_utils.c` module contains functions that validate and classify extracted lexemes.

| Function | Purpose |
| -------- | ------- |
| `isOperator()` | Checks whether a lexeme matches a supported operator |
| `isSpecialCharacter()` | Checks for supported special characters such as parentheses, braces, brackets, comma, semicolon, colon, and dot |
| `isIdentifier()` | Validates identifier naming rules |
| `isConstant()` | Checks whether a lexeme is a valid integer or floating-point constant |
| `isFloatingConstant()` | Validates floating-point constant format |
| `isCharacterConstant()` | Validates a character constant with one ordinary character or a supported escape sequence |
| `isStringLiteral()` | Validates a string literal and its supported escape sequences |
| `isPreprocessor()` | Checks whether a lexeme matches a supported preprocessor directive |
| `categorizeToken()` | Assigns the appropriate token category |
| `getTokenTypeName()` | Returns the display name corresponding to a token category |

The integer constant validation supports decimal, octal, and hexadecimal forms, along with the suffix patterns implemented in the source. Floating-point validation handles decimal points, exponents, and supported floating suffixes.

### 📝 Token Categories

The application defines the following token categories:

| Token Type | Description |
| ---------- | ----------- |
| **KEYWORD** | A word matching an entry in the supported C keyword list |
| **IDENTIFIER** | A valid identifier beginning with an alphabetic character or underscore |
| **OPERATOR** | A supported arithmetic, relational, logical, bitwise, assignment, or other listed operator |
| **INTEGER_CONSTANT** | A supported decimal, octal, or hexadecimal integer constant |
| **FLOATING_CONSTANT** | A supported floating-point constant |
| **CHARACTER_CONSTANT** | A valid character constant |
| **STRING_LITERAL** | A valid string literal |
| **SPECIAL_CHARACTER** | A supported delimiter or punctuation character |
| **PREPROCESSOR** | A supported preprocessor directive |
| **UNKNOWN** | A lexeme that does not match the supported token categories |
| **END_OF_FILE** | Indicates that the end of the source file has been reached |

### 🛡️ Validation and Error Handling

The application checks:

1. That exactly one source filename is supplied through the command line.
2. That the source file can be opened successfully.
3. That token scanning does not write beyond the configured token buffer.
4. That identifiers, numeric constants, character constants, and string literals follow the validation rules implemented in the project.
5. That extracted lexemes are classified into the supported token categories or marked as `UNKNOWN`.

The lexer also skips whitespace and comments while scanning. If a token exceeds the token buffer limit, it is returned with the `UNKNOWN` category.

## 💾 File Handling and Token Processing

### 📥 Source File Reading

```text
        C Source File
              |
              v
       Open File in Read Mode
              |
              v
       Read Character by Character
              |
              v
         Skip Whitespace
              |
              v
        Identify Token Start
              |
              v
         Extract Lexeme
              |
              v
       Classify Extracted Token
```

### 📤 Token Report Generation

```text
       Extracted Token
              |
              v
       Determine Token Type
              |
              v
       Display Lexeme and Type
              |
              v
       Update Category Counter
              |
              v
       Process Next Token
              |
              v
       End of Source File
              |
              v
       Display Total and Summary
```

The lexer reads the source file in text mode. It uses `fgetc()` to read individual characters and `ungetc()` to return lookahead characters when they do not belong to the current token. The source file is closed using `fclose()` after token processing is complete.

## 🚀 How to Run

### 🔧 Compile

Compile all source files together from the project directory:

```bash
gcc main.c lexer.c keyword.c token_utils.c -o lexer
```

The command generates an executable named `lexer`.

### ▶️ Run

Run the lexical analyser by supplying a C source filename:

```bash
./lexer sample.c
```

The program displays the lexical analysis report, including each token, its category, the total number of tokens, and the analysis summary.

### ❌ Invalid Usage Examples

**No filename supplied**

```bash
./lexer
```

**More than one filename supplied**

```bash
./lexer sample.c test.c
```

**File does not exist or cannot be opened**

```bash
./lexer missing.c
```

Provide exactly one source filename as a command-line argument. The input file must be accessible from the current working directory or supplied with a valid path.

## 📚 Learnings & Outcomes

- Improved understanding of command-line arguments using `argc` and `argv`.
- Practiced modular C programming by separating lexer, keyword lookup, token utilities, and main control flow.
- Learned how a lexical analyser scans source code character by character.
- Implemented token extraction and lexeme classification.
- Practiced keyword and identifier recognition.
- Implemented validation for integer and floating-point constants.
- Practiced character constant and string literal validation, including supported escape sequences.
- Implemented operator, special-character, and preprocessor directive recognition.
- Learned how to skip single-line and multi-line comments during lexical scanning.
- Strengthened file handling using `fopen()`, `fgetc()`, `ungetc()`, and `fclose()`.
- Practiced lookahead and pushback while scanning multi-character tokens.
- Used structures and enumerations to store and classify tokens.
- Implemented token counting and generated a lexical analysis summary.
- Improved input validation, buffer handling, and error reporting.
- Gained practical experience with the lexical analysis stage of compiler design.

## ⭐ Project Summary

> **Lexical Analyser** is a command-line C application that reads a C source file, extracts lexemes, classifies them into supported token categories, and generates a lexical analysis report with token counts. It demonstrates character-by-character scanning, tokenization, keyword and identifier recognition, constant and literal validation, operator recognition, preprocessor handling, file processing, and modular programming.

## 👨‍💻 Author

**Naveenkumar Kammar**
