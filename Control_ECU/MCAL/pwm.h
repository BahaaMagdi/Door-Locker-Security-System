 /******************************************************************************
 *
 * Module: PWM
 *
 * File Name: pwm.h
 *
 * Description: header file for the PWM Timer0 driver
 *
 * Author: Bahaa_Magdy_Group_79
 *
 *******************************************************************************/
#ifndef PWM_H_
#define PWM_H_

#include "common/std_types.h"
/*******************************************************************************
 *                                Definitions                                  *
 *******************************************************************************/
#define PWM_PORT_ID  PORTB_ID
#define PWM_PIN_ID  PIN3_ID

#define TIMER_INIT_VALUE   0
/*convert the duty cycle value (0 --> 100) to the required compare value (0-->255)*/
#define COMPARE_VALUE   (duty_cycle*2.55)

/*******************************************************************************
 *                      Functions Prototypes                                   *
 *******************************************************************************/


/*
 * Description:
 * Generate a PWM signal with frequency 500Hz
 * Timer0 will be used with pre-scaler F_CPU/8
 * F_PWM=(F_CPU)/(256*N) = (10^6)/(256*8) = 500Hz
 * Duty Cycle can be changed by updating the value in The Compare Register
 */

void PWM_Timer0_Start(uint8 duty_cycle);


#endif /* PWM_H_ */
