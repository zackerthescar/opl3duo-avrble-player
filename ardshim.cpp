/* 
 * File:   ardshim.c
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

#include "ardshim.h"

void pinMode(uint8_t pin, uint8_t mode) {
    switch(pin) {
        case 6:
            if (mode == OUTPUT) {
                PORT_A2.DIR |= PIN_A2;
            } else {
                PORT_A2.DIR &= ~PIN_A2;
            }
            break;
        case 7:
            if (mode == OUTPUT) {
                PORT_A1.DIR |= PIN_A1;
            } else {
                PORT_A1.DIR &= ~PIN_A1;
            }
            break;
        case 8:
            if (mode == OUTPUT) {
                PORT_A0.DIR |= PIN_A0;
            } else {
                PORT_A0.DIR &= ~PIN_A0;
            }
            break;
        case 9:
            if (mode == OUTPUT) {
                PORT_IC.DIR |= PIN_IC;
            } else {
                PORT_IC.DIR &= ~PIN_IC;
            }
            break;
        case 10:
            if (mode == OUTPUT) {
                PORT_WR.DIR |= PIN_WR;
            } else {
                PORT_WR.DIR &= ~PIN_WR;
            }
        default: break;
    }
}

void digitalWrite(uint8_t pin, uint8_t output) {
    switch(pin) {
        case 6:
            if (output == HIGH) {
                PORT_A2.OUT |= PIN_A2;
            } else {
                PORT_A2.OUT &= ~PIN_A2;
            }
            break;
        case 7:
            if (output == HIGH) {
                PORT_A1.OUT |= PIN_A1;
            } else {
                PORT_A1.OUT &= ~PIN_A1;
            }
            break;
        case 8:
            if (output == HIGH) {
                PORT_A0.OUT |= PIN_A0;
            } else {
                PORT_A0.OUT &= ~PIN_A0;
            }
            break;
        case 9:
            if (output == HIGH) {
                PORT_IC.OUT |= PIN_IC;
            } else {
                PORT_IC.OUT &= ~PIN_IC;
            }
            break;
        case 10:
            if (output == HIGH) {
                PORT_WR.OUT |= PIN_WR;
            } else {
                PORT_WR.OUT &= ~PIN_WR;
            }
        default: break;
    }
}

void *operator new(size_t size)
{
  return malloc(size);
}

void *operator new[](size_t size)
{
  return malloc(size);
}

void operator delete(void *ptr)
{
  free(ptr);
}

void operator delete[](void *ptr)
{
  free(ptr);
}

// C++14 introduces additional delete operators
#if __cplusplus >= 201402L

void operator delete(void * ptr, size_t)
{
  ::operator delete(ptr);
}

void operator delete[](void * ptr, size_t)
{
  ::operator delete(ptr);
}

#endif
