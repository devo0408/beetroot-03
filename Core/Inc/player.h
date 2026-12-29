#ifndef PLAYER_H
#define PLAYER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "stm32f4xx_hal.h"

#define PLAYER_TICK_MS 50U

typedef enum {
    NOTE_REST = 0,
    NOTE_C,
    NOTE_D,
    NOTE_E,
    NOTE_F,
    NOTE_G,
    NOTE_A,
    NOTE_B,
    NOTE_COUNT
} note_t;

typedef struct {
    note_t  note;
    uint8_t ticks;
} melody_note_t;

void player_init(TIM_HandleTypeDef *htim, uint32_t channel);

void player_play(const melody_note_t *melody, size_t len, bool loop);

void player_stop(void);

void player_tick(void);

bool player_is_playing(void);

#endif
