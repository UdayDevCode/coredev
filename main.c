#include <stdint.h>

/* Register definitions for STM32F407 */
#define PERIPH_BASE           0x40000000UL
#define AHB1PERIPH_BASE       (PERIPH_BASE + 0x00020000UL)

#define RCC_BASE              (AHB1PERIPH_BASE + 0x3800UL)
#define GPIOD_BASE            (AHB1PERIPH_BASE + 0x0C00UL)

#define RCC_AHB1ENR           (*(volatile uint32_t *)(RCC_BASE + 0x30))
#define GPIOD_MODER           (*(volatile uint32_t *)(GPIOD_BASE + 0x00))
#define GPIOD_ODR             (*(volatile uint32_t *)(GPIOD_BASE + 0x14))

/* Simple software delay */
static void delay(volatile uint32_t count)
{
    while (count--) {
        __asm__("nop");
    }
}

int main(void)
{
    /* Enable GPIOD clock (bit 3) */
    RCC_AHB1ENR |= (1U << 3);

    /* Configure PD12 as General purpose output (bits 25:24 = 01) */
    GPIOD_MODER &= ~(3U << (12 * 2));   // clear
    GPIOD_MODER |=  (1U << (12 * 2));   // set to output

    while (1) {
        GPIOD_ODR ^= (1U << 12);        // Toggle green LED (PD12)
        delay(800000);                  // Rough delay (works under Renode)
    }
}