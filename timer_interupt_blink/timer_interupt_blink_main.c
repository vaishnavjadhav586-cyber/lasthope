#include "stm32f4xx.h"

volatile uint32_t g_blink_flag = 0;   // Sticky note shared between ISR and main()

// Setup Green LED (LD2 on PA5) as Output
void led_init(void) {
    RCC->AHB1ENR |= (1U << 0);        // Turn on GPIOA clock
    GPIOA->MODER &= ~(3U << 10);      // Clear PA5 mode bits [11:10]
    GPIOA->MODER |=  (1U << 10);      // Set PA5 to Output mode (01)
}

// Setup TIM2 to ring an interrupt every 1 second (at 84 MHz)
void tim2_init_1hz(void) {
    RCC->APB1ENR |= (1U << 0);        // 1. Turn on TIM2 clock (84 MHz)
    (void)RCC->APB1ENR;

    TIM2->CR1 |= (1U << 2);           // 2. URS = 1 (only real overflow sets flag)
    TIM2->PSC  = 8399;                // 3. 84 MHz / 8400 = 10 kHz (100 us tick)
    TIM2->ARR  = 9999;                // 4. 10,000 ticks = 1.000 second
    TIM2->EGR |= (1U << 0);           // 5. UG = 1 (load PSC & ARR immediately)
    TIM2->SR   = 0;                   //    Start with clean flags

    TIM2->DIER |= (1U << 0);          // 6. UIE = 1 (enable TIM2 alarm wire)
    NVIC_SetPriority(TIM2_IRQn, 2);   // 7. Give TIM2 priority level 2
    NVIC_EnableIRQ(TIM2_IRQn);        // 8. Turn ON doorbell in NVIC

    TIM2->CR1 |= (1U << 0);           // 9. CEN = 1 (Start counting!)
}

// Hardware automatically jumps here every 1 second!
void TIM2_IRQHandler(void) {
    if (TIM2->SR & (1U << 0)) {       // Check if UIF alarm fired
        TIM2->SR = ~(1U << 0);        // Turn off UIF alarm (write 0 to clear)
        __DSB();                      // Wait 1 cycle so clear finishes
        g_blink_flag = 1;             // Leave sticky note for main()
    }
}
void clock_init_84mhz(void) {
    FLASH->ACR = (2U << 0) | (1U << 8) | (1U << 9) | (1U << 10);
    while ((FLASH->ACR & 0x7U) != 2U) {}

    RCC->APB1ENR |= (1U << 28);
    (void)RCC->APB1ENR;
    PWR->CR &= ~(3U << 14);
    PWR->CR |=  (2U << 14);

    RCC->CR |= (1U << 0);
    while (!(RCC->CR & (1U << 1))) {}

    RCC->CR &= ~(1U << 24);
    while (RCC->CR & (1U << 25)) {}

    RCC->PLLCFGR = (16U << 0) | (336U << 6) | (1U << 16) | (0U << 22) | (7U << 24);

    RCC->CR |= (1U << 24);
    while (!(RCC->CR & (1U << 25))) {}

    RCC->CFGR &= ~((0xFU << 4) | (7U << 10) | (7U << 13));
    RCC->CFGR |=  (4U << 10);                      // APB1 = /2 (42 MHz), Timers = 84 MHz

    RCC->CFGR &= ~(3U << 0);
    RCC->CFGR |=  (2U << 0);
    while (((RCC->CFGR >> 2) & 3U) != 2U) {}

    SystemCoreClock = 84000000U;
}

int main(void) {
    clock_init_84mhz();               // Boost CPU & Timers to 84 MHz
    led_init();                       // Setup PA5 green LED
    tim2_init_1hz();                  // Start 1-second timer interrupt

    while (1) {
        // CPU is free to do other jobs here!
        if (g_blink_flag == 1) {      // Check sticky note
            g_blink_flag = 0;         // Erase sticky note
            GPIOA->ODR ^= (1U << 5);  // Toggle green LED on PA5
        }
    }
}
