#include "bh1750.h"
#include "buzzer.h"
#include "comm.h"
#include "dht11.h"
#include "fan.h"
#include "hc-sr501.h"
#include "key.h"
#include "led.h"
#include "mq-2.h"
#include "oled_i2c.h"
#include "timer.h"

uint32_t oled_free_time, oled_start_time;
void setup(void) {
    oled_i2c_soft_init();
    oled_i2c_clear();
    oled_i2c_printf(28, 24, 8, "Loading!");

    mq_2_init();
    sr501_init();
    dht11_init();
    bh1750_init();
    fan_init();
    led_init();
    timer_init();

    delay_ms(2000);
    oled_i2c_clear();
    oled_start_time = get_ms_tick();
}
#define SMOKE_threshold_VAL 200
#define FAN_Min_Temp_Val 15
#define ALARM_PERIOD 500
#define CLLOECT_PERIOD 200
#define FAN_BLINK_PERIOD 200
#define LIGHT_LEVEL 50.0f
#define OLED_SAVE_TIME 30000

uint8_t temp, humi, people_state;
uint16_t fan_speed;
uint8_t fan_blink_flag; // 0-100
float smoke_val, light_level;
uint32_t ren_start_time;
uint8_t led2_blink_flag, buzzer_flag;
uint8_t dht11_flag, ren_flag, mq2_flag, bh1750_flag, light_flag = 1;
uint8_t oled_mode, led1_mode; // 0 正常 1 节能  0 自动， 1 手动
void run(void) {
    // 节能模式
    if (led1_mode == 0) {
        oled_free_time = get_ms_tick() - oled_start_time;
        if (oled_free_time > OLED_SAVE_TIME) {
            oled_mode = 1;
        }
    } else {
        oled_start_time = get_ms_tick();
    }
    // 红外人体检测
    if (ren_flag) {
        ren_flag = 0;
        people_state = sr501_read();
        if (led1_mode == 0) {
            if (light_flag == 0) {

                if (people_state) {
                    ren_start_time = get_ms_tick();
                    leds[0].state = ON;
                } else {
                    if ((get_ms_tick() - ren_start_time) > 10000) {
                        leds[0].state = OFF;
                    } else {
                        leds[0].state = ON;
                    }
                }
            } else {
                leds[0].state = OFF;
            }
        }
    }
    // 烟雾检测
    if (mq2_flag) {
        mq2_flag = 0;
        smoke_val = mq_2_read();
        if (smoke_val >= SMOKE_threshold_VAL) {
            led2_blink_flag = 1;
            buzzer_start();
            buzzer_flag = 1;
        } else {
            led2_blink_flag = 0;
            buzzer_flag = 0;
            buzzer_stop();
        }
    }

    // 温湿度检测
    if (dht11_flag) {
        dht11_flag = 0;
        dht11_read(&temp, &humi);
        if (led1_mode == 0) {
            if (temp - FAN_Min_Temp_Val > 0) {
                fan_speed = (temp - FAN_Min_Temp_Val) * 10;

            } else {
                fan_speed = 0;
            }
        }
    }
    // 光强
    if (bh1750_flag) {
        light_level = bh1750_read_data() / 1.2f;
        if (light_level <= LIGHT_LEVEL) {
            light_flag = 0;
        } else {
            light_flag = 1;
        }
    }

    // fan更新
    fan_set_speed(fan_speed);
    if (oled_mode == 0) {
        // 按键检测
        if (key_check(KEY_1, KEY_SINGLE)) {
            led1_mode = !led1_mode;
            leds[0].state = ON;
        }
        if (led1_mode) {
            if (key_check(KEY_2, KEY_SINGLE)) {
                leds[0].state = !leds[0].state;
            }
            if (key_check(KEY_3, KEY_SINGLE)) {
                fan_speed += 10;
                if (fan_speed >= 100) {
                    fan_speed = 100;
                }
            }
            if (key_check(KEY_4, KEY_SINGLE)) {
                if (fan_speed <= 10) {
                    fan_speed = 0;
                } else {
                    fan_speed -= 10;
                }
            }
        }
        oled_i2c_printf(0, 0, 6, "mq= %5.2f ppm", smoke_val);
        oled_i2c_printf(0, 8, 6, "Tp= %5d", people_state);

        oled_i2c_printf(0, 16, 6, "t = %5d c", temp);
        oled_i2c_printf(0, 24, 6, "h = %5d %%", humi);
        oled_i2c_printf(0, 32, 6, "LL= %5.2f L", light_level);
        if (led1_mode == 0) {
            oled_i2c_printf(0, 40, 6, "FS= %5d", fan_speed);
            oled_i2c_printf(0, 48, 6, "auto   mode");

        } else {
            oled_i2c_printf(0, 48, 6, "handed mode");
            if (fan_blink_flag == 1) {
                oled_i2c_printf(0, 40, 6, "FS=     ");
            } else {
                oled_i2c_printf(0, 40, 6, "FS=%5d", fan_speed);
            }
        }

    } else {
        static uint8_t n = 0;
        if (key_check(KEY_1, KEY_SINGLE) || key_check(KEY_2, KEY_SINGLE) ||
            key_check(KEY_3, KEY_SINGLE) || key_check(KEY_4, KEY_SINGLE)) {
            oled_mode = 0;
            oled_start_time = get_ms_tick();
            n = 0;
            oled_i2c_clear();
            return;
        }

        if (n == 0) {
            n = 1;
            oled_i2c_clear();
        }
        oled_i2c_printf(0, 32, 6, "push anykey into!");
    }
}

uint32_t Count = 0;
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM1) {
        Count++;
        Count %= 10000;
        if (Count % CLLOECT_PERIOD == 0) {
            mq2_flag = 1;
            bh1750_flag = 1;
            led_update();
            ren_flag = 1;
            dht11_flag = 1;
        }
        if (led1_mode) {
            if (!(Count % FAN_BLINK_PERIOD)) {
                fan_blink_flag = !fan_blink_flag;
            }
        }
        if (led2_blink_flag) {
            if (Count % ALARM_PERIOD == 0) {
                leds[1].state = !leds[1].state;
            }
        } else {
            leds[1].state = OFF;
        }
        if (buzzer_flag) {
            static uint8_t num = 0;
            if (Count % ALARM_PERIOD == 0) {
                num = (num + 1) % 2;
                if (num == 1) {
                    buzzer_set(H1, 25);
                } else {
                    buzzer_set(0, 0);
                }
            }
        }
        key_tick();
    }
}