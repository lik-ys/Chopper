/*******************************************************************************
*
* Copyright (C) 2009 Sharopin Yuri
*
* File              : modbaus.c
* Compiler          : IAR EWARM 5.30
* Version           : 0.0
* Last modified     : 24-11-2009
*
* Support mail      : yshar@iit.tusur.ru
*
* Target MCU        : STM32F103 @ 72 MHz
* Description       : описание МБ-регистров контроллера
*                   : 
* Project Nmae      : HLinterface
* Hardware          : 
*
********************************************************************************/

#ifndef __MODBUS_H__
#define __MODBUS_H__

/* ----------------------- System includes ----------------------------------*/
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "stm32f334x8.h"

/* ----------------------- Platform includes --------------------------------*/
#include "port.h"

/* ----------------------- Modbus includes ----------------------------------*/
#include "include\mb.h"
#include "mbconfig.h"
#include "include\mbframe.h"
#include "include\mbproto.h"
#include "include\mbfunc.h"

#include "RTU\mbcrc.h"
#include "include\mbport.h"
#include "include\mbutils.h"

#include  "MB_RegComm.h"          //
#include  "main.h"

/* ----------------------- Defines ------------------------------------------*/

#define REG_HOLDING_START   0x0000      // 

#define REG_INPUT_START     0xA500      // TODO начальный адрес регистра
#define REG_INPUT_NREGS     1           // TODO количество регистров в контроллере

#define REG_COILS_START     0xA600      // TODO начальный адрес булевых данных
#define REG_COILS_SIZE      8           // TODO кол-во битов

#define MB_SLAVE_ADDR   0x0A
#define MB_NUM_USART    3
#define MB_BAUD_RATE    MB_BUAD_RATE
#define MB_PAR_NONE     0

#define  MB_DIR_HARDWARE_RS485   1

//typedef uint16_t (*pTestInputValue_t)( eMBReg_t , uint16_t ); 

//extern __IO uint16_t            usRegHoldingBuf[ REG_HOLDING_NREGS ];
void vMBTimerISR( void );
/*===============================[ EXPORTED FUNCTIONS ]========================*/ 

#endif
///--- enf of file

