#include <stdio.h>
#include "board.h"
#include "periph/gpio.h"
#include "xtimer.h"
#include "atomic_utils.h"

#define mill 1000000

xtimer_ticks32_t myTimerTick = {0};
uint32_t clickOk = 0;
uint32_t enableOk = 0;
uint32_t irqOk = 0;

uint32_t frequencyBlink = mill + mill / 6;
bool isEnabled = false;
int countEnable = 0;
bool stateButton = false;

void blinkLed(void* arg){
    (void) arg;
    atomic_store_u32(&irqOk, 1);

    if(!gpio_read(BUTTON0_PIN)){
        myTimerTick = xtimer_now();
    }
    else{
        if(xtimer_now() - myTimerTick > 2.5 * mill){
            if(atomic_load_u32(&frequencyBlink) > mill / 4){
                atomic_store_u32(&frequencyBlink, frequencyBlink - mill / 6);
            }
            else{
                atomic_store_u32(&frequencyBlink, mill + mill / 6);
            }
        }
        else{
            countEnable++;
        }   
    }

    atomic_store_u32(&clickOk, countEnable);
    gpio_irq_disable(BUTTON0_PIN);
}

int main(void) {
    gpio_init(LED0_PIN, GPIO_OUT);
    gpio_init_int(BUTTON0_PIN, GPIO_IN_PU, GPIO_BOTH, blinkLed, "hello");
    
    while(true){
        if(atomic_load_u32(&enableOk) == 1){
            gpio_set(LED0_PIN);
            xtimer_usleep(atomic_load_u32(&frequencyBlink));
            gpio_clear(LED0_PIN);
            xtimer_usleep(atomic_load_u32(&frequencyBlink));
        }
        else{
            gpio_clear(LED0_PIN);
        }
        if(atomic_load_u32(&irqOk) == 1 && atomic_load_u32(&clickOk) % 2 == 1){
            atomic_store_u32(&enableOk, 1);
            xtimer_usleep(250);
            gpio_irq_enable(BUTTON0_PIN); 
            atomic_store_u32(&irqOk, 0);
        }
        if(atomic_load_u32(&irqOk) == 1 && atomic_load_u32(&clickOk) % 2 == 0){
            atomic_store_u32(&enableOk, 0);
            xtimer_usleep(250);
            gpio_irq_enable(BUTTON0_PIN); 
            atomic_store_u32(&irqOk, 0);
        }
    }
    return 0;
}
