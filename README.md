# lwcrc

CRC-32 update for embedded C99 targets, with no OS dependency, no HAL, no dynamic allocation and no writable static data.

The library exposes one incremental function, `lwcrc_crc32_update()`, implementing CRC-32/ISO-HDLC (the PNG and zlib CRC) with a 256-entry read-only table. The caller owns the running state: initialize it to `0xFFFFFFFFU`, feed chunks in order, and apply the final `^ 0xFFFFFFFFU`. The update function accepts raw register state and returns raw register state, so it composes with other CRC code without hidden initialization.

## Scope

Supported:

- CRC-32/ISO-HDLC (reflected polynomial `0xEDB88320`, initial value `0xFFFFFFFFU`, final XOR `0xFFFFFFFFU`).
- Incremental updates over arbitrary chunk boundaries; an empty update returns the input state unchanged.
- Inputs in any byte alignment, including embedded NUL bytes; endianness-independent.
- Re-entrant calls with no shared writable state.

Not supplied, by design:

- Other CRC widths, polynomials, reflection modes, initial values or final XOR values.
- A one-shot CRC helper or initial/final XOR wrapper; the caller applies those two constants around one or more updates.
- Input validation, locking or asynchronous cancellation. Passing a NULL `data` pointer with a nonzero `length` is outside the contract.

## Quick start

Compile `src/lwcrc.c` and add `src/` to the include path. No configuration header or port functions are required.

```c
#include "lwcrc.h"

uint32_t calculate_crc32(const void *data, size_t length)
{
    uint32_t crc = 0xFFFFFFFFU;

    crc = lwcrc_crc32_update(crc, data, length);
    return crc ^ 0xFFFFFFFFU;
}
```

For data already split across pieces, keep the raw state between calls and apply the final XOR once:

```c
uint32_t crc = 0xFFFFFFFFU;

crc = lwcrc_crc32_update(crc, header, header_len);
crc = lwcrc_crc32_update(crc, payload, payload_len);
crc ^= 0xFFFFFFFFU;
```

The full contract, test vectors and edge cases are in [doc/api.md](doc/api.md). `examples/lwcrc_demo.c` is a self-checking example covering standard vectors, incremental updates and zero-length calls.

## Integration

Add `src/` to the include path and compile `src/lwcrc.c`. The library includes only `<stdint.h>` and `<stddef.h>`; it has no configuration header, no callbacks and no platform code. The 256-entry table is `static const` and occupies 1,024 bytes of read-only data.

## Verification

`sh build.sh` compiles the library and the example with every warning enabled (`-Wconversion`, `-Wsign-conversion`, `-Wshadow`, `-Wundef`, `-Wwrite-strings`, `-Werror`). Override the compiler with `CC=...`.

Build and run the example on a host:

```sh
cc -std=c99 -I src src/lwcrc.c examples/lwcrc_demo.c -o lwcrc_demo && ./lwcrc_demo
```

## Layout

```text
src/        lwcrc.c, lwcrc.h
examples/   lwcrc_demo.c
doc/        api.md
build.sh    strict-warning compile check, no hardware involved
```

The standalone packaging starts at 0.1.0; see [CHANGELOG.md](CHANGELOG.md).

## License

BSD 3-Clause, see [LICENSE](LICENSE).
