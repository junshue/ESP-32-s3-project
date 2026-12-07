#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "led.h"
#include "gptim.h"
#include "esp_log.h"
#include "driver/gptimer.h"

void app_main(void)
{
    /* 静态分配，避免 malloc 失败风险 */
    static timg_config_t timgr_config;

    led_init();

    timgr_config.timer_count_value = 0;
    timgr_config.isr_hit_count     = 0;
    timgr_config.clk_src           = GPTIMER_CLK_SRC_DEFAULT;
    timgr_config.timing_time       = 1 * 1000000;   // 1 秒
    timgr_config.alarm_value       = timgr_config.timing_time;
    timgr_config.auto_reload       = true;          // 周期触发

    timg_init(&timgr_config);

    while (1) {
        ESP_LOGI("Timer", "isr_hit=%lu, count=%llu",
                 (unsigned long)timgr_config.isr_hit_count,
                 (unsigned long long)timgr_config.timer_count_value);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}