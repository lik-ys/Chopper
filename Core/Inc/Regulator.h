/*******************************************************************************
*
* Copyright (C) 2022 Sharopin Yuri
*
* File              : Regulator.h
* Compiler          : IAR EW ARM 8.32
* Version           : 0.0
* Created File      : 12.11.2022
* Last modified     : 12.11.2022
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
#ifndef __REGULATOR_H__ 
#define __REGULATOR_H__
/*===============================[ SPECIAL ]===================================*/ 
                       // Блок операторов условной компиляции 
/*===============================[ IMPORT DECLARATIONS ]=======================*/
/* ----------------------------- [ System includes   ]-------------------------*/
//#include   <> // MCS
/* ------------------------------[ Platform includes ]-------------------------*/
//#include   <> // IDE, OS
/*-------------------------------[ Standart libs     ]-------------------------*/
//#include   <> // 
/* ------------------------------[ Application level ]-------------------------*/
#include   "main.h"
#include   "Analog.h"
#include   "..\Src\PID\pid.h"
#include   "Config.h"
/*===============================[ PUBLIC CONSTANTS ]=======================*/ 
// Все частные #defines и constants должны быть объявлены в данном разделе. 
#if (1 == REG_DEBUG )
#define PID_P   50
#define PID_I   5
#define PID_D   0
#else
#define PID_P   5000
#define PID_I   250
#define PID_D   0
#endif

#define PID_KOEFF_P   (float)1000.0
#define PID_KOEFF_I   (float)10000.0
#define PID_KOEFF_D   (float)1000.0

/*===============================[ TYPE DEFINITIONS ]==========================*/ 
//typedef   int   new_type_t 
/*===============================[ EXTERN VAR ]================================*/ 

extern  SPid_t*                 pReg;                // структура регулятора ПИД
extern  SPid_t*                 pReg1;                // структура регулятора ПИД
extern  SPid_t*                 pReg2;                // структура регулятора ПИД

/*===============================[ PSEUDO/INLINE FUNCTIONS ]===================*/ 
//inline                 // Inline функции (методы класса)
                       
/*===============================[ EXPORTED FUNCTIONS ]========================*/ 
void Regulator( void );
void Regulator2ch( void );
void SetPhase( int32_t phase );

void InitReg( void );
void RegOnOff( SPid_t* preg, uint16_t Enable );
void UpDateCom( uint32_t );
void RegErrorProcess( void );
/*===============================[ END REDEFINITION DEFENCE]===================*/ 
                         // Окончание однократно включаемого h-файла
                       
#endif
/** (END OF FILE  : Regulator.h) 
*******************************/
 
