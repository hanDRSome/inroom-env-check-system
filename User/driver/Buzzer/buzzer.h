#pragma once

#include "bsp_pwm.h"

typedef struct {
    uint32_t freq;
    float duty;
    pwm_t pwm;
} buzzer_t;

void buzzer_start();
void buzzer_stop();
void buzzer_set(uint32_t f, uint32_t a);