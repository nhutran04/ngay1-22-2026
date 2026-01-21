/*
 * software_timer.c
 *
 *  Created on: Jan 19, 2026
 *      Author: qdm2.anam
 */

#include "software_timer.h"

int timer1_counter = 0;
int timer1_flag = 0;
void setTimer1(int duration){
	timer1_counter = duration;
	timer1_flag = 0;
}
void timerRun(){
	if(timer1_counter > 0)
	{
		timer1_counter -- ;
		if(timer1_counter <= 0)
		{
			timer1_flag = 1;
		}
	}
}
