// датчики не смог найти и купить
// вместо этого реализовал "кликер"
// при нажатии на кнопочку - счетчик прибавляет значение
// и выводит на экран
#include <stdio.h>
#include <string.h>
#include "board.h"
#include "periph/gpio.h"
#include "xtimer.h"
#include "timex.h"
#include "ztimer.h"
#include "atomic_utils.h"
#include "periph/i2c.h"
#include "u8g2.h"
#include "u8x8_riotos.h"

#define SSD1306_I2C_ADDR (0x3c)

#define btn BUTTON0_PIN

uint32_t global = 0;
uint32_t globalCounter = 0;

char data[10];
const char* myData = data;

void cb(void* a){
    (void) a;

    atomic_store_u32(&globalCounter, ++globalCounter);
   
    atomic_store_u32(&global, 1);
    gpio_irq_disable(btn);
}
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

    gpio_init_int(btn, GPIO_IN_PU, GPIO_FALLING, cb, NULL);
    
    u8g2_FirstPage(&u8g2);
    u8g2_SetDrawColor(&u8g2, 1);
    u8g2_SetFont(&u8g2, u8g2_font_helvB12_tf);
    u8g2_DrawStr(&u8g2, 5, 15, "hello, im clicker");
    u8g2_DrawStr(&u8g2, 5, 40, "click me!");
    u8g2_NextPage(&u8g2);
    while(true){
        if(atomic_load_u32(&global) == 1){
            snprintf(data, sizeof data, "click: %ld", atomic_load_u32(&globalCounter));
            xtimer_msleep(500);
            atomic_store_u32(&global, 0);
            u8g2_FirstPage(&u8g2);
            u8g2_DrawStr(&u8g2, 12, 22, myData);
            u8g2_NextPage(&u8g2);
            printf("\r\nCount click button: %li", atomic_load_u32(&globalCounter));
            gpio_irq_enable(btn);
        }
        else{
            xtimer_msleep(500);
        }
    }

    return 0;
}
