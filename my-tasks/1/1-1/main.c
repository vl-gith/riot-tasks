#include <stdio.h>
#include "board.h"
#include "periph/gpio.h"
#include "xtimer.h"

int countEnable = 0;

int main(void) {
    gpio_init(BUTTON0_PIN, GPIO_IN_PU);
    gpio_init(LED0_PIN, GPIO_OUT);
    gpio_clear(LED0_PIN);
    while(true) {
        if(!gpio_read(BUTTON0_PIN)){
            countEnable++;
        }
        if(countEnable % 2 == 1){
            gpio_set(LED0_PIN);
        }
        else{
            gpio_clear(LED0_PIN);
        }
        xtimer_msleep(300);
    }
    return 0;
}
