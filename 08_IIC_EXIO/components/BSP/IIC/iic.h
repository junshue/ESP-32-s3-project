#ifndef __IIC_H
#define __IIC_H

#include "driver/gpio.h"
#include "driver/i2c_master.h"
#include "esp_err.h"

/* IIC控制块 */
typedef struct _i2c_obj_t {
    i2c_port_t port;
    gpio_num_t scl;
    gpio_num_t sda;
    esp_err_t init_flag;
    i2c_master_bus_handle_t bus_handle;
    i2c_master_dev_handle_t dev_handle;   //增加：设备句柄，一次初始化永久复用
} i2c_obj_t;

/* 读写数据结构体，上层xl9555依赖，不能改 */
typedef struct _i2c_buf_t {
    size_t len;
    uint8_t *buf;
} i2c_buf_t;

extern i2c_obj_t iic_master[I2C_NUM_MAX];

/* 读写标志位，上层xl9555依赖，不能改 */
#define I2C_FLAG_READ                   (0x01)
#define I2C_FLAG_STOP                   (0x02)
#define I2C_FLAG_WRITE                  (0x04)

/* 引脚与相关参数定义（正点原子S3） */
#define IIC0_SDA_GPIO_PIN               GPIO_NUM_41
#define IIC0_SCL_GPIO_PIN               GPIO_NUM_42
#define IIC1_SDA_GPIO_PIN               GPIO_NUM_5
#define IIC1_SCL_GPIO_PIN               GPIO_NUM_4
#define IIC_FREQ                        400000U

/* 函数声明 */
i2c_obj_t iic_init(uint8_t iic_port, uint16_t dev_addr);
esp_err_t i2c_transfer(i2c_obj_t *self, size_t n, i2c_buf_t *bufs, unsigned int flags);

#endif
