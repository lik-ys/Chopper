/*******************************************************************************
*
* Copyright (C) 2022 Sharopin Yuri
*
* File              : SysTikc.h
* Compiler          : IAR EW ARM 8.32
* Version           : 0.0
* Created File      : 14.12.2022
* Last modified     : 14.12.2022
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
#ifndef __SYS_TICK_H__ 
#define __SYS_TICK_H__
/*===============================[ SPECIAL ]===================================*/ 
                       // Ѕлок операторов условной компил€ции 
/*===============================[ IMPORT DECLARATIONS ]=======================*/
/* ----------------------------- [ System includes   ]-------------------------*/
//#include   <> // MCS
/* ------------------------------[ Platform includes ]-------------------------*/
//#include   <> // IDE, OS
/*-------------------------------[ Standart libs     ]-------------------------*/
//#include   <> // 
/* ------------------------------[ Application level ]-------------------------*/
#include   "StateMashine.h"
/*===============================[ PUBLIC CONSTANTS ]=======================*/ 
// ¬се частные #defines и constants должны быть объ€влены в данном разделе. 
/*===============================[ TYPE DEFINITIONS ]==========================*/ 
typedef   uint32_t              CommonTicks_t;
typedef   uint32_t              CntValue_t;
typedef   uint32_t              SyncTim_mSec_t;
/*===============================[ EXTERN VAR ]================================*/ 
//extern    int ext_var;
/*===============================[ PSEUDO/INLINE FUNCTIONS ]===================*/ 
//inline                 // Inline функции (методы класса)
                       
/*===============================[ EXPORTED FUNCTIONS ]========================*/ 

uint32_t    ProcessSysTickCntEvent( uint32_t , eEvent_t , uint8_t );
void        SaveSysTickCntEvent( eEvent_t event);

CommonTicks_t   GetEventTicks( eEvent_t event );
SyncTim_mSec_t  GetSysTicksValue( void )     ;
/*===============================[ END REDEFINITION DEFENCE]===================*/ 
                         // ќкончание однократно включаемого h-файла
                       
#endif
/** (END OF FILE  : SysTikc.h) 
*******************************/
 
