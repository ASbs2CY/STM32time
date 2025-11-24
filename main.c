/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "rtc_manager.h"
#include "tm1637.h"
#include "tm1638.h"
#include <stdio.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define RTC_BACKUP_REG 0
#define DEBOUNCE_DELAY 300
#define LONG_PRESS_DELAY 500
#define MATRIX_DEBOUNCE_DELAY 20
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
RTC_HandleTypeDef hrtc;

/* USER CODE BEGIN PV */
// RTC??
RTC_TimeTypeDef currentTime;
RTC_DateTypeDef currentDate;

// ????
uint16_t display_year = 2025;
uint8_t display_month = 1;
uint8_t display_day = 1;
uint8_t display_hour = 12;
uint8_t display_minute = 0;
uint8_t display_second = 0;

// ??????
uint8_t last_key_state = 0;
uint32_t last_key_time = 0;
uint8_t edit_mode = 0;
uint8_t edit_position = 0;

// ??????(??)
uint32_t last_matrix_key1_time = 0;
uint32_t last_matrix_key4_time = 0;

// ????????
uint8_t time_colon_blink_state = 0;
uint32_t last_colon_blink_time = 0;

// ????????
uint8_t year_edit_mode = 0;
uint32_t last_year_edit_time = 0;

// ??????
uint32_t last_display_update = 0;
#define DISPLAY_UPDATE_INTERVAL 100

uint32_t last_backup_time = 0;
#define BACKUP_INTERVAL 5000 
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_RTC_Init(void);
/* USER CODE BEGIN PFP */
void BackupDomain_Init(void);
void Process_Keys(uint8_t key_value);
void Adjust_Value(uint8_t position);
void Process_Matrix_Keys(void);
uint8_t IsLeapYear(uint16_t year);
uint8_t GetDaysInMonth(uint16_t year, uint8_t month);
void ValidateDate(void);
void SaveToRTC(void);
void UpdateDisplayFromRTC(void);
void Matrix_Scan_Row(uint8_t row_pin);
uint8_t Matrix_Read_Column(uint8_t col_pin);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_RTC_Init();
  /* USER CODE BEGIN 2 */
// ???RTC???
RTC_Manager_Init();

// ???????
TM1638_Init();
TM1637_Init();

// ?RTC??????
uint8_t second_temp;  // ?????????
RTC_GetTime(&display_year, &display_month, &display_day, &display_hour, &display_minute, &second_temp);
display_second = second_temp;

// ????
TM1637_DisplayNumber(display_year);
HAL_Delay(100);
/* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    Process_Matrix_Keys();
    
    // ??TM1638??
    uint8_t key_value = TM1638_ReadKey();
    Process_Keys(key_value);
    
    // ????????,?RTC????
    if(!edit_mode && !year_edit_mode)
    {
      UpdateDisplayFromRTC();
    }
    
    // ????
    if(HAL_GetTick() - last_colon_blink_time > 500)
    {
      last_colon_blink_time = HAL_GetTick();
      time_colon_blink_state = !time_colon_blink_state;
    }
		
    if(HAL_GetTick() - last_backup_time > BACKUP_INTERVAL)
    {
        last_backup_time = HAL_GetTick();
        RTC_BackupCurrentTime();  // ????RTC??
    }
		
    // ??????,????
    if(HAL_GetTick() - last_display_update > DISPLAY_UPDATE_INTERVAL)
    {
      last_display_update = HAL_GetTick();
      
      // ????(TM1637)
      TM1637_DisplayNumber(display_year);
      
      // ??????(TM1638)
      TM1638_DisplayTimeDate(display_month, display_day, display_hour, display_minute, time_colon_blink_state);
    }
    
    // 5????????????
    if(edit_mode && (HAL_GetTick() - last_key_time > 5000))
    {
      edit_mode = 0;
      SaveToRTC(); // ???RTC
    }
    
    // ??????????
    if(year_edit_mode && (HAL_GetTick() - last_year_edit_time > 5000))
    {
      year_edit_mode = 0;
      SaveToRTC(); // ???RTC
    }
    
    HAL_Delay(50); // ????,??CPU??
    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE|RCC_OSCILLATORTYPE_LSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.LSEState = RCC_LSE_ON;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_RTC;
  PeriphClkInit.RTCClockSelection = RCC_RTCCLKSOURCE_LSE;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief RTC Initialization Function
  * @param None
  * @retval None
  */
