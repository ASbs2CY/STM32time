#include "tm1637.h"
#include "main.h"

const unsigned char SEGMENT_CODE[] = {0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x07,0x7f,0x6f,0x77,0x7C,0x39,0x5E,0x79,0x71};

// ?????????(??????)
static void delay_us(uint32_t us)
{
    uint32_t delay = us * (SystemCoreClock / 1000000) / 10;
    while(delay--)
    {
        __NOP();
    }
}

// TM1637????
static void TM1637_START(void)
{
    TM1637_CLK_H();
    delay_us(5);
    TM1637_SDA_H();
    delay_us(5);
    TM1637_SDA_L();
    delay_us(5);
    TM1637_CLK_L();
    delay_us(5);
}

// TM1637????
static void TM1637_STOP(void)
{
    TM1637_CLK_L();
    delay_us(5);
    TM1637_SDA_L();
    delay_us(5);
    TM1637_CLK_H();
    delay_us(5);
    TM1637_SDA_H();
    delay_us(5);
}

// TM1637?????
static void TM1637_WRITE_BYTE_DATA(unsigned char mydata)
{
    unsigned char i;

    for(i = 0; i < 8; i++)
    {
        TM1637_CLK_L();
        delay_us(5);
        
        if(mydata & 0x01)
        {
            TM1637_SDA_H();
        }
        else
        {
            TM1637_SDA_L();
        }
        
        delay_us(5);
        TM1637_CLK_H();
        delay_us(5);
        mydata >>= 1;
    }

    TM1637_CLK_L();
    delay_us(5);
}

// TM1637????
static void TM1637_CHECK_ack(void)
{
    TM1637_CLK_L();
    delay_us(5);

    // ??SDA????????
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = TM1637_SDA_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(TM1637_SDA_GPIO_Port, &GPIO_InitStruct);
    
    // ????
    while(HAL_GPIO_ReadPin(TM1637_SDA_GPIO_Port, TM1637_SDA_Pin) == 1)
    {
        // ????
    }
    
    // ??SDA???
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(TM1637_SDA_GPIO_Port, &GPIO_InitStruct);
    
    TM1637_CLK_H();
    delay_us(5);
    TM1637_CLK_L();
    delay_us(5);
}

// TM1637?????????
static void TM1637_WRITE_DISPLAY_BYTE_FIX_ADDRESS(unsigned char addr, unsigned char my_data)
{
    unsigned char get_segment = 0;
    
    // ??????:??????
    TM1637_START();
    TM1637_WRITE_BYTE_DATA(0x40);
    TM1637_CHECK_ack();
    TM1637_STOP();
    
    // ???????????
    TM1637_START();
    TM1637_WRITE_BYTE_DATA(0xC0 + addr);
    TM1637_CHECK_ack();
    
    get_segment = SEGMENT_CODE[my_data];
    TM1637_WRITE_BYTE_DATA(get_segment); // ??????
    TM1637_CHECK_ack();
    TM1637_STOP();
    
    // ????:???
    TM1637_START();
    TM1637_WRITE_BYTE_DATA(0x8F); // ???,????
    TM1637_STOP();
}

// TM1637???
void TM1637_Init(void)
{
    // ?????CubeMX????,???????????
    TM1637_CLK_H();
    TM1637_SDA_H();
    delay_us(10);
}

// ??4???
void TM1637_DisplayNumber(uint16_t number)
{
    uint8_t digits[4];
    
    // ??????
    digits[0] = number / 1000;
    digits[1] = (number / 100) % 10;
    digits[2] = (number / 10) % 10;
    digits[3] = number % 10;
    
    // ??4???
    TM1637_WRITE_DISPLAY_BYTE_FIX_ADDRESS(0, digits[0]);
    TM1637_WRITE_DISPLAY_BYTE_FIX_ADDRESS(1, digits[1]);
    TM1637_WRITE_DISPLAY_BYTE_FIX_ADDRESS(2, digits[2]);
    TM1637_WRITE_DISPLAY_BYTE_FIX_ADDRESS(3, digits[3]);
}