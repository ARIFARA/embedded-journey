/*
 * test_bits.c — tests de la semaine 1. NE PAS MODIFIER pour faire passer
 * les tests : c'est bits.c qu'il faut corriger.
 */
#include <stdio.h>
#include <stdlib.h>

#include "bits.h"

static int g_run = 0;
static int g_fail = 0;

#define CHECK(expr)                                                    \
    do {                                                               \
        g_run++;                                                       \
        if (!(expr)) {                                                 \
            g_fail++;                                                  \
            printf("  ECHEC %s:%d : %s\n", __FILE__, __LINE__, #expr); \
        }                                                              \
    } while (0)

#define CHECK_EQ(got, want)                                                \
    do {                                                                   \
        unsigned long g_ = (unsigned long)(got);                           \
        unsigned long w_ = (unsigned long)(want);                          \
        g_run++;                                                           \
        if (g_ != w_) {                                                    \
            g_fail++;                                                      \
            printf("  ECHEC %s:%d : %s -> 0x%08lX, attendu 0x%08lX\n",     \
                   __FILE__, __LINE__, #got, g_, w_);                      \
        }                                                                  \
    } while (0)

static void test_single_bit(void)
{
    puts("[niveau 1] un seul bit");
    CHECK_EQ(bit_set(0x00000000u, 0), 0x00000001u);
    CHECK_EQ(bit_set(0x00000000u, 31), 0x80000000u);
    CHECK_EQ(bit_set(0x00000010u, 4), 0x00000010u); /* déjà à 1 */

    CHECK_EQ(bit_clear(0xFFFFFFFFu, 0), 0xFFFFFFFEu);
    CHECK_EQ(bit_clear(0xFFFFFFFFu, 31), 0x7FFFFFFFu);
    CHECK_EQ(bit_clear(0x00000000u, 7), 0x00000000u); /* déjà à 0 */

    CHECK_EQ(bit_toggle(0x00000000u, 5), 0x00000020u);
    CHECK_EQ(bit_toggle(0x00000020u, 5), 0x00000000u);
    CHECK_EQ(bit_toggle(0x00000000u, 31), 0x80000000u);

    CHECK(bit_test(0x80000000u, 31));
    CHECK(!bit_test(0x7FFFFFFFu, 31));
    CHECK(bit_test(0x00000001u, 0));
    CHECK(!bit_test(0x00000000u, 12));
}

static void test_fields(void)
{
    puts("[niveau 2] champs de bits");
    CHECK_EQ(field_read(0x0000ABCDu, 4, 8), 0xBCu);
    CHECK_EQ(field_read(0x0000ABCDu, 0, 4), 0xDu);
    CHECK_EQ(field_read(0xF0000000u, 28, 4), 0xFu);
    CHECK_EQ(field_read(0x12345678u, 0, 32), 0x12345678u); /* piège ! */

    CHECK_EQ(field_write(0x00000000u, 4, 8, 0xBC), 0x00000BC0u);
    CHECK_EQ(field_write(0xFFFFFFFFu, 4, 8, 0x00), 0xFFFFF00Fu);
    CHECK_EQ(field_write(0x00000000u, 0, 4, 0xFF), 0x0000000Fu); /* tronqué */
    CHECK_EQ(field_write(0xAAAAAAAAu, 28, 4, 0x5), 0x5AAAAAAAu);
    CHECK_EQ(field_write(0xDEADBEEFu, 0, 32, 0x12345678u), 0x12345678u);
}

static void test_tricks(void)
{
    puts("[niveau 3] astuces");
    CHECK_EQ(popcount32(0x00000000u), 0);
    CHECK_EQ(popcount32(0xFFFFFFFFu), 32);
    CHECK_EQ(popcount32(0x80000001u), 2);
    CHECK_EQ(popcount32(0x0F0F0F0Fu), 16);

    CHECK(!is_power_of_two(0));
    CHECK(is_power_of_two(1));
    CHECK(is_power_of_two(0x80000000u));
    CHECK(!is_power_of_two(6));
    CHECK(!is_power_of_two(0xFFFFFFFFu));

    CHECK_EQ(bswap32(0x11223344u), 0x44332211u);
    CHECK_EQ(bswap32(0xFF000000u), 0x000000FFu);
    CHECK_EQ(bswap32(bswap32(0xDEADBEEFu)), 0xDEADBEEFu);
}

static void test_gpio_moder(void)
{
    puts("[niveau 4] GPIOx_MODER");
    volatile uint32_t moder = 0x00000000u;

    gpio_set_mode(&moder, 5, GPIO_MODE_OUTPUT); /* LED LD2 de la Nucleo */
    CHECK_EQ(moder, 0x00000400u);

    gpio_set_mode(&moder, 2, GPIO_MODE_AF); /* PA2 = USART2_TX */
    CHECK_EQ(moder, 0x00000420u);

    gpio_set_mode(&moder, 15, GPIO_MODE_ANALOG);
    CHECK_EQ(moder, 0xC0000420u);

    gpio_set_mode(&moder, 5, GPIO_MODE_INPUT); /* remise à 0, sans toucher le reste */
    CHECK_EQ(moder, 0xC0000020u);

    moder = 0xFFFFFFFFu;
    gpio_set_mode(&moder, 0, GPIO_MODE_OUTPUT);
    CHECK_EQ(moder, 0xFFFFFFFDu);

    gpio_set_mode(&moder, 16, GPIO_MODE_INPUT); /* broche invalide */
    CHECK_EQ(moder, 0xFFFFFFFDu);
}

int main(void)
{
    test_single_bit();
    test_fields();
    test_tricks();
    test_gpio_moder();

    printf("\n%d/%d tests OK\n", g_run - g_fail, g_run);
    return g_fail == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
