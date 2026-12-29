#ifndef _TIME_CNT_H
#define _TIME_CNT_H

#include <stdint.h>
#include "tim.h"

typedef struct {
    uint8_t inited;
    //单位us
    uint32_t Last_Time;
    uint32_t Now_Time;
    uint32_t Time_Delta;
} Testime;

typedef struct {
    uint16_t hour;
    uint16_t minute;
    uint16_t second;
    uint16_t microsecond;
} Time_t;

extern Time_t Time_Sys;

extern volatile uint32_t TIME_ISR_CNT;
extern volatile uint32_t waittime;

void Get_Time_Period(Testime *Time_Lab);
#endif
