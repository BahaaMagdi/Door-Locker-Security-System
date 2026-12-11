/******************************************************************************
 *
 * Module: BUZZER
 *
 * File Name: buzzer.h
 *
 * Description: header file for the buzzer driver
 *
 * Author: Bahaa_Magdy_Group_79
 *
 *******************************************************************************/

#ifndef BUZZER_H_
#define BUZZER_H_

#include "common/std_types.h"

/*******************************************************************************
 *                                Definitions                                  *
 *******************************************************************************/

#define BUZZER_PORT_ID  PORTC_ID
#define BUZZER_PIN1_ID  PIN6_ID

/*******************************************************************************
 *                      Functions Prototypes                                   *
 *******************************************************************************/
/*Description:
 * Initialize the buzzer
 * Setup the direction for the buzzer pin as output pin through the GPIO driver.
 * Turn off the buzzer through the GPIO.
 */
void Buzzer_init();

/*Description:
 * Function to enable the Buzzer through the GPIO.
 */
void Buzzer_on(void);

/*Description:
 * Function to disable the Buzzer through the GPIO.
 */
void Buzzer_off(void);

#endif /* BUZZER_H_ */
