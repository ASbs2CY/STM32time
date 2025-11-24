#include "delay.h"

/**
  * @brief ?????
  * @param us: ???
  * @retval None
  */
void delay_us(uint32_t us)
{
    uint32_t delay = us * (SystemCoreClock / 1000000) / 7;
    while(delay--)
    {
        __NOP();
    }
}

/**
  * @brief ?????
  * @param ms: ???
  * @retval None
  */
void delay_ms(uint32_t ms)
{
    while(ms--)
    {
        delay_us(1000);
    }
}