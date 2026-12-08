#ifndef __LEDC_H_
#define __LEDC_H_

#include "driver/gpio.h"
#include "driver/ledc.h"

#define LEDC_PWM_TIMER          LEDC_TIMER_0
#define LEDC_PWM_CH0_GPIO       GPIO_NUM_1
#define LEDC_PWM_CH0_CHANNEL    LEDC_CHANNEL_0


typedef struct ledc{
    ledc_clk_cfg_t clk_cfg;
    ledc_timer_t timer_num;
    uint32_t freq_hz;
    ledc_timer_bit_t duty_resolution;
    ledc_channel_t channel;
    uint32_t duty;
    int gpio_num;
}ledc_config_t;

// 4. 内联函数必须把函数体写全（不能只写声明加个分号）
static inline uint32_t get_ledc_duty(uint32_t duty_percent, uint8_t duty_resolution) {
    if (duty_percent > 100) {
        duty_percent = 100;
    }
    return (((1UL << duty_resolution) - 1) * duty_percent) / 100;
}

void ledc_init(ledc_config_t *ledc_config);

void ledc_pwm_set_duty(ledc_config_t *ledc_config, uint16_t duty);


#endif