static void MX_RTC_Init(void)
{

  /* USER CODE BEGIN RTC_Init 0 */

  /* USER CODE END RTC_Init 0 */

  RTC_TimeTypeDef sTime = {0};
  RTC_DateTypeDef DateToUpdate = {0};

  /* USER CODE BEGIN RTC_Init 1 */
 hrtc.Instance = RTC;
  hrtc.Init.AsynchPrediv = RTC_AUTO_1_SECOND;
  hrtc.Init.OutPut = RTC_OUTPUTSOURCE_ALARM;
  
  if (HAL_RTC_Init(&hrtc) != HAL_OK)
  {
    Error_Handler();
  }
  return;       
  /* USER CODE END RTC_Init 1 */

  /** Initialize RTC Only
  */
   hrtc.Instance = RTC;
  hrtc.Init.AsynchPrediv = RTC_AUTO_1_SECOND;
  hrtc.Init.OutPut = RTC_OUTPUTSOURCE_ALARM;
  if (HAL_RTC_Init(&hrtc) != HAL_OK)
  {
    Error_Handler();
  }

  /* USER CODE BEGIN Check_RTC_BKUP */

  /* USER CODE END Check_RTC_BKUP */

  /** Initialize RTC and set the Time and Date
  */
   sTime.Hours = 0x0;
  sTime.Minutes = 0x0;
  sTime.Seconds = 0x0;

  if (HAL_RTC_SetTime(&hrtc, &sTime, RTC_FORMAT_BCD) != HAL_OK)
  {
    Error_Handler();
  }
  DateToUpdate.WeekDay = RTC_WEEKDAY_SUNDAY;
  DateToUpdate.Month = RTC_MONTH_NOVEMBER;
  DateToUpdate.Date = 0x23;
  DateToUpdate.Year = 0x0;

  if (HAL_RTC_SetDate(&hrtc, &DateToUpdate, RTC_FORMAT_BCD) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN RTC_Init 2 */

  /* USER CODE END RTC_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9|GPIO_PIN_10|GPIO_PIN_11, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4|GPIO_PIN_5|GPIO_PIN_6, GPIO_PIN_RESET);

  /*Configure GPIO pins : PC9 PC10 PC11 */
  GPIO_InitStruct.Pin = GPIO_PIN_9|GPIO_PIN_10|GPIO_PIN_11;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : PB4 PB5 PB6 */
  GPIO_InitStruct.Pin = GPIO_PIN_4|GPIO_PIN_5|GPIO_PIN_6;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : PB7 PB8 */
  GPIO_InitStruct.Pin = GPIO_PIN_7|GPIO_PIN_8;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */


void BackupDomain_Init(void)
{
    __HAL_RCC_PWR_CLK_ENABLE();
    HAL_PWR_EnableBkUpAccess();
}

// ????
uint8_t IsLeapYear(uint16_t year)
{
    if (year % 400 == 0) {
        return 1;
    } else if (year % 100 == 0) {
        return 0;
    } else if (year % 4 == 0) {
        return 1;
    } else {
        return 0;
    }
}

// ??????
uint8_t GetDaysInMonth(uint16_t year, uint8_t month)
{
    uint8_t daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && IsLeapYear(year)) {
        return 29;
    } else if (month >= 1 && month <= 12) {
        return daysInMonth[month - 1];
    } else {
        return 31;
    }
}

// ????
void ValidateDate(void)
{
    // ?????1-12???
    if(display_month < 1) display_month = 1;
    if(display_month > 12) display_month = 12;
    
    // ??????????
    uint8_t max_days = GetDaysInMonth(display_year, display_month);
    if(display_day < 1) display_day = 1;
    if(display_day > max_days) display_day = max_days;
    
    // ?????0-23???
    if(display_hour > 23) display_hour = 0;
    
    // ?????0-59???
    if(display_minute > 59) display_minute = 0;
}

// ???RTC
void SaveToRTC(void)
{
    currentTime.Hours = display_hour;
    currentTime.Minutes = display_minute;
    currentTime.Seconds = display_second;  // ?????
    
    currentDate.Month = display_month;
    currentDate.Date = display_day;
    currentDate.Year = display_year % 100; // ???RTC??(0-99)
    
    if (HAL_RTC_SetTime(&hrtc, &currentTime, RTC_FORMAT_BIN) != HAL_OK)
    {
        Error_Handler();
    }
    if (HAL_RTC_SetDate(&hrtc, &currentDate, RTC_FORMAT_BIN) != HAL_OK)
    {
        Error_Handler();
    }
    
    // ??????????????
    RTC_BackupCurrentTime();
}

// ?RTC????
void UpdateDisplayFromRTC(void)
{
    HAL_RTC_GetTime(&hrtc, &currentTime, RTC_FORMAT_BIN);
    HAL_RTC_GetDate(&hrtc, &currentDate, RTC_FORMAT_BIN);
    
    display_year = 2000 + currentDate.Year;
    display_month = currentDate.Month;
    display_day = currentDate.Date;
    display_hour = currentTime.Hours;
    display_minute = currentTime.Minutes;
	  display_second = currentTime.Seconds; 
}

// ?????? - ?????????
void Process_Matrix_Keys(void)
{
    static uint8_t last_key1_state = 1; // C1?????
    static uint8_t last_key4_state = 1; // C4?????
    
    // ??R1?:?????????
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_RESET);
    HAL_Delay(1); // ??????????
    
    // ?????
    uint8_t current_key1_state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_7); // C1?
    uint8_t current_key4_state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_8); // C4?
    
    // ???????
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_SET);
    
    // ??1 (R1C1) - ????
    if(current_key1_state == GPIO_PIN_RESET && last_key1_state == GPIO_PIN_SET)
    {
        // ????
        if(HAL_GetTick() - last_matrix_key1_time > DEBOUNCE_DELAY)
        {
            last_matrix_key1_time = HAL_GetTick();
            display_year++;
            if(display_year > 2099) display_year = 2000;
            year_edit_mode = 1;
            last_year_edit_time = HAL_GetTick();
            ValidateDate();
            SaveToRTC();
        }
    }
    last_key1_state = current_key1_state;
    
    // ??4 (R1C4) - ????
    if(current_key4_state == GPIO_PIN_RESET && last_key4_state == GPIO_PIN_SET)
    {
        // ????
        if(HAL_GetTick() - last_matrix_key4_time > DEBOUNCE_DELAY)
        {
            last_matrix_key4_time = HAL_GetTick();
            display_year--;
            if(display_year < 2000) display_year = 2099;
            year_edit_mode = 1;
            last_year_edit_time = HAL_GetTick();
            ValidateDate();
            SaveToRTC();
        }
    }
    last_key4_state = current_key4_state;
}

