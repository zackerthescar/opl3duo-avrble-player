/* 
 * File:   spi.h
 * Author: zackerthescar
 *
 */
#define F_CPU 20000000

#include <avr/io.h>
#include <avr/interrupt.h>


#ifndef SPI_H
#define	SPI_H
/**
 * SPI Initalize routine
 */
void SPI_init();
void SPI_init_400khz();

/**
 * SPI exchange data routine
 * NOTE: SPI.h will not handle CS pins.
 * @param data Data to be sent.
 */
void SPI_send(uint8_t data);

uint8_t SPI_xchg(uint8_t data);


#endif	/* SPI_H */

