/*
 * FreeModbus Libary: ARM Cortex-m3 Port
 *   - RS485 support for DS75176
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
 *
 * File: $Id: port.h,v 1.6 2006/09/17 16:45:52 wolti Exp $
 */

#ifndef _PORT_H
#define _PORT_H

/* ----------------------- Platform includes --------------------------------*/
#include <intrinsics.h> 
#include <assert.h> 
#include <stdint.h>

/* ----------------------- Defines ------------------------------------------*/
#define	INLINE                      inline
#define PR_BEGIN_EXTERN_C           extern "C" {
#define	PR_END_EXTERN_C             }


#define ENTER_CRITICAL_SECTION()   __disable_interrupt()
#define EXIT_CRITICAL_SECTION()    __enable_interrupt() 


typedef uint8_t  BOOL;

typedef uint8_t    UCHAR;
typedef int8_t    CHAR;

typedef uint16_t   USHORT;
typedef int16_t   SHORT;

typedef uint32_t   ULONG;
typedef int32_t   LONG;

#ifndef TRUE
#define TRUE            1
#endif

#ifndef FALSE
#define FALSE           0
#endif

/* ----------------------- Cortex-3m platform specifics -----------------------*/
/*===============================[ EXPORTED FUNCTIONS ]========================*/ 

void  vMBSerialPortISR(void);   // тело ф-ии в mb_serial.c
void  vMBTimerISR( void );      // тело ф-ии в mb_timer.c

/* ----------------------- RS485 specifics ------------------------------------*/
#ifdef  RTS_ENABLE

#define RTS_PIN         PB0
#define RTS_DDR         DDRB
#define RTS_PORT        PORTB

#define RTS_INIT        \
    do { \
        RTS_DDR |= _BV( RTS_PIN ); \
        RTS_PORT &= ~( _BV( RTS_PIN ) ); \
    } while( 0 );

#define RTS_HIGH        \
    do { \
        RTS_PORT |= _BV( RTS_PIN ); \
    } while( 0 );

#define RTS_LOW         \
    do { \
        RTS_PORT &= ~( _BV( RTS_PIN ) ); \
    } while( 0 );

#endif

#endif
