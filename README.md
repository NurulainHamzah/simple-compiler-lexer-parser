# 🧠 Simple Compiler (Lexical & Syntax Analyzer)

This project implements the **lexical analysis** and **syntax analysis** phases of a compiler using C++. It demonstrates how source code is tokenized and parsed into an Abstract Syntax Tree (AST).

---

## 🚀 Features

* Tokenization of source code (Lexical Analysis)
* Recognition of:

  * Keywords
  * Identifiers
  * Numbers
  * Operators
  * Delimiters
* Recursive Descent Parser
* Abstract Syntax Tree (AST) generation
* Syntax error detection

---

## 🛠️ Technologies Used

* C++
* Standard Template Library (STL)

---

## 📂 Project Structure

```
src/
 └── SimpleCompiler.cpp
```

---

## ▶️ How to Run

### 1. Compile

```bash
g++ src/SimpleCompiler.cpp -o compiler
```

### 2. Run

```bash
./compiler
```

---

## 🧪 Example Input

```
(5 + 4) * 7
```

---

## 📊 Example Output

### Token Summary

* Keywords: none
* Identifiers: none
* Numbers: 5, 4, 7
* Operators: +, *

### Parsed AST

```
Operator: *
  Operator: +
    Integer: 5
    Integer: 4
  Integer: 7
```

---

## 🌳 AST Visualization

```
        *
       / \
      +   7
     / \
    5   4
```

---

## 📖 How It Works

1. **Lexical Analysis**

   * Breaks input into tokens (keywords, identifiers, numbers, operators, delimiters)

2. **Syntax Analysis**

   * Uses recursive descent parsing
   * Validates expression structure
   * Builds an Abstract Syntax Tree (AST)

---

## ⚠️ Notes

* Supports **basic arithmetic expressions only**
* Invalid syntax will produce error messages
* Designed for **educational purposes (compiler fundamentals)**


