/******************************************************************************
 *
 * Module: TIMER_1
 *
 * File Name: timer_1.h
 *
 * Description: header file for timer_1 driver
 *
 * Author: Bahaa_Magdy_Group_79
 *
 *******************************************************************************/


#ifndef MC1_MCAL_TIMER_1_H_
#define MC1_MCAL_TIMER_1_H_

#include "common/std_types.h"

/*******************************************************************************
 *                           Types Declaration                                 *
 *******************************************************************************/

typedef enum{
	NO_CLOCK, F_CPU_1, F_CPU8, F_CPU_64, F_CPU_256, F_CPU_1024
}Timer1_Prescaler;

typedef enum{
	NORMAL = 0, CTC = 0x0C
}Timer1_Mode;

typedef struct{
	uint16 initial_value;
	uint16 compare_value;
	Timer1_Prescaler prescaler;
	Timer1_Mode mode;
}Timer1_ConfigType;

/*******************************************************************************
 *                         Functions Definitions                               *
 *******************************************************************************/

/*Description
Function to initialize the Timer driver
Inputs: pointer to the configuration structure with type Timer1_ConfigType.*/
void Timer1_init(const Timer1_ConfigType * Config_Ptr);

/*Description
Function to disable the Timer1. */
void Timer1_deInit(void);

/*Description
Function to set the Call Back function address.
Inputs: pointer to Call Back function.
*/
void Timer1_setCallBack(void(*a_ptr)(void));

#endif /* MC1_MCAL_TIMER_1_H_ */
