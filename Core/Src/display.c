/*
 * display.c
 *
 *  Created on: Jan 20, 2026
 *      Author: DELL
 */

#include "display.h"
#include "stdio.h"
#include "string.h"
#include "main.h"
#include "string.h"
#include "global.h"

extern UART_HandleTypeDef huart3;
char buf[128];

void display_update(void) {
	if (mode == MODE_TIME) {
		sprintf(buf, "TIME: %02d:%02d:%02d | DATE: %02d/%02d/%04d\r\n", hour,
				minute, second, day, month, year);
	} else if (mode == MODE_SETTING) {
		switch (setting_step) {
		case SET_MIN_UNIT:
			sprintf(buf,
					"SETTING MODE\r\nNhap hang don vi cua phut\r\nGia tri: %d\r\n",
					min_unit);
			break;
		case SET_MIN_TEN:
			sprintf(buf,
					"SETTING MODE\r\nNhap hang chuc cua phut\r\nGia tri: %d\r\n",
					min_ten);
			break;

		case SET_HOUR_UNIT:
			sprintf(buf,
					"SETTING MODE\r\nNhap hang don vi cua gio\r\nGia tri: %d\r\n",
					hour_unit);
			break;

		case SET_HOUR_TEN:
			sprintf(buf,
					"SETTING MODE\r\nNhap hang chuc cua gio\r\nGia tri: %d\r\n",
					hour_ten);
			break;
		}
	}
	HAL_UART_Transmit(&huart3, (uint8_t*) buf, strlen(buf), 100);
}
