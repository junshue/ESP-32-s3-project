/**
 ****************************************************************************************************
 * @file        main.c
 * @brief       IO扩展实验 XL9555 ESP‑IDF6.1.1
 ****************************************************************************************************
 */
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "led.h"
#include "iic.h"
#include "xl9555.h"

i2c_obj_t i2c0_master;

/**
 * @brief       显示实验信息
 * @param       无
 * @retval      无
 */
void show_mesg(void)
{
    printf("\n");
    printf("********************************\n");
    printf("ESP32‑S3\n");
    printf("EXIO TEST IDF6.1.1\n");
    printf("ATOM@ALIENTEK\n");
    printf("KEY0:Beep On, KEY1:Beep Off\n");
    printf("KEY2:LED On, KEY3:LED Off\n");
    printf("********************************\n");
    printf("\n");
}

/**
 * @brief       程序入口
 * @param       无
 * @retval      无
 */
void app_main(void)
{
    uint8_t key;
    led_init();
    i2c0_master = iic_init(I2C_NUM_0,XL9555_ADDR);
    xl9555_init(&i2c0_master);   /* 传入地址 */
    show_mesg();

    // while(1)
    // {
    //     key = xl9555_key_scan(0);

    //     switch (key)
    //     {
    //         case KEY0_PRES:
    //         {
    //             printf("KEY0 has been pressed \n");
    //             xl9555_pin_write(BEEP_IO, 0);
    //             break;
    //         }
    //         case KEY1_PRES:
    //         {
    //             printf("KEY1 has been pressed \n");
    //             xl9555_pin_write(BEEP_IO, 1);
    //             break;
    //         }
    //         case KEY2_PRES:
    //         {
    //             printf("KEY2 has been pressed \n");
    //             LED(0);
    //             break;
    //         }
    //         case KEY3_PRES:
    //         {
    //             printf("KEY3 has been pressed \n");
    //             LED(1);
    //             break;
    //         }
    //         default:
    //         {
    //             break;
    //         }
    //     }
    //     vTaskDelay(pdMS_TO_TICKS(200));
    // }
    while(1){
        uint8_t buf[2];
        esp_err_t r = xl9555_read_byte(buf,2);
        printf("I2C ret:%d  IN_PORT0:%02X IN_PORT1:%02X \n", r, buf[0], buf[1]);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}
