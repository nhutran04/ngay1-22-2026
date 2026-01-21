/*
 * RTC.c
 *
 *  Created on: Jan 21, 2026
 *      Author: DELL
 */
#include "RTC.h"
#include "global.h"
#include "main.h"

extern RTC_HandleTypeDef hrtc;
void rtc_read_time(void)
{
    RTC_TimeTypeDef sTime;
    RTC_DateTypeDef sDate;

    HAL_RTC_GetTime(&hrtc, &sTime, RTC_FORMAT_BIN);
    HAL_RTC_GetDate(&hrtc, &sDate, RTC_FORMAT_BIN);

    hour   = sTime.Hours;
    minute = sTime.Minutes;
    second = sTime.Seconds;

    day   = sDate.Date;
    month = sDate.Month;
    year  = 2000 + sDate.Year;
}
void rtc_write_time(void)
{
    RTC_TimeTypeDef sTime;
    RTC_DateTypeDef sDate;

    sTime.Hours   = hour;
    sTime.Minutes = minute;
    sTime.Seconds = 0;

    sDate.Date  = day;
    sDate.Month = month;
    sDate.Year  = year - 2000;

    HAL_RTC_SetTime(&hrtc, &sTime, RTC_FORMAT_BIN);
    HAL_RTC_SetDate(&hrtc, &sDate, RTC_FORMAT_BIN);
}
