#include "buzzer.h"

buzzer_t bu0 = {
    .freq = 0,
    .duty = 0,
    .pwm =
        {
            .duty_p = &bu0.duty,
            .channel = TIM_CHANNEL_4,
            .period = 0,
            .htim = &htim2,
        },
};
/**
 * @brief 开启buzzer
 *
 */
void buzzer_start() { pwm_init(&bu0.pwm); }
/**
 * @brief 关闭buzzer
 *
 */
void buzzer_stop() { pwm_end(&bu0.pwm); }

/**
 * @brief f 20-20000 a  1~99
 *
 * @param f
 * @param a
 */
void buzzer_set(uint32_t f, uint32_t a) {
    bu0.freq = f;
    bu0.duty = a / 100.f;
    if (f == 0 || a == 0) {
        pwm_set_compare(&bu0.pwm, 0);
        return;
    }
    pwm_set_freq(&bu0.pwm, f);
    pwm_set_compare(&bu0.pwm, bu0.duty);
}
