/*
 * bits.c — À COMPLÉTER
 *
 * Remplace chaque TODO par ton implémentation, puis : make test
 * Les (void) servent juste à faire compiler le squelette avec -Werror :
 * supprime-les quand tu utilises les paramètres.
 */
#include "bits.h"

uint32_t bit_set(uint32_t reg, unsigned n)
{
    /* TODO : construire un masque avec le seul bit n à 1, puis le combiner. */
    uint32_t mask = 1U << n;   /* seul le bit n à 1           */
    return reg | mask;         /* OU : force le bit n à 1,
                                  les autres bits ne changent pas */
}

uint32_t bit_clear(uint32_t reg, unsigned n)
{
    /* TODO */
    uint32_t mask = ~(1U << n); /* mettre un bit à 0 quand on lui applique un 1 : XOR   */
    return reg & mask;		 /*  NOT (~) inverse tous les bits du masque,
				 ET : force le bit n à 0, les autres bits ne changent pas */
}

uint32_t bit_toggle(uint32_t reg, unsigned n)
{
    /* TODO */
    uint32_t mask = 1U << n; /* masque avec des 1 partout sauf au bit n  */
    return reg ^ mask;
}

bool bit_test(uint32_t reg, unsigned n)
{
    /* TODO */
    uint32_t mask = 1U << n;
    return reg & mask;
}

uint32_t field_read(uint32_t reg, unsigned pos, unsigned width)
{
    /* TODO : décaler puis masquer. Attention au cas width == 32. */
    (void)reg;
    (void)pos;
    (void)width;
    return 0;
}

uint32_t field_write(uint32_t reg, unsigned pos, unsigned width,
                     uint32_t value)
{
    /* TODO : effacer le champ, puis y insérer value (tronquée). */
    (void)pos;
    (void)width;
    (void)value;
    return reg;
}

unsigned popcount32(uint32_t x)
{
    /* TODO : version simple d'abord (boucle), puis bonus : astuce de
     * Kernighan. */
    (void)x;
    return 0;
}

bool is_power_of_two(uint32_t x)
{
    /* TODO : une seule expression suffit. */
    (void)x;
    return false;
}

uint32_t bswap32(uint32_t x)
{
    /* TODO */
    return x;
}

void gpio_set_mode(volatile uint32_t *moder, unsigned pin, gpio_mode_t mode)
{
    /* TODO : réutilise field_write. Combien de bits par broche ? À quelle
     * position commence la broche `pin` ? */
    (void)moder;
    (void)pin;
    (void)mode;
}
