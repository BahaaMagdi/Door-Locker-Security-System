/******************************************************************************
 *
 * Module: UART
 *
 * File Name: uart.h
 *
 * Description: header file for UART driver
 *
 * Author: Bahaa_Magdy_Group_79
 *
 *******************************************************************************/

#ifndef UART_H_
#define UART_H_

#include "common/std_types.h"

/*******************************************************************************
 *                           Types Declaration                                 *
 *******************************************************************************/
typedef enum{
	FIFTH_BIT, SIXTH_BIT, SEVENTH_BIT, EIGHTTH_BIT, NINTH_BIT = 0x07
}UART_BitData;

typedef enum{
	DISABLED = 0x00, EVEN_ENABLED = 0x02, ODD_ENABLED = 0x03
}UART_Parity;

typedef enum{
	ONE_BIT, TWO_BIT
}UART_StopBit;

typedef enum{
	UBR1=10,UBR2=300,UBR3=600,UBR4=1200,UBR5=2400,UBR6=4800,UBR7=9600,
	UBR8=14400,UBR9=19200,UBR10=38400,UBR11=57600,UBR12=115200,UBR13=128000,UBR14=256000
}UART_BaudRate;

typedef struct {
	UART_BitData bit_data;
	UART_Parity parity;
    UART_StopBit stop_bit;
    UART_BaudRate baud_rate;
} UART_ConfigType;

/*******************************************************************************
 *                      Functions Prototypes                                   *
 *******************************************************************************/

/*
 * Description :
 * Functional responsible for Initialize the UART device by:
 * 1. Setup the Frame format like number of data bits, parity bit type and number of stop bits.
 * 2. Enable the UART.
 * 3. Setup the UART baud rate.
 */
void UART_init(const UART_ConfigType * Config_Ptr);

/*
 * Description :
 * Functional responsible for send byte to another UART device.
 */
void UART_sendByte(const uint8 data);

/*
 * Description :
 * Functional responsible for receive byte from another UART device.
 */
uint8 UART_recieveByte(void);

/*
 * Description :
 * Send the required string through UART to the other UART device.
 */
void UART_sendString(const uint8 *Str);

/*
 * Description :
 * Receive the required string until the '#' symbol through UART from the other UART device.
 */
void UART_receiveString(uint8 *Str); // Receive until #


#endif /* UART_H_ */
