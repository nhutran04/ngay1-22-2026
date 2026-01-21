/*
 * fsm.c
 *
 *  Created on: Jan 20, 2026
 *      Author: DELL
 */

#include "fsm.h"
#include "global.h"
#define SETTING_TIMEOUT_TICK   500

void fsm_run(void) {
	switch (mode) {
	case MODE_TIME:
		// TODO: hiển thị thời gian
		if (btn_click) {
			mode = MODE_SENSOR;
			btn_click = 0;
		}

		if (btn_hold) {
			min_unit = minute % 10;
			min_ten = minute / 10;
			hour_unit = hour % 10;
			hour_ten = hour / 10;
			mode = MODE_SETTING;
			setting_step = SET_MIN_UNIT;
			btn_hold = 0;
		}
		break;

	case MODE_SENSOR:
		// TODO: hiển thị cảm biến
		if (btn_click) {
			mode = MODE_TIME;
			btn_click = 0;
		}
		break;

	case MODE_SETTING:
		// TODO: xử lý setting
		if (btn_click || btn_up || btn_down || btn_hold)
		{
		    setting_timeout = 0;
		}
		if (btn_hold) {
			mode = MODE_TIME;
			setting_step = SET_MIN_UNIT;
			btn_hold = 0;
			setting_timeout = 0;
			break;
		}
		switch (setting_step) {
		case SET_MIN_UNIT:
			if (btn_up) {
				min_unit++;
				if (min_unit > 9)
					min_unit = 0;
				btn_up = 0;
			}

			if (btn_down) {
				if (min_unit == 0)
					min_unit = 9;
				else
					min_unit--;
				btn_down = 0;
			}
			if (btn_click) {
				setting_step = SET_MIN_TEN;
				btn_click = 0;
			}
			break;

		case SET_MIN_TEN:
			if (btn_up) {
				min_ten++;
				if (min_ten > 5)
					min_ten = 0;
				btn_up = 0;
			}

			if (btn_down) {
				if (min_ten == 0)
					min_ten = 5;
				else
					min_ten--;
				btn_down = 0;
			}
			if (btn_click) {
				setting_step = SET_HOUR_UNIT;
				btn_click = 0;
			}
			break;

		case SET_HOUR_UNIT:
			if (btn_up) {
				hour_unit++;
				if (hour_unit > 9)
					hour_unit = 0;
				btn_up = 0;
			}

			if (btn_down) {
				if (hour_unit == 0)
					hour_unit = 9;
				else
					hour_unit--;
				btn_down = 0;
			}
			if (btn_click) {
				setting_step = SET_HOUR_TEN;
				btn_click = 0;
			}
			break;

		case SET_HOUR_TEN:
			if (btn_up) {
				hour_ten++;
				if (hour_ten > 2)
					hour_ten = 0;

				// Nếu chọn 2 → kiểm tra lại unit
				if (hour_ten == 2 && hour_unit > 3)
					hour_unit = 3;

				btn_up = 0;
			}
			if (btn_down) {
				if (hour_ten == 0)
					hour_ten = 2;
				else
					hour_ten--;

				if (hour_ten == 2 && hour_unit > 3)
					hour_unit = 3;

				btn_down = 0;
			}
			if (btn_click) {
				hour = hour_ten * 10 + hour_unit;
				minute = min_ten * 10 + min_unit;
				rtc_write_time();
				mode = MODE_TIME;
				setting_step = SET_MIN_UNIT;

				btn_click = 0;
			}
			break;
		}
		break;
	}
	if (mode == MODE_SETTING) {
		setting_timeout++;

		if (setting_timeout >= SETTING_TIMEOUT_TICK) {
			mode = MODE_TIME;
			setting_step = SET_MIN_UNIT;
			setting_timeout = 0;
		}
	} else {
		setting_timeout = 0;
	}
}
