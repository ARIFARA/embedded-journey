/*
 * bits.h — Phase 0, semaine 1 : manipulation de bits
 *
 * Convention : les bits sont numérotés de 0 (LSB) à 31 (MSB).
 * Toutes les fonctions travaillent sur des entiers NON signés 32 bits,
 * comme les registres d'un Cortex-M.
 */
#ifndef BITS_H
#define BITS_H

#include <stdbool.h>
#include <stdint.h>

/* --- Niveau 1 : un seul bit ------------------------------------------- */

/* Retourne reg avec le bit n mis à 1.         (n dans [0, 31]) */
uint32_t bit_set(uint32_t reg, unsigned n);

/* Retourne reg avec le bit n mis à 0. */
uint32_t bit_clear(uint32_t reg, unsigned n);

/* Retourne reg avec le bit n inversé. */
uint32_t bit_toggle(uint32_t reg, unsigned n);

/* Retourne true si le bit n de reg vaut 1. */
bool bit_test(uint32_t reg, unsigned n);

/* --- Niveau 2 : champs de bits (comme dans un registre) ---------------- */

/* Extrait le champ de `width` bits commençant au bit `pos`.
 * Ex : field_read(0xABCD, 4, 8) == 0xBC
 * Contraintes : width dans [1, 32], pos + width <= 32. */
uint32_t field_read(uint32_t reg, unsigned pos, unsigned width);

/* Retourne reg où le champ [pos, pos+width) est remplacé par `value`.
 * Les autres bits sont INCHANGÉS. Les bits de `value` au-delà de
 * `width` sont ignorés. Mêmes contraintes que field_read. */
uint32_t field_write(uint32_t reg, unsigned pos, unsigned width,
                     uint32_t value);

/* --- Niveau 3 : astuces classiques ------------------------------------ */

/* Nombre de bits à 1 dans x (sans __builtin_popcount !). */
unsigned popcount32(uint32_t x);

/* true si x est une puissance de 2 (0 n'en est pas une). */
bool is_power_of_two(uint32_t x);

/* Inverse l'ordre des octets : 0x11223344 -> 0x44332211
 * (sans __builtin_bswap32 !). */
uint32_t bswap32(uint32_t x);

/* --- Niveau 4 : cas réel — registre GPIOx_MODER du STM32 --------------- */

/* Modes d'une broche (2 bits par broche dans MODER, cf. RM0368 §8.4.1). */
typedef enum {
    GPIO_MODE_INPUT  = 0x0,
    GPIO_MODE_OUTPUT = 0x1,
    GPIO_MODE_AF     = 0x2,
    GPIO_MODE_ANALOG = 0x3
} gpio_mode_t;

/* Configure la broche `pin` (0..15) dans le mode `mode` en faisant un
 * read-modify-write sur *moder. Les autres broches ne doivent PAS bouger.
 * Si pin > 15, ne fait rien. */
void gpio_set_mode(volatile uint32_t *moder, unsigned pin, gpio_mode_t mode);

#endif /* BITS_H */
