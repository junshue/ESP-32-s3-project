#include "iic.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <stdlib.h>
#include <string.h>

i2c_obj_t iic_master[I2C_NUM_MAX];

i2c_obj_t iic_init(uint8_t iic_port, uint16_t dev_addr)
{
    uint8_t i;
    i2c_master_bus_config_t bus_cfg = {0};
    i2c_device_config_t dev_cfg = {0};

    if (iic_port == I2C_NUM_0)
        i = 0;
    else
        i = 1;

    iic_master[i].port = iic_port;
    iic_master[i].init_flag = ESP_FAIL;
    iic_master[i].bus_handle = NULL;
    iic_master[i].dev_handle = NULL;

    if (iic_master[i].port == I2C_NUM_0)
    {
        iic_master[i].scl = IIC0_SCL_GPIO_PIN;
        iic_master[i].sda = IIC0_SDA_GPIO_PIN;
    }
    else
    {
        iic_master[i].scl = IIC1_SCL_GPIO_PIN;
        iic_master[i].sda = IIC1_SDA_GPIO_PIN;
    }

    bus_cfg.i2c_port = iic_master[i].port;
    bus_cfg.sda_io_num = iic_master[i].sda;
    bus_cfg.scl_io_num = iic_master[i].scl;
    bus_cfg.clk_source = I2C_CLK_SRC_DEFAULT;
    bus_cfg.glitch_ignore_cnt = 7;
    bus_cfg.flags.enable_internal_pullup = true;

    /* 创建总线 */
    iic_master[i].init_flag = i2c_new_master_bus(&bus_cfg, &iic_master[i].bus_handle);
    if (iic_master[i].init_flag != ESP_OK)
    {
        while (1)
        {
            printf("bus create fail, ret:%d\n", iic_master[i].init_flag);
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
    }

    /* 初始化阶段一次性添加XL9555设备，不再每次读写反复创建删除 */
    uint8_t dev7bit = dev_addr & 0x7F;
    dev_cfg.dev_addr_length = I2C_ADDR_BIT_LEN_7;
    dev_cfg.device_address = dev7bit;
    dev_cfg.scl_speed_hz = IIC_FREQ;

    printf("I2C bus add dev, addr=0x%02X speed=%d\n",dev_cfg.device_address,dev_cfg.scl_speed_hz);
    iic_master[i].init_flag = i2c_master_bus_add_device(iic_master[i].bus_handle, &dev_cfg, &iic_master[i].dev_handle);
    printf("add_device ret=%d\n",iic_master[i].init_flag);
    if (iic_master[i].init_flag != ESP_OK)
    {
        while (1)
        {
            printf("dev add fail, ret:%d\n", iic_master[i].init_flag);
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
    }
    return iic_master[i];
}

esp_err_t i2c_transfer(i2c_obj_t *self, size_t n, i2c_buf_t *bufs, unsigned int flags)
{
    esp_err_t ret = ESP_FAIL;
    if (self->init_flag != ESP_OK || self->dev_handle == NULL)
    {
        return ESP_ERR_INVALID_STATE;
    }

    if ((flags & I2C_FLAG_WRITE) && (flags & I2C_FLAG_READ))
    {
        ret = i2c_master_transmit_receive(self->dev_handle,
                                          bufs[0].buf, bufs[0].len,
                                          bufs[1].buf, bufs[1].len,
                                          pdMS_TO_TICKS(100));
    }
    else if (flags & I2C_FLAG_WRITE)
    {
        size_t total_len = 0;
        for(size_t k = 0; k < n; k++) total_len += bufs[k].len;
        uint8_t *p_wr_buf = malloc(total_len);
        if(!p_wr_buf) return ESP_ERR_NO_MEM;
        size_t pos = 0;
        for(size_t k = 0; k < n; k++)
        {
            memcpy(p_wr_buf + pos, bufs[k].buf, bufs[k].len);
            pos += bufs[k].len;
        }
        ret = i2c_master_transmit(self->dev_handle, p_wr_buf, total_len, pdMS_TO_TICKS(100));
        free(p_wr_buf);
    }
    else if (flags & I2C_FLAG_READ)
    {
        ret = i2c_master_receive(self->dev_handle, bufs[0].buf, bufs[0].len, pdMS_TO_TICKS(100));
    }
    return ret;
}
