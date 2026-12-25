# API contract

`src/lwcrc.h` declares one function. The library allocates nothing, keeps no writable static state and has no initialization or teardown step. The only static object is a read-only 256-entry lookup table, so the function is re-entrant.

## lwcrc_crc32_update

```c
uint32_t lwcrc_crc32_update(uint32_t crc, const void *data, size_t length);
```

Updates a CRC-32/ISO-HDLC state with `length` bytes from `data` and returns the new raw state.

- `crc` is the running register state before this call. Pass `0xFFFFFFFFU` for the first call and the previous return value for later calls. Do not XOR the state before or after this function.
- `data` points to `length` readable bytes. It may be `NULL` when `length` is 0; the implementation does not dereference it in that case. For a nonzero length, `data` must be non-NULL and valid for all `length` bytes.
- `length` is a `size_t` byte count. A zero-length call returns `crc` unchanged.
- The return value is the updated raw state. There is no error status; the function cannot fail when the pointer and length satisfy the contract.

After the last chunk, the caller obtains the standard CRC-32 value with `crc ^ 0xFFFFFFFFU`. An empty message therefore produces `0x00000000U`.

## Algorithm

- CRC-32/ISO-HDLC, also known as CRC-32/ADCCP, PKZIP, PNG and zlib CRC.
- Width 32, normal polynomial `0x04C11DB7`, reflected polynomial `0xEDB88320`, initial value `0xFFFFFFFFU`, input and output reflected, final XOR `0xFFFFFFFFU`.
- Each byte is folded as `crc = table[(crc ^ byte) & 0xFFU] ^ (crc >> 8)`.
- Incremental updates are associative over the same initial state: splitting the input at any byte boundary and applying the final XOR once after the last call produces the same result as one call over the whole buffer.
- Processing is byte-oriented, so alignment and target endianness do not affect the result.

## Test vectors

With `crc` initialised to `0xFFFFFFFFU` and final XOR applied:

| Input | CRC-32 |
| --- | --- |
| empty | `0x00000000` |
| `123456789` | `0xCBF43926` |
| `IEND` | `0xAE426082` |
| `The quick brown fox jumps over the lazy dog` | `0x414FA339` |

## Contract details

- `data` and `length` are not validated; the caller owns buffer lifetime and bounds.
- There is no maximum message length beyond `size_t`. On a 32-bit target the callable range is 4,294,967,295 bytes per call.
- The function does not allocate, call an OS or HAL, use floating point, or modify global state. It is safe to call from tasks or interrupts as long as the input buffer is not being modified concurrently. Calls with independent state values need no lock; the table is read-only.
- Only CRC-32/ISO-HDLC is provided. Other widths, polynomials, initial values, reflection options, CRC-32C or a one-shot wrapper are not part of this release.
