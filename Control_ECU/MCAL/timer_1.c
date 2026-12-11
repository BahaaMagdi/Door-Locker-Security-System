/******************************************************************************
 *
 * Module: TIMER_1
 *
 * File Name: timer_1.c
 *
 * Description: Source file for timer_1 driver
 *
 * Author: Bahaa_Magdy_Group_79
 *
 *******************************************************************************/

#include "MCAL/timer_1.h"
#include "MCAL/gpio.h"
#include "avr/io.h"
#include "avr/interrupt.h"

/*******************************************************************************
 *                           Global Variables                                  *
 *******************************************************************************/

/* Global variables to hold the address of the call back function in the application */
static volatile void (*g_callBackPtr)(void) = NULL_PTR;

/*******************************************************************************
 *                       Interrupt Service Routines                            *
 *******************************************************************************/

ISR(TIMER1_OVF_vect)
{
	if(g_callBackPtr != NULL_PTR)
	{
		/* Call the Call Back function in the application*/
		(*g_callBackPtr)(); /* another method to call the function using pointer to function g_callBackPtr(); */
	}
}

ISR(TIMER1_COMPA_vect)
{
	if(g_callBackPtr != NULL_PTR)
	{
		/* Call the Call Back function in the application*/
		(*g_callBackPtr)(); /* another method to call the function using pointer to function g_callBackPtr(); */
	}
}

/*******************************************************************************
 *                      Functions Definitions                                  *
 *******************************************************************************/


/*Description
Function to initialize the Timer driver
Inputs: pointer to the configuration structure with type Timer1_ConfigType.*/
void Timer1_init(const Timer1_ConfigType * Config_Ptr){

	TCNT1 = Config_Ptr->initial_value;
	/* Configure timer control register TCCR1A:
	 * Clear OC1A on compare match (Non_Inverting_Mode) COM1A1 = 1, COM1A0 = 0
	 * FOC1A = 1, FOC1B = 1 cause we use Non_PWM_Mode
	 */
	TCCR1A = (1<<FOC1A) | (1<<FOC1B) | (1<<COM1A1);

	if (Config_Ptr->mode == NORMAL){
		TCCR1A = (TCCR1A & 0xFC) | (Config_Ptr->mode);
		TIMSK |= (1<<TOIE1);
	}

	else if (Config_Ptr->mode == CTC){
		TCCR1B = (TCCR1B & 0XE7) | ((Config_Ptr->mode)<<3);
		GPIO_setupPinDirection(PORTD_ID,PIN5_ID,PIN_OUTPUT);
		OCR1A = Config_Ptr->compare_value;
		TIMSK |= (1<<OCIE1A);
	}
	/* Choose Pre-scaler */
	TCCR1B = (TCCR1B & 0xF8) | (Config_Ptr->prescaler);

	SREG |= (1<<7);
}

/*Description
Function to disable the Timer1. */
void Timer1_deInit(void){
	/* Clear All Timer1 Registers*/
	TCCR1A = 0;
	TCCR1B = 0;
	TCNT1 = 0;

	/*Disable Input Capture Interrupt*/
	TIMSK &= (1<<OCIE1A);
	TIMSK &= (1<<TOIE1);
}

/*Description
Function to set the Call Back function address.
Inputs: pointer to Call Back function.
*/
void Timer1_setCallBack(void(*a_ptr)(void)){
	/* Save the address of the Call Back function in global variable*/
	g_callBackPtr = a_ptr;
}
