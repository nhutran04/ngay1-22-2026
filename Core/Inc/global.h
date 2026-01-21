/*
 * global.h
 *
 *  Created on: Jan 20, 2026
 *      Author: qdm2.anam
 */

#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_
#include <stdint.h>
//các mode của hệ thống
typedef enum {
    MODE_TIME = 0,
    MODE_SENSOR,
    MODE_SETTING
} system_mode_t;
extern system_mode_t mode;

//Các mode của setting
typedef enum {
    SET_MIN_UNIT = 0,
    SET_MIN_TEN,
    SET_HOUR_UNIT,
    SET_HOUR_TEN
} setting_step_t;
extern setting_step_t setting_step;

//Cờ của button
extern int btn_click;
extern int btn_hold;
extern int btn_up;
extern int btn_down;

// Thời gian
extern uint8_t hour;
extern uint8_t minute;
extern uint8_t second;
extern uint8_t day;
extern uint8_t month;
extern uint16_t year;

// Giá trị setting
extern int setting_timeout;
extern uint8_t min_unit;
extern uint8_t min_ten;
extern uint8_t hour_unit;
extern uint8_t hour_ten;
#endif /* INC_GLOBAL_H_ */
