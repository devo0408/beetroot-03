#include "melodies.h"

#define T8   4U
#define T4   8U
#define T4D  12U
#define T2   16U
#define T1   32U

const melody_note_t melody_jingle_bells[] = {
    {NOTE_E, T4}, {NOTE_E, T4}, {NOTE_E, T2},
    {NOTE_E, T4}, {NOTE_E, T4}, {NOTE_E, T2},
    {NOTE_E, T4}, {NOTE_G, T4}, {NOTE_C, T4D}, {NOTE_D, T8},
    {NOTE_E, T1},
    {NOTE_F, T4}, {NOTE_F, T4}, {NOTE_F, T4D}, {NOTE_F, T8},
    {NOTE_F, T4}, {NOTE_E, T4}, {NOTE_E, T4}, {NOTE_E, T8}, {NOTE_E, T8},
    {NOTE_E, T4}, {NOTE_D, T4}, {NOTE_D, T4}, {NOTE_E, T4},
    {NOTE_D, T2}, {NOTE_G, T2},
    {NOTE_E, T4}, {NOTE_E, T4}, {NOTE_E, T2},
    {NOTE_E, T4}, {NOTE_E, T4}, {NOTE_E, T2},
    {NOTE_E, T4}, {NOTE_G, T4}, {NOTE_C, T4D}, {NOTE_D, T8},
    {NOTE_E, T1},
    {NOTE_F, T4}, {NOTE_F, T4}, {NOTE_F, T4D}, {NOTE_F, T8},
    {NOTE_F, T4}, {NOTE_E, T4}, {NOTE_E, T4}, {NOTE_E, T8}, {NOTE_E, T8},
    {NOTE_G, T4}, {NOTE_G, T4}, {NOTE_F, T4}, {NOTE_D, T4},
    {NOTE_C, T1},
    {NOTE_REST, T1},
};

const size_t melody_jingle_bells_len =
    sizeof(melody_jingle_bells) / sizeof(melody_jingle_bells[0]);

const melody_note_t melody_scale[] = {
    {NOTE_C, T4}, {NOTE_D, T4}, {NOTE_E, T4}, {NOTE_F, T4},
    {NOTE_G, T4}, {NOTE_A, T4}, {NOTE_B, T4}, {NOTE_REST, T2},
};

const size_t melody_scale_len = sizeof(melody_scale) / sizeof(melody_scale[0]);
