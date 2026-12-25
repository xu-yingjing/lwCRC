# Changelog

## 0.1.0

Initial standalone packaging of the in-tree CRC-32 update helper.

- `lwcrc_crc32_update()` keeps the raw-state contract: the caller initializes the running CRC to `0xFFFFFFFFU`, feeds chunks in order and applies the final `^ 0xFFFFFFFFU`.
- CRC-32/ISO-HDLC with a 256-entry read-only table; no dynamic allocation, no writable static data and no OS or HAL dependency.
- Re-entrant and thread-safe for independent state values because the only static data is the read-only table.
- New for the standalone release: `README.md`, `LICENSE`, `doc/api.md`, `examples/lwcrc_demo.c` and `build.sh`. The two files under `src/` are unchanged.
- Known gaps, by design: only CRC-32/ISO-HDLC; no other CRC widths or polynomials, no one-shot wrapper or initial/final XOR helper, and no input validation beyond the caller contract.
