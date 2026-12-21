#include "stm32f4xx.h"
#include <stdio.h>

void usart2_init(uint32_t pclk1_hz) {
    // 1. Enable GPIOA (AHB1ENR bit 0) and USART2 (APB1ENR bit 17)
    RCC->AHB1ENR  |= (1U << 0);
    RCC->APB1ENR  |= (1U << 17);
    (void)RCC->APB1ENR;  // Dummy read so clock enable settles before register writes

    // 2. Set PA2 and PA3 to Alternate Function mode (MODER = 10 binary)
    GPIOA->MODER &= ~((3U << 4) | (3U << 6));  // Clear bits [5:4] (PA2) and [7:6] (PA3)
    GPIOA->MODER |=  ((2U << 4) | (2U << 6));  // Set 10 (AF mode) for PA2 and PA3

    // Select AF7 (0111 binary) for PA2 (AFR[0] bits [11:8]) and PA3 (AFR[0] bits [15:12])
    GPIOA->AFR[0] &= ~((0xFU << 8) | (0xFU << 12));
    GPIOA->AFR[0] |=  ((7U << 8) | (7U << 12));

    // 3. Set baud rate to 115200 (16,000,000 / 115,200 = 138.88 -> 139)
    USART2->BRR = (pclk1_hz + 57600U) / 115200U;

    // 4. Enable Transmitter (TE = bit 3), Receiver (RE = bit 2), and USART (UE = bit 13)
    USART2->CR1 = (1U << 3) | (1U << 2) | (1U << 13);
}

// 5. Redirect printf() to USART2 (works because Use MicroLIB is checked)
int fputc(int ch, FILE *f) {
    (void)f;
    while (!(USART2->SR & (1U << 7))) {
        // Wait until TXE (Transmit Data Register Empty, bit 7) is 1
    }
    USART2->DR = (uint8_t)ch;
    return ch;
}

int main(void) {
    usart2_init(16000000U);  // Pass 16000000U at default HSI; change to 42000000U after 84 MHz PLL setup

    printf("NUCLEO-F401RE vaishnav USART2 Ready!\r\n");

    while (1) {
    }
}
