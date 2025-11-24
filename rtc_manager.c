#include "rtc_manager.h"
#include "main.h"

extern RTC_HandleTypeDef hrtc;

/**
 * @brief ??RTC???????
 */
uint8_t RTC_IsInitialized(void)
{
    return (HAL_RTCEx_BKUPRead(&hrtc, RTC_BACKUP_REGISTER_INIT) == RTC_INIT_FLAG);
}

/**
 * @brief ????RTC????????
 */
void RTC_BackupCurrentTime(void)
{
    RTC_TimeTypeDef sTime = {0};
    RTC_DateTypeDef sDate = {0};
    
    // ????RTC??
    HAL_RTC_GetTime(&hrtc, &sTime, RTC_FORMAT_BIN);
    HAL_RTC_GetDate(&hrtc, &sDate, RTC_FORMAT_BIN);
    
    uint16_t year = 2000 + sDate.Year;
    uint8_t month = sDate.Month;
    uint8_t day = sDate.Date;
    uint8_t hour = sTime.Hours;
    uint8_t minute = sTime.Minutes;
    uint8_t second = sTime.Seconds;
    
    // ??????
    HAL_RTCEx_BKUPWrite(&hrtc, RTC_BACKUP_REGISTER_YEAR, year);
    HAL_RTCEx_BKUPWrite(&hrtc, RTC_BACKUP_REGISTER_MONTH, month);
    HAL_RTCEx_BKUPWrite(&hrtc, RTC_BACKUP_REGISTER_DAY, day);
    HAL_RTCEx_BKUPWrite(&hrtc, RTC_BACKUP_REGISTER_HOUR, hour);
    HAL_RTCEx_BKUPWrite(&hrtc, RTC_BACKUP_REGISTER_MINUTE, minute);
    HAL_RTCEx_BKUPWrite(&hrtc, RTC_BACKUP_REGISTER_SECOND, second);
    
    // ???????
    HAL_RTCEx_BKUPWrite(&hrtc, RTC_BACKUP_REGISTER_INIT, RTC_INIT_FLAG);
}

/**
 * @brief ????????????
 */
uint8_t RTC_RestoreTime(uint16_t* year, uint8_t* month, uint8_t* day, uint8_t* hour, uint8_t* minute, uint8_t* second)
{
    if (!RTC_IsInitialized()) {
        return 0; // ??????
    }
    
    uint16_t backup_year = HAL_RTCEx_BKUPRead(&hrtc, RTC_BACKUP_REGISTER_YEAR);
    uint8_t backup_month = HAL_RTCEx_BKUPRead(&hrtc, RTC_BACKUP_REGISTER_MONTH);
    uint8_t backup_day = HAL_RTCEx_BKUPRead(&hrtc, RTC_BACKUP_REGISTER_DAY);
    uint8_t backup_hour = HAL_RTCEx_BKUPRead(&hrtc, RTC_BACKUP_REGISTER_HOUR);
    uint8_t backup_minute = HAL_RTCEx_BKUPRead(&hrtc, RTC_BACKUP_REGISTER_MINUTE);
    uint8_t backup_second = HAL_RTCEx_BKUPRead(&hrtc, RTC_BACKUP_REGISTER_SECOND);
    
    // ???????
    if (backup_year < 2000 || backup_year > 2100 ||
        backup_month < 1 || backup_month > 12 ||
        backup_day < 1 || backup_day > 31 ||
        backup_hour > 23 ||
        backup_minute > 59 ||
        backup_second > 59) {
        return 0; // ????
    }
    
    if (year) *year = backup_year;
    if (month) *month = backup_month;
    if (day) *day = backup_day;
    if (hour) *hour = backup_hour;
    if (minute) *minute = backup_minute;
    if (second) *second = backup_second;
    
    return 1; // ????
}

/**
 * @brief ??????
 */
void RTC_SetDefaultTime(void)
{
    RTC_TimeTypeDef sTime = {0};
    RTC_DateTypeDef sDate = {0};

    // ??????: 2025?1?1? 12:00:00
    sTime.Hours = 12;
    sTime.Minutes = 0;
    sTime.Seconds = 0;
    
    sDate.Year = 25;        // 2025 - 2000 = 25
    sDate.Month = 1;
    sDate.Date = 1;
    sDate.WeekDay = RTC_WEEKDAY_WEDNESDAY; // 2025-01-01????

    if (HAL_RTC_SetTime(&hrtc, &sTime, RTC_FORMAT_BIN) != HAL_OK)
    {
        Error_Handler();
    }

    if (HAL_RTC_SetDate(&hrtc, &sDate, RTC_FORMAT_BIN) != HAL_OK)
    {
        Error_Handler();
    }
    
    // ??????
    RTC_BackupCurrentTime();
}

/**
 * @brief RTC??????
 */
void RTC_Manager_Init(void)
{
    // ???????
    __HAL_RCC_PWR_CLK_ENABLE();
    HAL_PWR_EnableBkUpAccess();
    
    uint16_t year;
    uint8_t month, day, hour, minute, second;
    
    // ????????????
    if (RTC_RestoreTime(&year, &month, &day, &hour, &minute, &second))
    {
        // ?????,???RTC
        RTC_SetTime(year, month, day, hour, minute, second);
    }
    else
    {
        // ??????,??????
        RTC_SetDefaultTime();
    }
}

/**
 * @brief ??RTC??
 */
void RTC_GetTime(uint16_t* year, uint8_t* month, uint8_t* day, uint8_t* hour, uint8_t* minute, uint8_t* second)
{
    RTC_TimeTypeDef sTime = {0};
    RTC_DateTypeDef sDate = {0};
    
    // ????
    HAL_RTC_GetTime(&hrtc, &sTime, RTC_FORMAT_BIN);
    HAL_RTC_GetDate(&hrtc, &sDate, RTC_FORMAT_BIN);
    
    if (year) *year = 2000 + sDate.Year;
    if (month) *month = sDate.Month;
    if (day) *day = sDate.Date;
    if (hour) *hour = sTime.Hours;
    if (minute) *minute = sTime.Minutes;
    if (second) *second = sTime.Seconds;
}

/**
 * @brief ??RTC??
 */
void RTC_SetTime(uint16_t year, uint8_t month, uint8_t day, uint8_t hour, uint8_t minute, uint8_t second)
{
    RTC_TimeTypeDef sTime = {0};
    RTC_DateTypeDef sDate = {0};
    
    // ????
    sTime.Hours = hour;
    sTime.Minutes = minute;
    sTime.Seconds = second;
    
    // ????
    sDate.Year = year - 2000;   // ???RTC??
    sDate.Month = month;
    sDate.Date = day;
    sDate.WeekDay = RTC_WEEKDAY_WEDNESDAY; // ???????????
    
    if (HAL_RTC_SetTime(&hrtc, &sTime, RTC_FORMAT_BIN) != HAL_OK)
    {
        Error_Handler();
    }
    
    if (HAL_RTC_SetDate(&hrtc, &sDate, RTC_FORMAT_BIN) != HAL_OK)
    {
        Error_Handler();
    }
    
    // ??????
    RTC_BackupCurrentTime();
}