#ifndef RTC_MANAGER_H
#define RTC_MANAGER_H

#include "main.h"
#include "stm32f1xx_hal.h"

// ???????
#define RTC_BACKUP_REGISTER_INIT     RTC_BKP_DR1
#define RTC_BACKUP_REGISTER_YEAR     RTC_BKP_DR2
#define RTC_BACKUP_REGISTER_MONTH    RTC_BKP_DR3
#define RTC_BACKUP_REGISTER_DAY      RTC_BKP_DR4
#define RTC_BACKUP_REGISTER_HOUR     RTC_BKP_DR5
#define RTC_BACKUP_REGISTER_MINUTE   RTC_BKP_DR6
#define RTC_BACKUP_REGISTER_SECOND   RTC_BKP_DR7  // ?????

#define RTC_INIT_FLAG           0x32F2

// ????
void RTC_Manager_Init(void);
uint8_t RTC_IsInitialized(void);
void RTC_SetDefaultTime(void);
void RTC_GetTime(uint16_t* year, uint8_t* month, uint8_t* day, uint8_t* hour, uint8_t* minute, uint8_t* second);
void RTC_SetTime(uint16_t year, uint8_t month, uint8_t day, uint8_t hour, uint8_t minute, uint8_t second);  // ??????
void RTC_BackupCurrentTime(void);  // ??:????RTC??
uint8_t RTC_RestoreTime(uint16_t* year, uint8_t* month, uint8_t* day, uint8_t* hour, uint8_t* minute, uint8_t* second);

#endif