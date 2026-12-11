/******************************************************************************
 *
 * Module: DC Motor
 *
 * File Name: dc_motor.c
 *
 * Description: source file for the DC Motor driver
 *
 * Author: Bahaa_Magdy_Group_79
 *
 *******************************************************************************/

#include "HAL/dc_motor.h"
#include "MCAL/gpio.h"
#include "MCAL/pwm.h"

/*******************************************************************************
 *                      Functions Definitions                                  *
 *******************************************************************************/

/*
 * Description :
 * Function responsible for setup the direction for the two motor pins through the GPIO driver.
 * stop at the DC-Motor at the beginning through the GPIO driver.
 */

void DcMotor_init(void) {
	/* configure pin PC0 and PC1 as output pins */
	GPIO_setupPinDirection(MOTOR_PORT_ID, MOTOR_PIN0_ID, PIN_OUTPUT);
	GPIO_setupPinDirection(MOTOR_PORT_ID, MOTOR_PIN1_ID, PIN_OUTPUT);

	/* Motor is stop at the beginning */
	GPIO_writePin(MOTOR_PORT_ID, MOTOR_PIN0_ID, LOGIC_LOW);
	GPIO_writePin(MOTOR_PORT_ID, MOTOR_PIN1_ID, LOGIC_LOW);
}

/*
 * Description:
 * The function responsible for rotate the DC Motor STOP, CW, or A_CW the motor based on the state input state value.
 * Send the required duty cycle to the PWM driver based on the required speed value.
 * speed: decimal value for the required motor speed, it should be from 0 → 100.
 * For example, if the input is 50, The motor should rotate with 50% of its maximum speed.
 */

void DcMotor_Rotate(DcMotor_State state, uint8 speed) {

	PWM_Timer0_Start(speed);

	if (state == STOP) {
		/* Stop the DC Motor*/
		GPIO_writePin(MOTOR_PORT_ID, MOTOR_PIN0_ID, LOGIC_LOW);
		GPIO_writePin(MOTOR_PORT_ID, MOTOR_PIN1_ID, LOGIC_LOW);

	} else if (state == CW) {
		/* Rotate the DC Motor Clockwise*/
		GPIO_writePin(MOTOR_PORT_ID, MOTOR_PIN0_ID, LOGIC_HIGH);
		GPIO_writePin(MOTOR_PORT_ID, MOTOR_PIN1_ID, LOGIC_LOW);

	} else if (state == A_CW) {
		/* Rotate the DC Motor Anti-Clockwise*/
		GPIO_writePin(MOTOR_PORT_ID, MOTOR_PIN0_ID, LOGIC_LOW);
		GPIO_writePin(MOTOR_PORT_ID, MOTOR_PIN1_ID, LOGIC_HIGH);

	}
}
