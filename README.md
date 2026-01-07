# Lexical Analyzer in C

## 📌 Overview
This project is a simple lexical analyzer that:
- Identifies keywords, identifiers, constants, operators, and symbols
- Reports lexical errors with line numbers
- Supports colored output in terminal

## 🛠️ Compilation & Execution
```bash
gcc lexical.c -o lexical
./lexical input.c

SAMPLE INPUT:

int main() {
    if (a[2 > 1) {
        printf("Hello");
    }
}

SAMPLE OUTPUT:

ENTER THE FILE NAME: input.c

KEYWORD : int

IDENTIFIER : main
 
SYMBOL : (

SYMBOL : )

SYMBOL : {

KEYWORD : if

SYMBOL : (

IDENTIFIER : a

SYMBOL : [

NUMBER CONSTANT : 2

SYMBOL : >

NUMBER CONSTANT : 1

SYMBOL : )

ERROR at line 2: unclosed parenthesis

SYMBOL : {

KEYWORD : printf

SYMBOL : (

STRING LITERAL : "Hello"

SYMBOL : )

SYMBOL : ;

SYMBOL : }

SYMBOL : }


