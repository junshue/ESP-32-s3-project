#include "gptim.h"

/* GPTimer 报警回调
 * 签名固定为 bool (*)(gptimer_handle_t, const gptimer_alarm_event_data_t *, void *)
 * 返回值 false 表示不请求更高优先级任务唤醒
 */
static bool IRAM_ATTR timer_on_alarm_cb(gptimer_handle_t timer,
                                        const gptimer_alarm_event_data_t *edata,
                                        void *user_ctx)
{
    timg_config_t *cfg = (timg_config_t *)user_ctx;

    /* 读取当前计数值，该函数在 ISR 中可安全调用 */
    gptimer_get_raw_count(timer, &cfg->timer_count_value);

    /* 调试计数，主循环可读 */
    cfg->isr_hit_count++;

    /* 翻转 LED（宏展开，IRAM 安全） */
    LED_TOGGLE();

    /* 周期重载由 alarm_cfg.flags.auto_reload_on_alarm 控制，
     * 这里不需要也不应该再手动设置报警值 */
    return false;
}

void timg_init(timg_config_t *cfg)
{
    /* 第 1 步：配置并创建定时器 */
    gptimer_config_t timer_cfg = {
        .clk_src       = cfg->clk_src,
        .direction     = GPTIMER_COUNT_UP,   // 向上计数
        .resolution_hz = 1000000,            // 1 MHz，即每 tick = 1 微秒
    };
    ESP_ERROR_CHECK(gptimer_new_timer(&timer_cfg, &cfg->handle));

    /* 第 2 步：设置报警动作
     * 注意 auto_reload_on_alarm 在 flags 位域里
     */
    gptimer_alarm_config_t alarm_cfg = {
        .alarm_count  = cfg->alarm_value,
        .reload_count = 0,
        .flags.auto_reload_on_alarm = cfg->auto_reload,
    };
    ESP_ERROR_CHECK(gptimer_set_alarm_action(cfg->handle, &alarm_cfg));

    /* 第 3 步：注册回调 */
    gptimer_event_callbacks_t cbs = {
        .on_alarm = timer_on_alarm_cb,
    };
    ESP_ERROR_CHECK(gptimer_register_event_callbacks(cfg->handle, &cbs, cfg));

    // 第 4 步：使能定时器（将状态从 init 切换到 enable）
    ESP_ERROR_CHECK(gptimer_enable(cfg->handle));

    // 第 5 步：启动定时器（将状态从 enable 切换到 run）
    ESP_ERROR_CHECK(gptimer_start(cfg->handle));
}