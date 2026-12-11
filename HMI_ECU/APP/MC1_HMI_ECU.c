/******************************************************************************
 *
 * Module: Human Machine Interface
 *
 * File Name: MC1_HMI_ECU.C
 *
 * Description: Application file for Human Machine Interface driver
 *
 * Author: Bahaa_Magdy_Group_79
 *
 *******************************************************************************/

#include <avr/io.h>
#include <util/delay.h>
#include "MCAL/timer_1.h"
#include "HAL/keypad.h"
#include "HAL/lcd.h"
#include "MCAL/uart.h"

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
unsigned char g_timer1_tick = 0;

/* Global variable for the received byte by UART from MC2_Control_ECU */
uint8 UART_Receive = 0;

/*******************************************************************************
 *                     Functions Definitions                                   *
 *******************************************************************************/

/* Description:
 * counts the ticks of the timer
 * It is the callback function
 */

void TIMER1_count()
{
	g_timer1_tick++;
}

/* Description:
 * take the password from the user
 * send it to MC2_Control_ECU to check on it
 */

void MC1_HMI_getPassword(void)
{
	uint8 pass, i;
	for (i = 0; i < PASSWORD_LENGTH; i++)
	{
		/* Get the pressed key number, if any switch pressed for more than PRESS_TIME Ms it will considered more than one press */
		pass = KEYPAD_getPressedKey();

		if ((pass <= 9) && (pass >= 0))
		{
			LCD_displayCharacter('*');
			UART_sendByte(pass);
		}
		else
		{
			i--; /* to make the UART send five numbers only not including any characters */
		}
		_delay_ms(PRESS_TIME); /* Press time */
	}
	pass = KEYPAD_getPressedKey();
	if (pass == '=') /* make '=' as an Enter button */
	{
		/* Receive a byte 1 or 0 to check that the two passwords are matched or not */
		UART_Receive = UART_recieveByte();
		_delay_ms(PRESS_TIME); /* to give the UART time to receive the byte */
	}
}

/* Description:
 * Responsible for changing the password first time and for any time the user wants to change it
 */

void MC1_HMI_passwordInit(void)
{
	uint8 pass, i;
	for (i = 0; i < PASSWORD_LENGTH; i++)
	{
		/* Get the pressed key number, if any switch pressed for more than PRESS_TIME Ms it will considered more than one press */
		pass = KEYPAD_getPressedKey();

		if ((pass <= 9) && (pass >= 0))
		{
			LCD_displayCharacter('*');
			UART_sendByte(pass);
		}
		else
		{
			i--; /* to make the UART send five numbers only not including any characters */
		}
		_delay_ms(PRESS_TIME); /* Press time */
	}
	pass = KEYPAD_getPressedKey();
	if (pass == '=') /* make '=' as an Enter button */
	{
		/* Asking the user to enter the same password */
		LCD_clearScreen();
		LCD_displayStringRowColumn(0, 0, "plz re-enter the");
		LCD_displayStringRowColumn(1, 0, "Same Pass:");
	}
	LCD_moveCursor(1, 11);
	for (i = 0; i < 5; i++)
	{
		/* Get the pressed key number, if any switch pressed for more than PRESS_TIME Ms it will considered more than one press */
		pass = KEYPAD_getPressedKey();

		if ((pass <= 9) && (pass >= 0))
		{
			LCD_displayCharacter('*');
			UART_sendByte(pass);
		}
		else
		{
			i--; /* to make the UART send five numbers only not including any characters */
		}
		_delay_ms(PRESS_TIME); /* Press time */
	}
	pass = KEYPAD_getPressedKey();
	if (pass == '=') /* make '=' as an Enter button */
	{
		/* Receive a byte 1 or 0 to check that the two passwords are matched or not */
		UART_Receive = UART_recieveByte();
		_delay_ms(PRESS_TIME); /* to give the UART time to receive the byte */
	}
}


/* Description:
 * Display the status of the door while opening or closing
 */

