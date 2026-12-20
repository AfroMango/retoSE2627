#ifndef _TIMER_H_
#define _TIMER_H_

#include <stdint.h>

enum {
    ERR_TIMER_OK = 0,
    ERR_TIMER_INVALID_TIMER,
    ERR_TIMER_INVALID_TIME
};

typedef struct lpcTimer
{
    uint8_t timer_id;
    uint8_t configured;
    uint32_t time_ms;
} lpc_timer;

uint8_t timer_init(uint8_t timerId,
                   uint32_t time_ms,
                   lpc_timer* myTimer);

void timer_start(lpc_timer* myTimer);

void timer_reset(lpc_timer* myTimer);

void timer_clearInterrupt(lpc_timer* myTimer);

#endif