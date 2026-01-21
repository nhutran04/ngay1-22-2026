/*
 * global.c
 *
 *  Created on: Jan 20, 2026
 *      Author: qdm2.anam
 */

#include "global.h"

int setting_timeout = 0;
//khởi động hệ thống từ mode hiển thị thời gia
system_mode_t mode = MODE_TIME;

//bắt đầu setting ở hàng đơn vị của phút
setting_step_t setting_step = SET_MIN_UNIT;

int btn_click = 0;
int btn_hold  = 0;
int btn_up    = 0;
int btn_down  = 0;

uint8_t min_unit = 0;
uint8_t min_ten  = 0;
uint8_t hour_unit = 0;
uint8_t hour_ten  = 0;

uint8_t hour   = 12;
uint8_t minute = 0;
uint8_t second = 0;

uint8_t day   = 1;
uint8_t month = 1;
uint16_t year = 2026;
