// поиск устройств по шине i2c
// в данном примере подключен дисплей по шине i2c
// выводит в терминал найденный адрес

#include "board.h"
#include "periph/gpio.h"
#include "periph/i2c.h"

#include "u8g2.h"
#include "u8x8_riotos.h"

#define SSD1306_I2C_ADDR (0x3c)

int main(void) {

    u8g2_t u8g2;

    u8x8_riotos_t user_data = {
        .device_index = I2C_DEV(0),
        .pin_cs = GPIO_UNDEF,
        .pin_dc = GPIO_UNDEF,
        .pin_reset = GPIO16,
    };
     
    u8g2_Setup_ssd1306_i2c_128x64_noname_f(&u8g2, U8G2_R0, u8x8_byte_hw_i2c_riotos, u8x8_gpio_and_delay_riotos);
    u8g2_SetUserPtr(&u8g2, &user_data);
    u8g2_SetI2CAddress(&u8g2, SSD1306_I2C_ADDR);
    u8g2_InitDisplay(&u8g2);
    u8g2_SetPowerSave(&u8g2, 0);

    printf("\r\nscanning i2c bus...\r\n");

    i2c_acquire(I2C_DEV(0));
        
    for (uint8_t devAddr = 0; devAddr != 127; ++devAddr) {
        if (i2c_write_byte(I2C_DEV(0), devAddr, 0, I2C_NOSTOP) == 0) {
            printf("device i2c found: 0x%x\r\n", devAddr);
        }
    }

    i2c_release(I2C_DEV(0));
    printf("\r\nsearch closed.\r\n");

    return 0;
}
