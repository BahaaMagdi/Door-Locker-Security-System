/******************************************************************************
 *
 * Module: BUZZER
 *
 * File Name: buzzer.c
 *
 * Description: source file for the buzzer driver
 *
 * Author: Bahaa_Magdy_Group_79
 *
 *******************************************************************************/

#include "MCAL/gpio.h"
#include "HAL/buzzer.h"

/*******************************************************************************
 *                      Functions Definitions                                  *
 *******************************************************************************/

/*Description:
 * Initialize the buzzer
 * Setup the direction for the buzzer pin as output pin through the GPIO driver.
 * Turn off the buzzer through the GPIO.
 */
void Buzzer_init(){
	GPIO_setupPinDirection(BUZZER_PORT_ID,BUZZER_PIN1_ID,PIN_OUTPUT);
	GPIO_writePin(BUZZER_PORT_ID,BUZZER_PIN1_ID,LOGIC_LOW);
}

/*Description:
 * Function to enable the Buzzer through the GPIO.
 */
void Buzzer_on(void){
	GPIO_writePin(BUZZER_PORT_ID,BUZZER_PIN1_ID,LOGIC_HIGH);
}

/*Description:
 * Function to disable the Buzzer through the GPIO.
 */
void Buzzer_off(void){
	GPIO_writePin(BUZZER_PORT_ID,BUZZER_PIN1_ID,LOGIC_LOW);
}
