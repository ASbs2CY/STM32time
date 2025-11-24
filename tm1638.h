#ifndef __TM1638_H
#define __TM1638_H

#include "main.h"

// ????
#define TM1638_STB_Pin GPIO_PIN_9
#define TM1638_STB_GPIO_Port GPIOC
#define TM1638_CLK_Pin GPIO_PIN_10
#define TM1638_CLK_GPIO_Port GPIOC
#define TM1638_DIO_Pin GPIO_PIN_11
#define TM1638_DIO_GPIO_Port GPIOC

// ???
#define TM1638_STB_H()    HAL_GPIO_WritePin(TM1638_STB_GPIO_Port, TM1638_STB_Pin, GPIO_PIN_SET)
#define TM1638_STB_L()    HAL_GPIO_WritePin(TM1638_STB_GPIO_Port, TM1638_STB_Pin, GPIO_PIN_RESET)
#define TM1638_CLK_H()    HAL_GPIO_WritePin(TM1638_CLK_GPIO_Port, TM1638_CLK_Pin, GPIO_PIN_SET)
#define TM1638_CLK_L()    HAL_GPIO_WritePin(TM1638_CLK_GPIO_Port, TM1638_CLK_Pin, GPIO_PIN_RESET)
#define TM1638_DIO_H()    HAL_GPIO_WritePin(TM1638_DIO_GPIO_Port, TM1638_DIO_Pin, GPIO_PIN_SET)
#define TM1638_DIO_L()    HAL_GPIO_WritePin(TM1638_DIO_GPIO_Port, TM1638_DIO_Pin, GPIO_PIN_RESET)

// ????
typedef enum {NoPoint = 0, Point = !NoPoint} TubePoint;
typedef enum {LightOff = 0, LightOn = !LightOff} LightState;

// ????
void TM1638_Init(void);
void TM1638_WriteData(uint8_t data);
void TM1638_WriteAddressData(uint8_t addr, uint8_t data);
void TM1638_Tube(uint8_t serial, uint8_t num, TubePoint point);
void TM1638_TubeOff(uint8_t serial);
void TM1638_Light(uint8_t num, LightState state);
uint8_t TM1638_Read(void);
uint8_t TM1638_ReadKey(void);
void TM1638_DisplayTimeDate(uint8_t month, uint8_t day, uint8_t hour, uint8_t minute, uint8_t show_colon);

#endif