#include "tm1638.h"
#include "main.h"
#include "delay.h"
// ????????? (0-9)
const uint8_t TM1638_LED[] = {
    0x3F, // 0
    0x06, // 1
    0x5B, // 2
    0x4F, // 3
    0x66, // 4
    0x6D, // 5
    0x7D, // 6
    0x07, // 7
    0x7F, // 8
    0x6F, // 9
    0x77, // A
    0x7C, // b
    0x39, // C
    0x5E, // d
    0x79, // E
    0x71  // F
};

// ?????????,????
const uint8_t TM1638_LED_P[] = {
    0xBF, // 0.
    0x86, // 1.
    0xDB, // 2.
    0xCF, // 3.
    0xE6, // 4.
    0xED, // 5.
    0xFD, // 6.
    0x87, // 7.
    0xFF, // 8.
    0xEF, // 9.
    0xF7, // A.
    0xFC, // b.
    0xB9, // C.
    0xDE, // d.
    0xF9, // E.
    0xF1  // F.
};


// TM1638?????
void TM1638_WriteData(uint8_t data)
{
    for(uint8_t i = 0; i < 8; i++)
    {
        TM1638_CLK_L();
        delay_us(2);
        
        if(data & 0x01)
            TM1638_DIO_H();
        else
            TM1638_DIO_L();
            
        delay_us(2);
        TM1638_CLK_H();
        delay_us(2);
        
        data >>= 1;
    }
}

// TM1638?????????
void TM1638_WriteAddressData(uint8_t addr, uint8_t data)
{
    TM1638_STB_L();
    TM1638_WriteData(addr); // ??
    TM1638_WriteData(data); // ??
    TM1638_STB_H();
}

// TM1638??????????????
void TM1638_Tube(uint8_t serial, uint8_t num, TubePoint point)
{
    TM1638_STB_L();
    TM1638_WriteData(0x44); // ????,????,?????????
    TM1638_STB_H();
    
    if(point == Point)  // ????
    {
        TM1638_WriteAddressData(0xC0 + 2 * (serial - 1), TM1638_LED_P[num]);
    }
    else  // ?????
    {
        TM1638_WriteAddressData(0xC0 + 2 * (serial - 1), TM1638_LED[num]);
    }
}

// TM1638?????????
void TM1638_TubeOff(uint8_t serial)
{
    TM1638_STB_L();
    TM1638_WriteData(0x44); // ????,????,?????????
    TM1638_STB_H();
    
    TM1638_WriteAddressData(0xC0 + 2 * (serial - 1), 0x00); // ?????
}

// TM1638??LED???num???state??
void TM1638_Light(uint8_t num, LightState state)
{
    TM1638_STB_L();
    TM1638_WriteData(0x44); // ????,????,?????????
    TM1638_STB_H();
    
    if(state == LightOn)
    {
        TM1638_WriteAddressData(0xC0 + 2 * (num - 1) + 1, 0x01); // ?num???
    }
    else
    {
        TM1638_WriteAddressData(0xC0 + 2 * (num - 1) + 1, 0x00); // ?num???
    }
}

// TM1638?????
uint8_t TM1638_Read(void)
{
    uint8_t i, temp = 0;
    
    // ??DIO???
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = TM1638_DIO_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(TM1638_DIO_GPIO_Port, &GPIO_InitStruct);
    
    for(i = 0; i < 8; i++)
    {
        temp >>= 1;
        TM1638_CLK_L();
        delay_us(2);
        
        if(HAL_GPIO_ReadPin(TM1638_DIO_GPIO_Port, TM1638_DIO_Pin))
            temp |= 0x80;
            
        TM1638_CLK_H();
        delay_us(2);
    }
    
    // ??DIO???
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(TM1638_DIO_GPIO_Port, &GPIO_InitStruct);
    
    return temp;
}

// TM1638???????
uint8_t TM1638_ReadKey(void)
{
    uint8_t c[4], i, key_value = 0;
    
    TM1638_STB_L();
    TM1638_WriteData(0x42);  // ????,??????,?????
    
    for(i = 0; i < 4; i++)
        c[i] = TM1638_Read();  // ????
    
    TM1638_STB_H();
    
    for(i = 0; i < 4; i++)
    {
        if(c[i] != 0)
        {
            key_value = 2 * i + (c[i] + 14) / 15;
            key_value = (key_value + 7 * (1 - key_value % 2) + 1) / 2;  // ?????(1-8)
            break;
        }
    }
    return key_value;
}

// TM1638?????
void TM1638_Init(void)
{
    uint8_t i;
    
    // ?????CubeMX????,???????????
    TM1638_STB_H();
    TM1638_CLK_H();
    TM1638_DIO_H();
    delay_us(10);
    
    TM1638_STB_L();
    TM1638_WriteData(0x44); // ????,????,?????????
    TM1638_STB_H();
    
    TM1638_STB_L();
    TM1638_WriteData(0x8F); // ???,????
    TM1638_STB_H();
    
    // ??????
    for(i = 0; i < 16; i++)
    {
        TM1638_WriteAddressData(0xC0 + i, 0x00);
    }
}

// ???????(???????)
void TM1638_DisplayTimeDate(uint8_t month, uint8_t day, uint8_t hour, uint8_t minute, uint8_t show_colon)
{
    uint8_t digits[8];
    
    // ????
    digits[0] = month / 10;     // ???
    digits[1] = month % 10;     // ???
    digits[2] = day / 10;       // ???
    digits[3] = day % 10;       // ???
    digits[4] = hour / 10;      // ???
    digits[5] = hour % 10;      // ???
    digits[6] = minute / 10;    // ???
    digits[7] = minute % 10;    // ???
    
    // ??????
    for(uint8_t i = 0; i < 8; i++)
    {
        // ?2?(?????)?????
        if(i == 1)
        {
            TM1638_Tube(i + 1, digits[i], Point);
        }
        // ?6?(???????)??show_colon??????
        else if(i == 5)
        {
            if(show_colon)
            {
                TM1638_Tube(i + 1, digits[i], Point);
            }
            else
            {
                TM1638_Tube(i + 1, digits[i], NoPoint);
            }
        }
        else
        {
            TM1638_Tube(i + 1, digits[i], NoPoint);
        }
    }
}