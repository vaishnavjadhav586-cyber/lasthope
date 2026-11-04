#include "newgpio.h" // ? Fixed to straight double quotes

void Systemwakeup(void) 
{ 
    // 1. Wake up Port A clock 
    RCC->AHB1ENR |= (1U << 0); 
 
    // 2. Configure PA5 as an output (Clear bits 11:10, then set to 01) 
    GPIOA->MODER &= ~(3U << (5 * 2)); 
    GPIOA->MODER |=  (1U << (5 * 2)); 
} 
 
void LEDblink(void) { 
    while (1) { 
        // 3. Turn LED ON 
        GPIOA->BSRR = (1U << 5); 
        for (volatile int i = 0; i < 200000; i++); // Delay 
 
        // 4. Turn LED OFF 
        GPIOA->BSRR = (1U << (5 + 16)); 
        for (volatile int i = 0; i < 200000; i++); // Delay 
    } 
}