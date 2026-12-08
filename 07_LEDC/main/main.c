#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "ledc.h"

void app_main(void)
{
    uint8_t dir = 1;
    uint16_t ledpwmval = 0;
    ledc_config_t ledc_config = {
        .clk_cfg = LEDC_AUTO_CLK,
        .timer_num = LEDC_PWM_TIMER,
        .freq_hz = 1000,
        .duty_resolution = LEDC_TIMER_14_BIT,
        .channel = LEDC_PWM_CH0_CHANNEL,
        .duty = 0,
        .gpio_num = LEDC_PWM_CH0_GPIO
    };
    ledc_init(&ledc_config);
    while(1){
        vTaskDelay(50);
        if(dir == 1){
            ledpwmval += 2;
            if(ledpwmval >= 100){
                ledpwmval = 100;
                dir = 0;
            }
        }else{
            ledpwmval -= 2;
            if(ledpwmval <= 0){
                ledpwmval = 0;
                dir = 1;
            }
        }
        ledc_pwm_set_duty(&ledc_config,ledpwmval);
    }
}
