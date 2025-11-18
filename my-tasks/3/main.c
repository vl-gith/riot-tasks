#include <stdio.h>
#include <string.h>
#include "board.h"
#include "periph/gpio.h"
#include "xtimer.h"
#include "atomic_utils.h"

#define btn BUTTON0_PIN
#define ledRed GPIO21
#define ledYellow GPIO13
#define ledGreen GPIO14

#define glowTimeRed 10
#define glowTimeYellow 2
#define glowTimeGreen 4

#define sleep 500
#define mill 1000000

uint32_t clickOk = 0;
uint32_t countEnable = 0;
uint32_t goEnable = 0;

xtimer_ticks32_t tickRed = {0};
xtimer_ticks32_t tickYellow = {0};
xtimer_ticks32_t tickGreen = {0};
xtimer_ticks32_t tickButton = {0};

bool isRed = false;
bool isYellow = false;
bool isGreen = false;
bool needEnableGreen = false;

void enableRed(void){
    tickRed = xtimer_now();
    isRed = true;
    isYellow = false;
    isGreen = false;
    needEnableGreen = false;
    do{
        gpio_clear(ledYellow);
        gpio_clear(ledGreen);
        gpio_set(ledRed);
        if(needEnableGreen){
            break;
        }
    }while(xtimer_now() - tickRed < glowTimeRed * mill);
}

void enableYellow(void){
    tickYellow = xtimer_now();
    isRed = true;
    isYellow = true;
    isGreen = false;
    do{
        gpio_clear(ledGreen);
        gpio_set(ledYellow);
    }while(xtimer_now() - tickYellow < glowTimeYellow * mill);
}

void enableGreen(void){
    tickGreen = xtimer_now();
    isRed = false;
    isYellow = false;
    isGreen = true;
    do{
        gpio_clear(ledRed);
        gpio_clear(ledYellow);
        gpio_set(ledGreen);
    }while(xtimer_now() - tickGreen < glowTimeGreen * mill);

    //мигание перед включением красного
    for(uint8_t i = 0; i != 4; ++i){
        gpio_set(ledGreen);
        xtimer_msleep(500);
        gpio_clear(ledGreen);
        xtimer_msleep(500);
    }
}

void blinkLed1(void* a){
    (void) a;
    tickButton = xtimer_now();

    if(isRed){
        if(tickButton - tickRed < (glowTimeRed / 2) * mill){
            needEnableGreen = true;
        }
    }
    atomic_store_u32(&goEnable, 1);
    gpio_irq_disable(btn);
}

int main(void) {
    gpio_init_int(btn, GPIO_IN_PU, GPIO_FALLING, blinkLed1, NULL);
    gpio_init(ledRed, GPIO_OUT);
    gpio_init(ledYellow, GPIO_OUT);
    gpio_init(ledGreen, GPIO_OUT);
    while(true){
        
        if(atomic_load_u32(&goEnable) == 1){
            atomic_store_u32(&goEnable, 0);
            xtimer_msleep(sleep);
            gpio_irq_enable(btn); 
        }
        else{
            enableRed();
            enableYellow();
            enableGreen();
        }
    }
    return 0;
}
