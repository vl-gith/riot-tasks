#include <stdio.h>
#include <string.h>
#include "board.h"
#include "periph/gpio.h"
#include "xtimer.h"
#include "atomic_utils.h"

#define btn BUTTON0_PIN

uint32_t global = 0;
const int globalConst;
static int globalStatic;
static const int globalStaticConst;

void cb(void* a){
    (void) a;
    int cbVar;
    const int cbConstVar;
    static const int cbStaticConstVar;

    printf("\r\n- callback: int local: %p\r\n", &cbVar);
    printf("\r\n- callback: int const local: %p\r\n", &cbConstVar);
    printf("\r\n- callback: int static const local: %p\r\n", &cbStaticConstVar);

    atomic_store_u32(&global, 1);
    gpio_irq_disable(btn);
}
int main(void) {
    gpio_init_int(btn, GPIO_IN_PU, GPIO_FALLING, cb, NULL);

    int local;

    printf("\r\n1. int global: %p\r\n", &global);
    printf("\r\n2. int global const: %p\r\n", &globalConst);
    printf("\r\n3. int global static: %p\r\n", &globalStatic);
    printf("\r\n4. int global static const: %p\r\n", &globalStaticConst);
    printf("\r\n5. callback address: %p\r\n", &cb);
    printf("\r\n6. int local: %p\r\n", &local);
    
    while(true){
        if(atomic_load_u32(&global) == 1){
            xtimer_msleep(500);
            atomic_store_u32(&global, 0);
            gpio_irq_enable(btn);
        }
        else{
            xtimer_msleep(500);
        }
    }

    return 0;
}
