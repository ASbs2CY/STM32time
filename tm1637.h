#ifndef __TM1637_H
#define __TM1637_H

#include "main.h"

// ???? - ????????
#define TM1637_CLK_Pin GPIO_PIN_5
#define TM1637_CLK_GPIO_Port GPIOB
#define TM1637_SDA_Pin GPIO_PIN_4
#define TM1637_SDA_GPIO_Port GPIOB

#define TM1637_CLK_H()    HAL_GPIO_WritePin(TM1637_CLK_GPIO_Port, TM1637_CLK_Pin, GPIO_PIN_SET)
#define TM1637_CLK_L()    HAL_GPIO_WritePin(TM1637_CLK_GPIO_Port, TM1637_CLK_Pin, GPIO_PIN_RESET)
#define TM1637_SDA_H()    HAL_GPIO_WritePin(TM1637_SDA_GPIO_Port, TM1637_SDA_Pin, GPIO_PIN_SET)
#define TM1637_SDA_L()    HAL_GPIO_WritePin(TM1637_SDA_GPIO_Port, TM1637_SDA_Pin, GPIO_PIN_RESET)

void TM1637_Init(void);
void TM1637_DisplayNumber(uint16_t number);

#endif