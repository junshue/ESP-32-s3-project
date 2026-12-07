#ifndef __GPTIM_H_
#define __GPTIM_H_

#include <stdint.h>
#include <stdbool.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "led.h"
#include "driver/gptimer.h"
#include "esp_clk_tree.h"

typedef struct {
    gptimer_clock_source_t clk_src;     // 时钟源，如 GPTIMER_CLK_SRC_DEFAULT
    uint64_t timing_time;               // 定时周期（单位：tick，按 resolution_hz 换算）
    uint64_t alarm_value;               // 报警计数值，达到即触发回调
    bool     auto_reload;               // true=周期触发，false=单次触发
    uint64_t timer_count_value;         // ISR 中保存的当前计数值
    volatile uint32_t isr_hit_count;    // 调试用：回调触发次数
    gptimer_handle_t handle;            // GPTimer 句柄，由 timg_init 填充
} timg_config_t;

void timg_init(timg_config_t *timg_config);

#endif