// ??TM1638?? - ?????????
void Process_Keys(uint8_t key_value)
{
    if(key_value != 0 && (HAL_GetTick() - last_key_time > DEBOUNCE_DELAY))
    {
        last_key_time = HAL_GetTick();
        
        if(key_value >= 1 && key_value <= 8)
        {
            edit_mode = 1;
            year_edit_mode = 0; // ??TM1638????????????
            edit_position = key_value - 1; 
            Adjust_Value(edit_position);
        }
    }
}

// ???(TM1638??,????????)
void Adjust_Value(uint8_t position)
{
    uint8_t tens, units;
    
    switch(position)
    {
        case 0: // ????
            tens = display_month / 10;
            units = display_month % 10;
            
            // ???0?1????
            if(tens == 0) {
                tens = 1;
                // ??????1,?????2,??????0
                if(units > 2) {
                    units = 0;
                }
            } else {
                tens = 0;
            }
            display_month = tens * 10 + units;
            break;
            
        case 1: // ????
            tens = display_month / 10;
            units = display_month % 10;
            
            if(tens == 1) {
                // ???1?,???0-2????
                units = (units + 1) % 3;
            } else {
                // ???0?,???1-9????(?????0)
                units = (units % 9) + 1;
            }
            display_month = tens * 10 + units;
            break;
            
        case 2: // ????
            tens = (display_day / 10 + 1) % 4;
            units = display_day % 10;
            // ????????????
            if(tens * 10 + units > GetDaysInMonth(display_year, display_month) ||
               tens * 10 + units == 0) {
                tens = 0;
                units = 1;
            }
            display_day = tens * 10 + units;
            break;
            
        case 3: // ????
            tens = display_day / 10;
            units = (display_day % 10 + 1) % 10;
            // ????????????
            if(tens * 10 + units > GetDaysInMonth(display_year, display_month) ||
               tens * 10 + units == 0) {
                units = 1;
            }
            display_day = tens * 10 + units;
            break;
            
        case 4: // ????
            tens = (display_hour / 10 + 1) % 3;
            units = display_hour % 10;
            display_hour = tens * 10 + units;
            break;
            
        case 5: // ????
            tens = display_hour / 10;
            units = (display_hour % 10 + 1) % 10;
            // ?????2,??????3
            if(tens == 2 && units > 3) {
                units = 0;
            }
            display_hour = tens * 10 + units;
            break;
            
        case 6: // ????
            tens = (display_minute / 10 + 1) % 6;
            units = display_minute % 10;
            display_minute = tens * 10 + units;
            break;
            
        case 7: // ????
            tens = display_minute / 10;
            units = (display_minute % 10 + 1) % 10;
            display_minute = tens * 10 + units;
            break;
    }
    
    // ???????
    ValidateDate();
    
    // ?????RTC
    SaveToRTC();
}

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
