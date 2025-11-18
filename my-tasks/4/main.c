//https://ru.wikipedia.org/wiki/Азбука_Морзе

#include <stdio.h>
#include <string.h>
#include "board.h"
#include "periph/gpio.h"
#include "xtimer.h"

#define led LED0_PIN

int timeOnePoint = 100;

const int timeOneDash = 300;
const int timeOneLetter = 300;

void blinkLed(int delayMs){
    gpio_set(led);
    xtimer_msleep(delayMs);
    gpio_clear(led);
    xtimer_msleep(delayMs);
}

int main(void) {

    gpio_init(LED0_PIN, GPIO_OUT);

    char keyLetter[26] = {'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z'};
    char valueLetter[26][6] = {"*-", "-***", "-*-*", "-**", "*", "***-*", "--*", "***", "***", "*---", "-*-", "*-***", "--", "-*", "---", "*--*", "--*-", "*-*", "***", "-", "***-", "***-", "*--", "-***-", "-*--", "--***"};

    const char* myText = "hello";
    char sequence[50][10] = {0};

    for(size_t i = 0; i != strlen(myText); ++i){
        for(size_t j = 0; j != 26; ++j){
            if((char)myText[i] == (char)keyLetter[j]){
                strncpy(sequence[i], valueLetter[j], strlen(valueLetter[j]));
                break;
            }
        }
    }

    for(size_t i = 0; i != strlen(myText); ++i){
        printf("\r\nseq: %s\r\n", sequence[i]);
        for(size_t j = 0; j != strlen(sequence[i]); ++j){
            if(sequence[i][j] == '*'){
                blinkLed(timeOnePoint);
            }
            if(sequence[i][j] == '-'){
                blinkLed(timeOneDash);
            }
        }
        xtimer_msleep(timeOneLetter);
    }

    return 0;
}
