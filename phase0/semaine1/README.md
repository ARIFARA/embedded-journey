# Phase 0 – Semaine 1 : manipulation de bits

## Objectifs

- Savoir mettre à 1, mettre à 0, inverser et tester un bit **sans réfléchir**.
- Lire et écrire un **champ de bits** dans un registre (read-modify-write).
- Connaître les pièges : décalage d'un entier signé, décalage ≥ largeur du type (comportement indéfini).
- Relier tout ça à un vrai registre : `GPIOx_MODER` du STM32.

## Pourquoi c'est central en firmware

Configurer un périphérique, c'est écrire des champs de bits dans des registres
**sans toucher aux bits voisins**. Exemple, la broche PA5 (LED de la Nucleo) en sortie :

```c
GPIOA->MODER = (GPIOA->MODER & ~(0x3U << 10)) | (0x1U << 10);
```

C'est exactement `gpio_set_mode()` du niveau 4.

## Références

- *Modern C*, Jens Gustedt (gratuit) : sections sur les types non signés et les opérateurs bit à bit.
- **RM0368** (Reference Manual STM32F401), §8.4.1 `GPIOx_MODER`.
- Norme C11, §6.5.7 (opérateurs de décalage) : lis les deux phrases sur le comportement indéfini.
- *Barr Group Embedded C Coding Standard* : règles sur les entiers non signés et les opérateurs bit à bit.

## Programme (10 h)

| Bloc | Durée | Contenu |
|---|---|---|
| 1 | 2 h | Lire les références. Sur papier : table de vérité de `&`, `\|`, `^`, `~`, et 5 masques à la main. |
| 2 | 1 h 30 | Niveau 1 : `bit_set`, `bit_clear`, `bit_toggle`, `bit_test`. |
| 3 | 2 h | Niveau 2 : `field_read`, `field_write` (attention au test `width == 32`). |
| 4 | 1 h 30 | Niveau 3 : `popcount32`, `is_power_of_two`, `bswap32`. |
| 5 | 1 h | Niveau 4 : `gpio_set_mode` en réutilisant `field_write`. |
| 6 | 1 h | Expérience : compile `1 << 31` et `x << 32` avec `-fsanitize=undefined` et note ce qui se passe. |
| 7 | 1 h | Remplir les notes ci-dessous, mettre à jour l'avancement, commit. |

## Lancer les tests

```bash
make test     # compile avec -std=c11 -Wall -Wextra -Werror -fsanitize=undefined
make clean
```

Au départ, le squelette compile mais seuls 9 tests sur 40 passent. Objectif : **40/40**.

## Avancement

| Exercice | Statut |
|---|---|
| Niveau 1 – un seul bit | ⬜ |
| Niveau 2 – champs de bits | ⬜ |
| Niveau 3 – astuces | ⬜ |
| Niveau 4 – GPIOx_MODER | ⬜ |
| Expérience UB | ⬜ |
| Notes rédigées | ⬜ |

## Notes (à remplir)

- Pourquoi écrire `1U << n` plutôt que `1 << n` ?
- Pourquoi `field_read(x, 0, 32)` est-il un piège ? Comment l'as-tu géré ?
- Que fait `x & (x - 1)` ? Où l'as-tu utilisé ?
- Pourquoi `gpio_set_mode` prend-il un `volatile uint32_t *` ?
- Ce que j'ai appris / ce qui reste flou :
