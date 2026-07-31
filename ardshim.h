/* 
 * File:   ardshim.h
 * Author: zackerthescar
 * 
 * Description: This is a minimal implementation of Arduino functions
 * in order to reuse code from Maarten Janssen's OPL2 library, as a 
 * refactor to idiomatic C is outside of the author's skill range.
 * 
 * As with both the Arduino API, this code is licensed under the LGPL.
 * 
 * Copyright (c) 2024 Riley Loo. 
 * Copyright (c) 2014 Arduino.  All right reserved.
 * 
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License.

 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU Lesser General Public License for more details.

 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
  Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
 */

#ifndef ARDSHIM_H
#define	ARDSHIM_H

#define F_CPU 20000000

extern "C" {
    #include <stdlib.h>
    #include <string.h>
    #include <avr/io.h>
    #include <avr/interrupt.h>
    #include <util/delay.h>
}

// Defines for the OPL3Duo connections
#define PORT_WR PORTD
#define PIN_WR  PIN5_bm
#define PORT_IC PORTD
#define PIN_IC PIN7_bm
#define PORT_A2 PORTD
#define PIN_A2 PIN1_bm
#define PORT_A1 PORTD
#define PIN_A1 PIN6_bm
#define PORT_A0 PORTC
#define PIN_A0 PIN0_bm
    
#define OUTPUT 1
#define INPUT 0

#define HIGH 1
#define LOW 0
#define constrain(amt,low,high) ((amt)<(low)?(low):((amt)>(high)?(high):(amt)))
    
void pinMode(uint8_t, uint8_t);
void digitalWrite(uint8_t, uint8_t);

#include <stdlib.h>

void * operator new(size_t size);
void * operator new[](size_t size);
void operator delete(void* ptr);
void operator delete[](void* ptr);

// C++14 introduces additional delete operators
#if __cplusplus >= 201402L
void operator delete(void * ptr, size_t);
void operator delete[](void * ptr, size_t);
#endif // end language is C++14 or greater

#endif	/* ARDSHIM_H */

