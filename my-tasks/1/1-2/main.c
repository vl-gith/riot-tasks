#include <stdio.h>
#include "board.h"
#include "periph/gpio.h"
#include "xtimer.h"
#include "atomic_utils.h"

#define sleep 500

uint32_t clickOk = 0;
uint32_t countEnable = 0;
uint32_t goEnable = 0;

void blinkLed(void* arg){
    (void)arg;
    countEnable++;
    atomic_store_u32(&goEnable, 1);
    atomic_store_u32(&clickOk, countEnable);
    gpio_irq_disable(BUTTON0_PIN);
}

int main(void) {
    gpio_init(LED0_PIN, GPIO_OUT);
    gpio_init_int(BUTTON0_PIN, GPIO_IN_PU, GPIO_FALLING, blinkLed, NULL);
    while(true){
        if(atomic_load_u32(&goEnable) == 1 && atomic_load_u32(&clickOk) % 2 == 1){
            atomic_store_u32(&goEnable, 0);
            gpio_set(LED0_PIN);
            xtimer_msleep(sleep);
            gpio_irq_enable(BUTTON0_PIN); 
        }
        if(atomic_load_u32(&goEnable) == 1 && atomic_load_u32(&clickOk) % 2 == 0){
            atomic_store_u32(&goEnable, 0);
            gpio_clear(LED0_PIN);
            xtimer_msleep(sleep);
            gpio_irq_enable(BUTTON0_PIN); 
        }
    }
    return 0;
}