void DOOR_settings()
{
	UART_sendByte('$'); /* a command to make the MC2_Control_ECU ready for using the motor */

	LCD_clearScreen();
	LCD_displayStringRowColumn(0, 0, "The door is");
	LCD_displayStringRowColumn(1, 0, "Unlocking :)");

	g_timer1_tick = 0;

	while (g_timer1_tick <= 15); /* wait until the 15 seconds are over */

	LCD_clearScreen();
	LCD_displayString("Welcome Home!");

	while (g_timer1_tick <= 18); /* wait until the 3 seconds more are over */

	LCD_clearScreen();
	LCD_displayStringRowColumn(0, 0, "The door is");
	LCD_displayStringRowColumn(1, 0, "Locking :)");

	while (g_timer1_tick <= 33); /* wait until the 15 seconds more are over */

	g_timer1_tick = 0; /* make the counter zero again as it finished */
}

/* Description:
 * responsible for the opening and closing the buzzer
 * it is used when the password does not match the user's password for three consecutive times
 */

void Buzzer()
{
	UART_sendByte('&'); /* a command to make the MC2_Control_ECU ready for using the buzzer */

	LCD_clearScreen();
	LCD_displayStringRowColumn(0,0,"ERROR :(" );

    g_timer1_tick = 0;

    while (g_timer1_tick <= 60); /* wait until the 60 seconds more are over */
	g_timer1_tick = 0;           /* make the counter zero again as it finished */
}

/*******************************************************************************
 *                     Program Main                                            *
 *******************************************************************************/

