/*
 * button.c
 *
 *  Created on: Jan 19, 2026
 *      Author: qdm2.anam
 */

#include "button.h"
#include "global.h"
//định nghĩa nút nhấn
#define BUTTON_PORT GPIOA
#define BUTTON_PIN  GPIO_PIN_0

#define BTN_UP_PORT   GPIOA
#define BTN_UP_PIN    GPIO_PIN_1

#define BTN_DOWN_PORT GPIOA
#define BTN_DOWN_PIN  GPIO_PIN_2
//định nghiã trạng thái nút nhấn
#define BUTTON_PRESSED   GPIO_PIN_SET  //nhấn
#define BUTTON_RELEASED  GPIO_PIN_RESET  //thả

//định nghĩa thời gian giữ
#define HOLD_TIME_2S     200   //2 giây

static uint16_t hold_counter = 0; //đếm số lần interrup khi nút được giữ
static uint8_t KeyReg0 = BUTTON_RELEASED;
static uint8_t KeyReg1 = BUTTON_RELEASED;
static uint8_t KeyReg2 = BUTTON_RELEASED;
void button_read(void) {
    /* ===== USER BUTTON ===== */
    KeyReg0 = KeyReg1;
    KeyReg1 = KeyReg2;
    KeyReg2 = HAL_GPIO_ReadPin(BUTTON_PORT, BUTTON_PIN);

    if ((KeyReg0 == KeyReg1) && (KeyReg1 == KeyReg2))
    {
        if (KeyReg2 == BUTTON_PRESSED)
        {
            if (hold_counter < HOLD_TIME_2S)
            {
                hold_counter++;
                if (hold_counter == HOLD_TIME_2S)
                    btn_hold = 1;
            }
        }
        else
        {
            if (hold_counter > 0 && hold_counter < HOLD_TIME_2S)
                btn_click = 1;
            hold_counter = 0;
        }
    }
    /* ===== UP BUTTON ===== */
        if (HAL_GPIO_ReadPin(BTN_UP_PORT, BTN_UP_PIN) == BUTTON_PRESSED)
            btn_up = 1;

        /* ===== DOWN BUTTON ===== */
        if (HAL_GPIO_ReadPin(BTN_DOWN_PORT, BTN_DOWN_PIN) == BUTTON_PRESSED)
            btn_down = 1;
}
