/* 
 * File:   twi.h
 * Author: zackerthescar
 *
 * This is the I2C example code given to us for Lab 6, converted for
 * our AVR-BLE board and turned into a I2C library for Project 2 
 */

#include <avr/io.h>
#include <stdlib.h>
#include <stdbool.h>

#ifndef F_CPU
#define F_CPU 3333333 // Define needed here too for twi.c to compile and execute correctly.
#endif

#ifndef TWI_H
#define	TWI_H

#define TWI_READ true
#define TWI_WRITE false

#define TWI_IS_CLOCKHELD() TWI0.MSTATUS & TWI_CLKHOLD_bm
#define TWI_IS_BUSERR() TWI0.MSTATUS & TWI_BUSERR_bm
#define TWI_IS_ARBLOST() TWI0.MSTATUS & TWI_ARBLOST_bm

#define CLIENT_NACK() TWI0.MSTATUS & TWI_RXACK_bm
#define CLIENT_ACK() !(TWI0.MSTATUS & TWI_RXACK_bm)

#define TWI_IS_BUSBUSY() ((TWI0.MSTATUS & TWI_BUSSTATE_BUSY_gc) == TWI_BUSSTATE_BUSY_gc)
//#define TWI_IS_BAD() ((TWI_IS_BUSERR()) | (TWI_IS_ARBLOST()) | (CLIENT_NACK()) | (TWI_IS_BUSBUSY()))

#define TWI_WAIT() while (!((TWI_IS_CLOCKHELD()) || (TWI_IS_BUSERR()) || (TWI_IS_ARBLOST()) || (TWI_IS_BUSBUSY())))

bool isTWIBad(void);
void init_twi(void);
bool _startTWI(uint8_t, bool);
void _readFromTWI(uint8_t*, uint8_t);
bool _writeToTWI(uint8_t*, uint8_t);
bool TWI_sendByte(uint8_t, uint8_t);
bool TWI_sendBytes(uint8_t, uint8_t*, uint8_t);
bool TWI_readByte(uint8_t, uint8_t*);
bool TWI_readBytes(uint8_t, uint8_t*, uint8_t);
bool TWI_sendAndReadBytes(uint8_t, uint8_t, uint8_t*, uint8_t);

#endif	/* TWI_H */
