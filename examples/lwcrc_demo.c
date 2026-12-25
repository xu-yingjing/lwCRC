#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "lwcrc.h"

#define CRC32_INIT   (0xFFFFFFFFU)
#define CRC32_XOROUT (0xFFFFFFFFU)

typedef struct {
    const char *text;
    uint32_t want;
} vector_t;

static const vector_t vectors[] = {
    { "", 0x00000000U },
    { "123456789", 0xCBF43926U },
    { "IEND", 0xAE426082U },
    { "The quick brown fox jumps over the lazy dog", 0x414FA339U },
};

static uint32_t calculate_crc32(const void *data, size_t length)
{
    uint32_t crc;

    crc = lwcrc_crc32_update(CRC32_INIT, data, length);
    return crc ^ CRC32_XOROUT;
}

static int check_vector(const vector_t *vector)
{
    uint32_t got;
    size_t length;

    length = strlen(vector->text);
    got = calculate_crc32(vector->text, length);

    if (got != vector->want) {
        printf("FAIL \"%s\" got %08lX, want %08lX\n",
               vector->text,
               (unsigned long)got,
               (unsigned long)vector->want);
        return 1;
    }

    printf("ok   \"%s\" -> %08lX\n", vector->text, (unsigned long)got);
    return 0;
}

static int check_incremental(void)
{
    static const char text[] = "123456789";
    uint32_t crc;
    uint32_t split_crc;
    uint32_t empty_state;
    size_t i;

    crc = CRC32_INIT;
    for (i = 0U; i < (sizeof(text) - 1U); i++) {
        crc = lwcrc_crc32_update(crc, &text[i], 1U);
    }
    crc ^= CRC32_XOROUT;

    split_crc = CRC32_INIT;
    split_crc = lwcrc_crc32_update(split_crc, text, 4U);
    split_crc = lwcrc_crc32_update(split_crc, text + 4U, 5U);
    split_crc ^= CRC32_XOROUT;

    if ((crc != 0xCBF43926U) || (split_crc != 0xCBF43926U)) {
        printf("FAIL incremental got %08lX and %08lX, want CBF43926\n",
               (unsigned long)crc,
               (unsigned long)split_crc);
        return 1;
    }

    empty_state = 0x12345678U;
    if ((lwcrc_crc32_update(empty_state, NULL, 0U) != empty_state) ||
        (lwcrc_crc32_update(empty_state, text, 0U) != empty_state)) {
        printf("FAIL zero-length update changed the state\n");
        return 1;
    }

    printf("ok   incremental and zero-length updates\n");
    return 0;
}

int main(void)
{
    int failures = 0;
    size_t i;

    for (i = 0U; i < (sizeof(vectors) / sizeof(vectors[0])); i++) {
        failures += check_vector(&vectors[i]);
    }

    failures += check_incremental();

    if (failures != 0) {
        printf("%d check(s) failed\n", failures);
        return 1;
    }

    printf("all checks passed\n");
    return 0;
}
