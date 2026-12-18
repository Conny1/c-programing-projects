# calc

A command-line calculator written in C. Type a math expression and it prints the answer. Underneath, it turns the expression into a tree and works out the result from the tree.

```
$ ./calc
Expression >> 2 + 3 * 4
Total:> 14.00
Expression >> (2 + 3) * 4
Total:> 20.00
Expression >> 10 - 4 - 3
Total:> 3.00
Expression >> -5 + 10 / 4
Total:> -2.50
```

The program also prints a little debug output after each line: your input and the number of tokens left after conversion.

## What it supports

- Whole and decimal numbers, such as `42` and `3.5`
- Addition `+`, subtraction `-`, multiplication `*` and division `/`
- The usual order of operations: `*` and `/` before `+` and `-`
- Operators of the same level work left to right, so `10 - 4 - 3` is 3 and `100 / 10 / 5` is 2
- Brackets, nested as deep as you like: `((1 + 2) * (3 + 4))` is 21
- Spaces anywhere in the expression
- A minus sign at the start of an expression or bracket: `-5`, `-(2 + 3)`

## Build and run

Requires `gcc` and `make`. The program uses `getline`, so it builds on Linux, macOS and Windows with WSL.

```
make
./calc
```

Press Ctrl+C to quit. `make clean` removes the build output.

## How it works

Each line goes through four steps.

**1. Tokenize.** The text is split into pieces called tokens: numbers, operators and brackets. `12 + 3` becomes `12`, `+`, `3`. A token is a struct with a type (an enum), a number value and a name character.

**2. Reorder for operator priority.** The tokens are rearranged from the normal order into postfix order, where each operator comes after the numbers it works on, using the shunting-yard algorithm. A stack holds operators until it is safe to place them. For example, `2 + 3 * 4` becomes `2 3 4 * +`. Brackets and operator priority are both handled in this step.

**3. Build the tree.** The postfix tokens are read one at a time with a stack of nodes. A number is pushed. An operator takes the top two nodes as its children and is pushed back. This leaves one tree:

```
    +
   / \
  2   *
     / \
    3   4
```

**4. Calculate and free.** A recursive function works out the answer: a number node returns its value, and an operator node works out its left and right sides and combines them. After each line, the whole tree is freed, children first.

## Project layout

```
main.c     the input loop
tree.c     tokenizer, postfix conversion, tree building, calculation, freeing
tree.h     the Token and Node structs and function declarations
Makefile
```

## What I practiced

- Structs and enums, and pointers to structs
- Allocating and freeing a tree with `malloc` and `free`
- Recursion: calculating and freeing a tree
- Turning text into tokens with `isdigit`, `isalpha`, `isspace` and `strtod`
- Splitting a C program across files with headers and a Makefile

## Known limitations

- No error handling yet. Invalid input such as a missing bracket, `2 +` or an unknown character can give a wrong answer or undefined behavior.
- Division by zero gives 0 instead of an error.
- Variables (`x = 7`) are not implemented.
- A minus sign only works at the start of an expression or bracket. `2 * -3` gives the wrong answer.
- A decimal must start with a digit: `0.5` works, `.5` does not.
- Lines are limited to 256 tokens, and the limit is not checked.
- Results are printed with two decimal places.
- The postfix conversion and tree-building functions were written with help from AI after I got stuck, and I worked through how they behave afterwards.