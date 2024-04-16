/*******************************************************************************
*
* Copyright (C) 2022 Sharopin Yuri
*
* File              : SlopeCntrl.h
* Compiler          : IAR EW ARM 8.32
* Version           : 0.0
* Created File      : 13.10.2022
* Last modified     : 13.10.2022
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
#ifndef __SLOPE_H__ 
#define __SLOPE_H__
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
//#include   "" // 
#include   "..\Src\PID\pid.h"
/*===============================[ PUBLIC CONSTANTS ]=======================*/ 
// Все частные #defines и constants должны быть объявлены в данном разделе. 
/*===============================[ TYPE DEFINITIONS ]==========================*/ 
//typedef   int   new_type_t 
// Описание состояний изменения параметра
typedef  enum
{ 
  SLOPE_IDLE        ,     // или таймер включен но ничего не делаем ???? -> SLOPE_INIT
  SLOPE_INIT        ,     // Инициализация параметров   -> START
  SLOPE_START       ,     // Запуск разворота           -> RUN
  SLOPE_RUN         ,     // Линейный разворот          -> CNTRL
  SLOPE_SLOWDOWN    ,     // slowdown
  SLOPE_CNTRL       ,     // Проверка парметра на отстование от управления. 
  SLOPE_END         ,     // Окончание этапа интерполяции ->
  SLOPE_STABLE      ,     // Поддержка текущего состояния -> OFF
  SLOPE_OFF         ,     // Выключение                 -> SLOPE_INIT
  SLOPE_ERR_PARAM   ,     // Ошибка инициализации       -> ?
  SLOPE_ERR_STABLE  ,     // Ошибка поддержания режима  -> ?
  SLOPE_UPDATE            // Изменение амлидуды или частоты
} StSlope_t;

typedef struct
{
  uint32_t           tick  ; // count ticks
  uint16_t           time  ; // time delta 
  int16_t            slope ; // value delta 
  uint16_t           oldSet; // new set of PWM
  float              step  ; // increment step 
  float              acc   ; // accumulator value
} Slope_t;

/*===============================[ EXTERN VAR ]================================*/ 

extern int16_t   gPwmSlope;
extern Slope_t   Pwm;

/*===============================[ PSEUDO/INLINE FUNCTIONS ]===================*/ 
//inline                 // Inline функции (методы класса)
                       
/*===============================[ EXPORTED FUNCTIONS ]========================*/ 
void SlopeStart( SPid_t*   p_reg );
void SlopeStartPwm( );
void SlopeIncPwm( );
uint16_t isSlopeMode( StSlope_t mode );

/*===============================[ END REDEFINITION DEFENCE]===================*/ 
                         // Окончание однократно включаемого h-файла
                       
#endif
/** (END OF FILE  : SlopeCntrl.h) 
*******************************/
 
