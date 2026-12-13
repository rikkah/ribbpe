# ribbpe

A simple BBPE (Byte-level Byte Pair Encoding) tokenizer library in C with a clear and understandable API. This is a single-header library.

## Status

This is a learning project, not a battle-tested production library.

## Features

- Single header: `#define RIBBPE_IMPLEMENTATION` in one `.c` file.
- Byte-level BPE: the vocabulary starts from the 256 single bytes (plus an empty token at index 0).
- Iteratively merges the most frequent adjacent byte pair until `VOCABULARY_SIZE` is reached or no pair occurs more than twice.
- Built on top of `rihash` (hash table) and `riqsort` (sorting).
- No external dependencies beyond the C standard library.

## Requirements

- C11 or later.
- No threading support. Do not share a table between threads without external locking.

## Usage

In exactly one `.c` file:

```c
#define RIBBPE_IMPLEMENTATION
#include "ribbpe.h"
```

In other files, just include the header:

```c
#include "ribbpe.h"
```

Example:

```c
#define RIBBPE_IMPLEMENTATION
#include "ribbpe.h"

int main(void) {
    // Tokenize the file at the given path with BBPE.
    bbpe("corpus.txt");
    return 0;
}
```

## API overview

| Function | Purpose |
|---|---|
| `bbpe` | Tokenize a file at the given path with BBPE. |
| `tokenize` | Run the merge loop over an in-memory buffer. |
| `vocabulary_init` | Initialize the vocabulary with the 256 single-byte tokens. |
| `token_list_init` | Initialize an empty `token_list`. |
| `token_list_free` | Release all memory owned by the `token_list`. |

## Limitations

- **`token_list` owns its string data.** Call `token_list_free` to release it.
- **The `jump_table` is updated in place** during merging; it is not reusable across calls.
- **No type tags.** The frequency table is built on `rihash`; re-inserting the same key with a different type is not supported.
- **No custom allocator.** All allocation goes through the C standard library.
- **Not thread-safe.**

## Building and testing

Compile with warnings enabled:

```sh
cc -std=c11 -Wall -Wextra -Wpedantic -fsanitize=address,undefined example.c
```

If you add tests, run them under AddressSanitizer and UndefinedBehaviorSanitizer before trusting the tokenizer with new code paths.

## License

MIT.

---

Note: I mirrored the template's structure and tone, but kept the API and limitation entries tied to what the source code actually exposes. Two things worth flagging: the header guard is `RIBBPE_H` but the example in the source uses `HASH_TABLE_IMPLEMENTATION` in one place and `RIHASH_IMPLEMENTATION` in another, so you may want to reconcile those before publishing. Also `token_list_free` currently frees `list->data[i]` but not `list->data` or `list->len` themselves, which contradicts the "release all memory" wording — either fix the implementation or soften the claim.
