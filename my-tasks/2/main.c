#include <stdio.h>
#include <string.h>
#include "board.h"
#include "periph/gpio.h"
#include "xtimer.h"
#include "atomic_utils.h"

#define btn1 GPIO2
#define btn2 GPIO14
#define btn3 GPIO21
#define btn4 GPIO13

#define led LED0_PIN

#define sleep 500

#define mill 1000000

uint32_t clickOk = 0;
uint32_t countEnable = 0;
uint32_t goEnable = 0;

xtimer_ticks32_t myTimerTick = {0};

char password[4] = {'1', '2', '3', '4'};
char expression[4] = {0};
uint32_t goodCount = 0;

void blinkLed1(void* a){
    (void) a;
    myTimerTick = xtimer_now();
    char* one = "1";
    for(size_t i = 0; i != strlen(password); ++i){
        if(strlen(expression) == i && strlen(expression) < strlen(password) + 1){
            strncpy(expression, strcat(expression, one), strlen(expression) + 1);
            break;
        }
    }
    if(strlen(expression) == strlen(password)){
        for(size_t i = 0; i != strlen(password); ++i){
            if(expression[i] == password[i]){
                atomic_store_u32(&goodCount, ++goodCount);
            }
            else{
                atomic_store_u32(&goodCount, 0);
            }
        }
    }
    if(strlen(expression) == strlen(password)){
        if(atomic_load_u32(&goodCount) == strlen(password)){
            printf("\r\nThe password is correct\r\n");
            atomic_store_u32(&clickOk, ++countEnable);
            strcpy(expression, "");
            atomic_store_u32(&goodCount, 0);
        }
        else{
            printf("\r\nThe password is incorrect\r\n");
            strcpy(expression, "");
            atomic_store_u32(&goodCount, 0);
        }
    }
    atomic_store_u32(&goEnable, 1);
    gpio_irq_disable(btn1);
}
void blinkLed2(void* a){
    (void) a;
    myTimerTick = xtimer_now();
    char* one = "2";
    for(size_t i = 0; i != strlen(password); ++i){
        if(strlen(expression) == i && strlen(expression) < strlen(password) + 1){
            strncpy(expression, strcat(expression, one), strlen(expression) + 1);
            break;
        }
    }
    if(strlen(expression) == strlen(password)){
        for(size_t i = 0; i != strlen(password); ++i){
            if(expression[i] == password[i]){
                atomic_store_u32(&goodCount, ++goodCount);
            }
            else{
                atomic_store_u32(&goodCount, 0);
            }
        }
    }
    if(strlen(expression) == strlen(password)){
        if(atomic_load_u32(&goodCount) == strlen(password)){
            printf("\r\nThe password is correct\r\n");
            atomic_store_u32(&clickOk, ++countEnable);
            strcpy(expression, "");
            atomic_store_u32(&goodCount, 0);
        }
        else{
            printf("\r\nThe password is incorrect\r\n");
            strcpy(expression, "");
            atomic_store_u32(&goodCount, 0);
        }
    }
    atomic_store_u32(&goEnable, 1);
    gpio_irq_disable(btn2);
}
void blinkLed3(void* a){
    (void) a;
    myTimerTick = xtimer_now();
    char* one = "3";
    for(size_t i = 0; i != strlen(password); ++i){
        if(strlen(expression) == i && strlen(expression) < strlen(password) + 1){
            strncpy(expression, strcat(expression, one), strlen(expression) + 1);
            break;
        }
    }

    if(strlen(expression) == strlen(password)){
        for(size_t i = 0; i != strlen(password); ++i){
            if(expression[i] == password[i]){
                atomic_store_u32(&goodCount, ++goodCount);
            }
            else{
                atomic_store_u32(&goodCount, 0);
            }
        }
    }

    if(strlen(expression) == strlen(password)){
        if(atomic_load_u32(&goodCount) == strlen(password)){
            printf("\r\nThe password is correct\r\n");
            atomic_store_u32(&clickOk, ++countEnable);
            strcpy(expression, "");
            atomic_store_u32(&goodCount, 0);
        }
        else{
            printf("\r\nThe password is incorrect\r\n");
            strcpy(expression, "");
            atomic_store_u32(&goodCount, 0);
        }
    }
    atomic_store_u32(&goEnable, 1);
    gpio_irq_disable(btn3);
}
void blinkLed4(void* a){
    (void) a;
    myTimerTick = xtimer_now();
    char* one = "4";
    for(size_t i = 0; i != strlen(password); ++i){
        if(strlen(expression) == i && strlen(expression) < strlen(password) + 1){
            strncpy(expression, strcat(expression, one), strlen(expression) + 1);
            break;
        }
    }
    if(strlen(expression) == strlen(password)){
        for(size_t i = 0; i != strlen(password); ++i){
            if(expression[i] == password[i]){
                atomic_store_u32(&goodCount, ++goodCount);
            }
            else{
                atomic_store_u32(&goodCount, 0);
            }
        }
    }

    if(strlen(expression) == strlen(password)){
        if(atomic_load_u32(&goodCount) == strlen(password)){
            printf("\r\nThe password is correct\r\n");
            atomic_store_u32(&clickOk, ++countEnable);
            strcpy(expression, "");
            atomic_store_u32(&goodCount, 0);
        }
        else{
            printf("\r\nThe password is incorrect\r\n");
            strcpy(expression, "");
            atomic_store_u32(&goodCount, 0);
        }
    }
    atomic_store_u32(&goEnable, 1);
    gpio_irq_disable(btn4);
}
int main(void) {
    gpio_init_int(btn1, GPIO_IN_PU, GPIO_FALLING, blinkLed1, NULL);
    gpio_init_int(btn2, GPIO_IN_PU, GPIO_FALLING, blinkLed2, NULL);
    gpio_init_int(btn3, GPIO_IN_PU, GPIO_FALLING, blinkLed3, NULL);
    gpio_init_int(btn4, GPIO_IN_PU, GPIO_FALLING, blinkLed4, NULL);

    printf("\r\nEnter your password...\r\n");
    while(true){
        if(atomic_load_u32(&clickOk) % 2 == 1){
            gpio_set(led);
        }
        if(atomic_load_u32(&clickOk) % 2 == 0){
            gpio_clear(led); 
        }
        if(atomic_load_u32(&goEnable) == 1){
            atomic_store_u32(&goEnable, 0);
            xtimer_msleep(sleep);
            gpio_irq_enable(btn1); 
            gpio_irq_enable(btn2); 
            gpio_irq_enable(btn3); 
            gpio_irq_enable(btn4);
        }
        if(xtimer_now() - myTimerTick > 2.5 * mill){
            strcpy(expression, "");
            atomic_store_u32(&goodCount, 0);
        }

        xtimer_msleep(300);
    }

    return 0;
}
