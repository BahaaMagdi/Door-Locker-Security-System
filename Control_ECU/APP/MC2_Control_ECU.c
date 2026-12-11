/******************************************************************************
 *
 * Module: Control Machine Interface
 *
 * File Name: MC2_Control_ECU.C
 *
 * Description: Application file for Control Machine Interface driver
 *
 * Author: Bahaa_Magdy_Group_79
 *
 *******************************************************************************/

#include <avr/io.h>
#include <util/delay.h>
#include "MCAL/timer_1.h"
#include "MCAL/uart.h"
#include "HAL/external_eeprom.h"
#include "HAL/dc_motor.h"
#include "HAL/buzzer.h"
#include "MCAL/twi.h"

/*******************************************************************************
 *                                Definitions                                  *
 *******************************************************************************/

#define PASSWORD_LENGTH 5
#define ERROR 0
#define SUCCESS 1
#define PRESS_TIME 350

/*******************************************************************************
 *                           Global Variables                                  *
 *******************************************************************************/

/* Global variable for tick count of timer_1 */

uint8 g_timer1_tick = 0;

/*******************************************************************************
 *                     Functions Definitions                                   *
 *******************************************************************************/

/* Description:
 * counts the ticks of the timer
 * It is the callback function
 */

void TIMER1_count() {
	g_timer1_tick++;
}

/* Description:
 * take the key from MC1_HMI_ECU
 * save it in the EEPROM
 * check whether it matches with the user's password or not
 */

void MC2_Control_passwordCheck(void) {

	uint8 receive, key, i, read1, read2, check = 0;

	for (i = 0; i < PASSWORD_LENGTH; i++) {
		key = UART_recieveByte(); /* Receive the key from HMI_ECU */
		receive = EEPROM_writeByte((0x07) + i, key); /* Save the key in the EEPROM */
		_delay_ms(PRESS_TIME); /* delay to give the EEPROM the time to save successfully */
	}
	/* check the two passwords byte by byte */
	for (i = 0; i < PASSWORD_LENGTH; i++) {
		EEPROM_readByte((0x01) + i, &read1);
		_delay_ms(10);
		EEPROM_readByte((0x07) + i, &read2);
		_delay_ms(10);
		if (read1 == read2) {
			check++; /* If the two bytes are matched increment the check counter */
		}
	}
	if (check == PASSWORD_LENGTH) /* the two passwords are matched if the check counter is equal 5 */
	{
		UART_sendByte(SUCCESS); /* Send 1 to MC1_HMI_ECU to let it know that the two passwords are matched */
	} else {
		UART_sendByte(ERROR); /* Send 0 to MC1_HMI_ECU to let it know that the two passwords are not matched */
	}
	check = 0; /* make the check counter 0 every time after the check has done */
}

/* Description:
 * take the password for the first time or when the user wants to change it from MC1_HMI_ECU
 * Save it in the EEPROM
 * Check if the two passwords entered are matched or not
 */

void MC2_Control_passwordCompare() {

	uint8 receive, key, i, read1, read2, check = 0;

	for (i = 0; i < PASSWORD_LENGTH; i++) {
		key = UART_recieveByte(); /* Receive the key from HMI_ECU */
		receive = EEPROM_writeByte((0x01) + i, key); /* Save the key in the EEPROM */
		_delay_ms(PRESS_TIME); /* delay to give the EEPROM the time to save successfully */
	}

	for (i = 0; i < PASSWORD_LENGTH; i++) {
		key = UART_recieveByte(); /* Receive the key from HMI_ECU */
		receive = EEPROM_writeByte((0x07) + i, key); /* Save the key in the EEPROM  in different address */
		_delay_ms(PRESS_TIME); /* delay to give the EEPROM the time to save successfully */
	}
	/* check the two passwords byte by byte */
	for (i = 0; i < PASSWORD_LENGTH; i++) {
		EEPROM_readByte((0x01) + i, &read1);
		_delay_ms(10);
		EEPROM_readByte((0x07) + i, &read2);
		_delay_ms(10);
		if (read1 == read2) {
			check++; /* If the two bytes are matched increment the check counter */
		}
	}
	if (check == PASSWORD_LENGTH) /* the two passwords are matched if the check counter is equal 5 */
	{
		UART_sendByte(SUCCESS); /* Send 1 to MC1_HMI_ECU to let it know that the two passwords are matched */
	} else {
		UART_sendByte(ERROR); /* Send 0 to MC1_HMI_ECU to let it know that the two passwords are not matched */
	}
	check = 0; /* make the check counter 0 every time after the check has done */
}

/*******************************************************************************
 *                   Program Main                                              *
 *******************************************************************************/

int main(void) {
	/*************Configurations*************/

	UART_ConfigType UART_config = { EIGHTTH_BIT, DISABLED, ONE_BIT, UBR7 };
	Timer1_ConfigType TIMER1_config = { 0, 31249, F_CPU_256, CTC };
	TWI_ConfigType I2C_config = { I2C_SLAVE1, I2C_BR2 };

	/****************************************/

	uint8 key;

	/*************Initialization*************/

	Timer1_init(&TIMER1_config);
	TWI_init(&I2C_config);
	UART_init(&UART_config);
	Timer1_setCallBack(TIMER1_count);
	DcMotor_init();
	Buzzer_init();
	/****************************************/

	while (1) {

		key = UART_recieveByte(); /* Receive a command from MC1_HMI_ECU to take a specific action */

		switch (key) {
		case '#': /* the user need to change the password or enter the password for the first time */

			MC2_Control_passwordCompare();

			break;

		case '*': /* The user need to enter the password to either open the door or change password */

			/* call MC2_Control_passwordCheck function to check whether the password entered matches the user's password or not */
			MC2_Control_passwordCheck();

			break;

		case '$': /* The user need to open the door */

			/* open the door for 15 seconds */

			DcMotor_Rotate(CW, 50);
			g_timer1_tick = 0;
			while (g_timer1_tick <= 15);

			/*hold the door for 3 seconds */

			DcMotor_Rotate(STOP, 0);
			while (g_timer1_tick <= 18);

			/* close the door for 15 seconds */

			DcMotor_Rotate(A_CW, 50);
			while (g_timer1_tick <= 33);

			g_timer1_tick = 0;

			DcMotor_Rotate(STOP, 0);

			break;

		case '&': /* The user entered the password wrong 3 consecutive time so that the BUZZER must be ON */

			g_timer1_tick = 0;

			/* Activate the BUZZER for 1 minute */

			Buzzer_on();
			while (g_timer1_tick <= 60);

			g_timer1_tick = 0;

			/* Turn off the BUZZER after 1 minute */

			Buzzer_off();

			break;
		}
	}
	return SUCCESS;
}
