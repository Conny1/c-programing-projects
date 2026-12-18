# C Programming Projects

A collection of small command-line programs I wrote while learning C properly. I have spent years building web and backend software in JavaScript and TypeScript, and I started these projects to understand what happens underneath: memory, pointers, files and data structures. It is also my first step toward embedded systems.

Each project lives in its own folder and builds on skills from the one before it.

## Projects

| Project | What it is | What it practices |
|---|---|---|
| [`kv-storage`](./kv-storage) | A persistent key-value store with `set`, `get`, `del` and `list`. Data survives between runs. | Hash tables with chaining, resizing, multi-file programs, headers, Makefiles, binary file I/O |

| Project | What it is | What it practices |
|---|---|---|
| `calc` | A calculator that parses expressions with brackets, operator precedence and variables into a tree, then evaluates it. | Tokenizing, recursive parsing, expression trees, freeing a tree safely |

### In progress


More projects will be added to this repo as I build them.

## Building a project

Each project has its own folder and instructions in its README. In general:

```
cd <project-folder>
make
```

For a project that is a single `.c` file, compile it directly:

```
gcc -Wall -Wextra -g -o <name> <name>.c
```

You need `gcc` (or `clang`) and `make`. Everything is plain standard C and runs on Linux, macOS and Windows with WSL.

## How I check my code

I compile with warnings turned on, and I run programs with the address sanitizer to catch memory errors:

```
gcc -Wall -Wextra -g -fsanitize=address,undefined -o <name> <files>.c
```

It reports leaks, out-of-bounds reads and writes, and use after free. Memory bugs are the thing C makes easy, so this is the check I trust most.

## What I have learned so far

- Always track the length of an array next to the array, instead of guessing where it ends
- Every allocation needs an owner, and the owner is responsible for freeing it
- Check the return value of `malloc`, `fopen`, `fread` and `scanf`
- Split a program into files with a clear job each, and keep helper functions private with `static`

## About

I am Joel Conrad, a full-stack developer in Nairobi, Kenya, working under the Darnoc brand. You can find more of my work at [darnoc.co.ke](https://darnoc.co.ke).