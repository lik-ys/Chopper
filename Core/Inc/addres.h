/*******************************************************************************
*
* Copyright (C) 2018 Sharopin Yuri
*
* File              : addres.h
* Compiler          : IAR EW ARM 8.32
* Version           : 0.0
* Created File      : 28.09.2020
* Last modified     : 28.09.2020
*
* Support mail      : yshar@ngs.ru
*
* Target MCU        : MCU @ (Xtal = MHz | CPUclk = MHz)
* Description       : 
*                   : 
* Hardware          : .sch .pcb
*
********************************************************************************/
/*===============================[ REDEFINITION DEFENCE ]======================*/ 
#ifndef __ADDRESS_H__ 
#define __ADDRESS_H__
/*===============================[ SPECIAL ]===================================*/ 
                       // Блок операторов условной компиляции 
/*===============================[ IMPORT DECLARATIONS ]=======================*/
/* ----------------------------- [ System includes   ]-------------------------*/
#include "stm32f3xx_hal.h"
#include "StateMashine.h"

/* ------------------------------[ Platform includes ]-------------------------*/
//#include   <> // IDE, OS
/*-------------------------------[ Standart libs     ]-------------------------*/
//#include   <> // 
/* ------------------------------[ Application level ]-------------------------*/
//#include   "" // 
/*===============================[ PUBLIC CONSTANTS ]=======================*/ 
// Все частные #defines и constants должны быть объявлены в данном разделе. 

#define  WR_PORT_BIT( PORT_BASE, BitNumber ) (*(__IO uint32_t *) (PERIPH_BB_BASE | ((PORT_BASE + 0x14 - PERIPH_BASE) << 5) | ((BitNumber) << 2))) // ODR
#define  RD_PORT_BIT( PORT_BASE, BitNumber ) (*(__IO uint32_t *) (PERIPH_BB_BASE | ((PORT_BASE + 0x10 - PERIPH_BASE) << 5) | ((BitNumber) << 2))) // IDR

#define  DBG_TOGGLE_1( )       WR_PORT_BIT( GPIOA_BASE, 9 ) ^= 1; // НЕ работают
#define  DBG_TOGGLE_2( )       WR_PORT_BIT( GPIOA_BASE, 8 ) ^= 1;
#define  DBG_TOGGLE_3( )       WR_PORT_BIT( GPIOC_BASE, 9 ) ^= 1;

/*===============================[ TYPE DEFINITIONS ]==========================*/ 

/*===============================[ EXTERN VAR ]================================*/ 
extern    uint16_t gAddr;
/*===============================[ PSEUDO/INLINE FUNCTIONS ]===================*/ 
//inline                 // Inline функции (методы класса)
                       
/*===============================[ EXPORTED FUNCTIONS ]========================*/ 

uint8_t ReadAddres( void );

/*===============================[ END REDEFINITION DEFENCE]===================*/ 
                         // Окончание однократно включаемого h-файла
                       
#endif
/** (END OF FILE  : addres.h) 
*******************************/
 