int main(void)
{

	/*************Configurations*************/

	UART_ConfigType UART_config = {EIGHTTH_BIT,DISABLED,ONE_BIT,UBR7};
	Timer1_ConfigType TIMER1_config = {0,31249,F_CPU_256,CTC};

	/****************************************/

	uint8 key;

	/*************Initialization*************/

	Timer1_init(&TIMER1_config);
	UART_init(&UART_config);
	Timer1_setCallBack(TIMER1_count);
	LCD_init();
	/****************************************/


	LCD_displayString("plz enter pass:");
	LCD_moveCursor(1, 0);

	/* a command to make the  MC2_Control_ECU ready for reading the password and save it */

	UART_sendByte('#');

	/* calling the function MC1_HMI_passwordInit to give the password to the system and save it */

	MC1_HMI_passwordInit();

	if (UART_Receive == SUCCESS) /* if the two passwords are matched receive 1 */
	{
		/* Go to step 2 */
	}
	/* if the two passwords don't match repeat step 1 for second time  */
	else
	{
		LCD_clearScreen();
		LCD_displayString("plz enter pass:");
		LCD_moveCursor(1, 0);
		UART_sendByte('#');
		MC1_HMI_passwordInit();
		if (UART_Receive == SUCCESS)
		{
			/* Go to step 2 */
		}
		/* if the two passwords don't match repeat step 1 for last time  */
		else
		{
			LCD_clearScreen();
			LCD_displayString("plz enter pass:");
			LCD_moveCursor(1, 0);
			UART_sendByte('#');
			MC1_HMI_passwordInit();
			if (UART_Receive == SUCCESS)
			{
				/* Go to step 2 */
			}
			/* if the two passwords don't match DISPLAY an ERROR and close the system */
			else
			{
				LCD_clearScreen();
				LCD_displayStringRowColumn(0,0,"ERROR");
				LCD_displayStringRowColumn(1,0,"INVALID MATCH");
				return ERROR;
			}
		}
	}
	/* Step 2 */
	while (1)
	{
		/* Display the main options on the screen */

		LCD_displayStringRowColumn(0, 0, "+ : Open Door");
		LCD_displayStringRowColumn(0, 13, "   ");
		LCD_displayStringRowColumn(1, 0, "- : Change Pass");
		LCD_displayStringRowColumn(1, 15, "  ");

		key = KEYPAD_getPressedKey();
		if (key == '+') /* you choose to open the door */

			/* Step 3 */
		{
			/* Enter the password to be able to open the door */
			LCD_clearScreen();
			LCD_displayString("plz enter pass:");
			LCD_moveCursor(1, 0);
			/* a command to make the  MC2_Control_ECU ready for reading the password and check it with the one saved before */
			UART_sendByte('*');
			/* take the password from the user */
			MC1_HMI_getPassword();
			if (UART_Receive == SUCCESS) /* Receive 1 for matched passwords */
			{
				/* Open the door then close it */
				DOOR_settings();
			}
			else /* If the two passwords don't match then repeat step 1 for the first time */
			{

				LCD_clearScreen();
				LCD_displayString("plz enter pass:");
				LCD_moveCursor(1, 0);
				/* a command to make the  MC2_Control_ECU ready for reading the password and check it with the one saved before */
				UART_sendByte('*');
				/* take the password from the user */
				MC1_HMI_getPassword();
				if (UART_Receive == SUCCESS) /* Receive 1 for matched passwords */
				{
					/* Open the door then close it */
					DOOR_settings();
				}
				else /* If the two passwords don't match then repeat step 1 for the second time */
				{
					LCD_clearScreen();
					LCD_displayString("plz enter pass:");
					LCD_moveCursor(1, 0);
					/* a command to make the  MC2_Control_ECU ready for reading the password and check it with the one saved before */
					UART_sendByte('*');
					/* take the password from the user */
					MC1_HMI_getPassword();
					if (UART_Receive == SUCCESS) /* Receive 1 for matched passwords */
					{
						/* Open the door then close it */
						DOOR_settings();
					}
					else /* If the two passwords don't match for the last time then turn on the BUZZER */

						/* Step 5 */
					{
						/* Turn on the BUZZER */
						Buzzer();
					}
				}
			}
		}
		else if (key == '-') /* you choose to change the password */

			/* Step 4 */
		{
			/* Enter the password to be able to change the password */
			LCD_clearScreen();
			LCD_displayString("plz enter pass:");
			LCD_moveCursor(1, 0);
			/* a command to make the  MC2_Control_ECU ready for reading the password and check it with the one saved before */
			UART_sendByte('*');
			/* take the password from the user */
			MC1_HMI_getPassword();
			if (UART_Receive == SUCCESS) /* Receive 1 for matched passwords */
			{

				LCD_clearScreen();
				LCD_displayString("plz enter pass:");
				LCD_moveCursor(1, 0);
				/* a command to make the  MC2_Control_ECU ready for reading the password and save it */
				UART_sendByte('#');
				/* calling the function to give the password to the system and save it */
				MC1_HMI_passwordInit();
			}
			else /* If the two passwords don't match then repeat step 1 for the first time */
			{
				LCD_clearScreen();
				LCD_displayString("plz enter pass:");
				LCD_moveCursor(1, 0);
				/* a command to make the  MC2_Control_ECU ready for reading the password and check it with the one saved before */
				UART_sendByte('*');
				/* take the password from the user */
				MC1_HMI_getPassword();
				if (UART_Receive == SUCCESS) /* Receive 1 for matched passwords */
				{
					LCD_clearScreen();
					LCD_displayString("plz enter pass:");
					LCD_moveCursor(1, 0);
					/* a command to make the  MC2_Control_ECU ready for reading the password and save it */
					UART_sendByte('#');
					/* calling the function to give the password to the system and save it */
					MC1_HMI_passwordInit();
				}
				else /* If the two passwords don't match then repeat step 1 for the second time */
				{
					LCD_clearScreen();
					LCD_displayString("plz enter pass:");
					LCD_moveCursor(1, 0);
					/* a command to make the MC2_Control_ECU ready for reading the password and check it with the one saved before */
					UART_sendByte('*');
					/* take the password from the user */
					MC1_HMI_getPassword();
					if (UART_Receive == SUCCESS) /* Receive 1 for matched passwords */
					{
						LCD_clearScreen();
						LCD_displayString("plz enter pass:");
						LCD_moveCursor(1, 0);
						/* a command to make the MC2_Control_ECU ready for reading the password and save it */
						UART_sendByte('#');
						/* calling the function to give the password to the system and save it */
						MC1_HMI_passwordInit();
					}
					else /* If the two passwords don't match then repeat step 1 for the last time */

						/* Step 5 */
					{
						/* Turn on the BUZZER */
						Buzzer();
					}
				}
			}
		}
	}
	return 0;
}
