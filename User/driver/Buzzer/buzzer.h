#pragma once

#include "bsp_pwm.h"

// 低音频率
#define L1 262
#define L2 294
#define L3 330
#define L4 349
#define L5 392
#define L6 440
#define L7 494
// 中音频率
#define M1 523
#define M2 587
#define M3 659
#define M4 698
#define M5 784
#define M6 880
#define M7 988
// 高音频率
#define H1 1047 
#define H2 1175
#define H3 1319
#define H4 1397
#define H5 1568
#define H6 1760
#define H7 1976


typedef struct {
    uint32_t freq;
    float duty;
    pwm_t pwm;
} buzzer_t;

void buzzer_start();
void buzzer_stop();
void buzzer_set(uint32_t f, uint32_t a);