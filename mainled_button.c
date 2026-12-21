#include <stdint.h>
#include "stm32f4xx.h"

int main(void)
{
    /* 1. Enable clocks for GPIOA and GPIOC */
    RCC->AHB1ENR |= (1U << 0U) | (1U << 2U);

    /* 2. PC13 as Input (MODER13 = 00) */
    GPIOC->MODER &= ~(3U << (13U * 2U));
	
	 // GPIOC->MODER &= ~(3U << (3U * 2U));
	  //GPIOC->MODER |= (1U << (3U * 2U)); // pc3 as output  external led 

    // 3. PA5 as Output (MODER5 = 01) */
   GPIOA->MODER &= ~(3U << (5U * 2U));
    GPIOA->MODER |=  (1U << (5U * 2U));

    while (1)
    {
        if ((GPIOC->IDR & (1U << 13U)) == 0U)
        {
            GPIOA->BSRR = (1U << 5U);            /* LED ON */
            for ( volatile uint32_t i = 0; i < 6200000; i++) { }
        }
        else
        {
            GPIOA->BSRR = (1U << (5U + 16U));    /* LED OFF */
        }
    }
}
//with debounce 

/* #include <stdint.h>
#include "stm32f4xx.h"

#define LED_PIN   5U   PA5 -> LD2 
#define BTN_PIN   13U   PC13 -> B1 (active-low: 0 = pressed, 1 = released) 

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

//static uint8_t is_button_pressed(void)
{
    // PC13 reads 0 when B1 is pressed (active-low)
    if ((GPIOC->IDR & (1U << BTN_PIN)) == 0U)
    {
        return 1U;
    }
    else
    {
        return 0U;
    }
}
 */




    /* int main(void)
{
    volatile uint32_t press_count = 0U;
    uint8_t led_on = 0U;

    // 1. Enable clocks for GPIOA (bit 0) and GPIOC (bit 2) 
    RCC->AHB1ENR |= (1U << 0U) | (1U << 2U);

    // 2. Configure PA5 as General Purpose Output (MODER5 = 01) 
    GPIOA->MODER &= ~(3U << (LED_PIN * 2U));
    GPIOA->MODER |=  (1U << (LED_PIN * 2U));

   // 3. Configure PC13 as Input (MODER13 = 00) 
    GPIOC->MODER &= ~(3U << (BTN_PIN * 2U));

    //Start with LED OFF 
    GPIOA->BSRR = (1U << (LED_PIN + 16U));

    while (1)
    {
        //Step 1: Check if button is pressed 
        if (is_button_pressed() == 1U)
        {
             //Step 2: Wait for mechanical bounce to settle 
            simple_delay_ms(20U);

             //Step 3: Check again to confirm a genuine press 
            if (is_button_pressed() == 1U)
            {
                press_count++;

               // Toggle LED state using simple if / else 
                if (led_on == 0U)
                {
                    led_on = 1U;
                    GPIOA->BSRR = (1U << LED_PIN);          // Turn LED ON 
                }
                else
                {
                    led_on = 0U;
                    GPIOA->BSRR = (1U << (LED_PIN + 16U));  // Turn LED OFF 
                }

                //Step 4: Wait until the user releases the button 
                while (is_button_pressed() == 1U)
                {
                }

                // Step 5: Wait for release bounce to settle 
                simple_delay_ms(20U);
            }
        }
    }
}*/