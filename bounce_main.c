#include <stdint.h>
#include "stm32f4xx.h"

#define BTN_PIN   13U  /* PC13 -> B1 (active-low: 0 = pressed, 1 = released) */

static void simple_delay_ms(volatile uint32_t ms)
{
    while (ms > 0U)
    {
        for (volatile uint32_t i = 0U; i < 2000U; i++)
        {
            __NOP();
        }
        ms--;
    }
}

static uint8_t is_button_pressed(void)
{
    if ((GPIOC->IDR & (1U << BTN_PIN)) == 0U)
    {
        return 1U;
    }
    else
    {
        return 0U;
    }
}

int main(void)
{
    volatile static uint32_t count = 0U;

    /* 1. Enable GPIOC clock (AHB1ENR bit 2) */
    RCC->AHB1ENR |= (1U << 2U);

    /* 2. Configure PC13 as Input (MODER13 = 00) */
    GPIOC->MODER &= ~(3U << (BTN_PIN * 2U));

    while (1)
    {
        if (is_button_pressed() == 1U)
        {
          // simple_delay_ms(20U);

            //if (is_button_pressed() == 1U)
           // {
                count++;

                /* Wait until button is released */
               while (is_button_pressed() == 1U)
               {
               }     //WHILE + DEBOUNCE SEE COUNT correct 

               simple_delay_ms(20U);
            }
        }
    }
