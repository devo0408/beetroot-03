#include "player.h"

static const uint16_t note_arr[NOTE_COUNT] = {
    [NOTE_REST] = 0,
    [NOTE_C]    = 3821,
    [NOTE_D]    = 3404,
    [NOTE_E]    = 3033,
    [NOTE_F]    = 2862,
    [NOTE_G]    = 2550,
    [NOTE_A]    = 2272,
    [NOTE_B]    = 2024,
};

#define NOTE_GAP_TICKS 1U

static TIM_HandleTypeDef   *s_htim;
static uint32_t             s_channel;

static const melody_note_t *s_melody;
static size_t               s_len;
static size_t               s_index;
static uint8_t              s_remaining;
static bool                 s_loop;
static bool                 s_playing;

static void buzzer_set(note_t note)
{
    if (note == NOTE_REST || note >= NOTE_COUNT) {
        __HAL_TIM_SET_COMPARE(s_htim, s_channel, 0);
        return;
    }
    uint32_t arr = note_arr[note];
    __HAL_TIM_SET_AUTORELOAD(s_htim, arr);
    __HAL_TIM_SET_COMPARE(s_htim, s_channel, (arr + 1U) / 2U);
}

static bool start_from_index(void)
{
    for (size_t guard = 0; guard < s_len; guard++) {
        if (s_index >= s_len) {
            if (!s_loop) {
                return false;
            }
            s_index = 0;
        }
        const melody_note_t *n = &s_melody[s_index];
        if (n->ticks > 0U) {
            s_remaining = n->ticks;
            buzzer_set(n->note);
            return true;
        }
        s_index++;
    }
    return false;
}

void player_init(TIM_HandleTypeDef *htim, uint32_t channel)
{
    s_htim    = htim;
    s_channel = channel;
    s_playing = false;
    __HAL_TIM_SET_COMPARE(s_htim, s_channel, 0);
    HAL_TIM_PWM_Start(s_htim, s_channel);
}

void player_play(const melody_note_t *melody, size_t len, bool loop)
{
    if (melody == NULL || len == 0U) {
        player_stop();
        return;
    }
    s_melody  = melody;
    s_len     = len;
    s_loop    = loop;
    s_index   = 0;
    s_playing = start_from_index();
    if (!s_playing) {
        buzzer_set(NOTE_REST);
    }
}

void player_stop(void)
{
    s_playing = false;
    buzzer_set(NOTE_REST);
}

void player_tick(void)
{
    if (!s_playing) {
        return;
    }

    if (s_remaining > 0U) {
        s_remaining--;
    }

    if (s_remaining == 0U) {
        s_index++;
        if (!start_from_index()) {
            player_stop();
        }
    } else if (s_remaining == NOTE_GAP_TICKS) {
        buzzer_set(NOTE_REST);
    }
}

bool player_is_playing(void)
{
    return s_playing;
}
