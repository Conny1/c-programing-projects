# kv

A small persistent key-value store for the command line, written in C. Set a key, close the terminal, come back later, and it's still there.

```
$ ./kv set city Nairobi
$ ./kv set name "Joel Conrad"
$ ./kv get city
Nairobi
$ ./kv list
city = Nairobi
name = Joel Conrad
$ ./kv del city
```

## Commands

| Command | What it does |
|---|---|
| `./kv set <key> <value>` | Store a value, or replace it if the key already exists |
| `./kv get <key>` | Print the value for a key |
| `./kv del <key>` | Delete a key |
| `./kv list` | Print every key and value |

Wrap values with spaces in quotes: `./kv set name "Joel Conrad"`.

## Build

Requires `gcc` and `make`.

```
make
./kv set hello world
```

`make clean` removes the build output.

## How it works

**Hash table with chaining.** Keys are hashed with the djb2 algorithm and placed into buckets. Each bucket is a linked list, so two keys that land in the same bucket sit side by side in a chain.

**Automatic resizing.** The table starts with 16 buckets. When it is more than 75% full, the bucket array doubles and the existing nodes are relinked into the new array, with no copying of keys or values.

**Saved to disk.** After every `set` and `del`, the table is written to `data.kv` in the current directory, and it is loaded again on the next run. The file is binary:

```
[4 bytes: magic "KVDB"] [entry count]
then, for each entry:
[key length] [key bytes] [value length] [value bytes]
```

On load, the magic number is checked and every read is verified, so a truncated or wrong file is rejected with an error message instead of crashing the program.

## Project layout

```
main.c      command-line handling
table.c/h   hash table implementation
storage.c/h saving and loading the data file
Makefile
```

## What I practiced

- Owning and freeing heap memory: every key and value is its own allocation
- Pointers to pointers, for removing a node from a linked list
- Splitting a C program across several files with headers and include guards
- Binary file I/O with `fwrite` and `fread`, and validating what you read back
- Writing a Makefile with proper dependencies

## Known limitations

- No `stats` command yet
- The data file is always `data.kv` in the current directory, with no option to choose another
- Sizes are written to the file as the machine's native `size_t`, so a data file is not portable between machines with different architectures
- One process at a time: there is no file locking
- Keys and values are strings only
