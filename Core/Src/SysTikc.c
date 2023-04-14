/*******************************************************************************
*
* Copyright (C) 2022 Sharopin Yuri
*
* File              : SysTikc.c
* Compiler          : IAR EWA 8.32
* Version           : 0.0
* Created File      : .2022
* Last modified     : .2022
*
* Support mail      : yshar@ngs.ru
*
* Target MCU        : MCU:  @ (Xtal = MHz | CPUclk = MHz)
* Description       : 
*                   : 
* Hardware          : .sch .pcb
*
********************************************************************************/
/**
  * @verbatim Описание
  *
  * @endverbatim
*/
/** @addtogroup ....
  * @{
  */
/** @defgroup Name 
  * @brief bla-bla-bla
  * @{
  */ 
  
/*===============================[ SPECIAL ]===================================*/ 
                      //  Условная компиляция
 
/*===============================[ IMPORT DECLARATIONS ]=======================*/ 
                      // Все системные, библиотечные и заголовочные файлы 
/* ----------------------------- [ System includes   ]-------------------------*/
//#include   <> //  MCS 
/*-------------------------------[ Platform level    ]-------------------------*/
//#include   <> //  IDE, OS
/*-------------------------------[ Standart libs     ]-------------------------*/
//#include   <> // 
/*-------------------------------[ Application Level ]-------------------------*/
#include    "main.h"          //
#include    "StateMashine.h"          // 
#include    "SysTikc.h"          //
#include    "Filters.h"    
/*===============================[ PRIVATE CONSTANTS ]=========================*/ 
// Все частные #defines и constants должны быть объявлены в данном разделе. 
/*===============================[ PRIVATE TYPES ]=============================*/ 
// Все частные типы, которые используются в данном исходном файле, должны быть объявлены в данном разделе.  
/*===============================[ PRIVATE VARIABLES ]=========================*/ 
// В этом разделе объявляются все частные переменные.  
/*===============================[ PUBLIC  VARIABLES ]=========================*/ 
// Все глобальные переменные должны быть заданы в этом разделе.  
/*===============================[ PRIVATE PSEUDO FUNCTIONS ]==================*/ 
// Все макросы должны быть объявлены в этом разделе.  
/*===============================[ PRIVATE FUNCTIONS ]=========================*/ 
// Все частные функции, используемые в данном исходном файле.
/** @defgroup 
  * @{
  */ 
__IO static uint32_t   SysCntSec      = 0;      // счетчик секуд
__IO static uint32_t   SysTickCnt     = 0;      // счетчик минимальной временной сетки
//__IO          uint32_t g_WiteTime     = 0;      // время ожидания события
// __IO
//static uint32_t PreSysTickCnt = 0;   // запомненное текущие значение счетчика

CommonTicks_t         gEvSyncTicks[ EV_COUNTS ];

/**
  * @}
  */
/*===============================[ PUBLIC FUNCTIONS ]==========================*/
// Все экспортируемые фукнции.

/**
  * @brief
  * @param  
  * @retval 
  */
void  SaveSysTickCntEvent( eEvent_t event )
{
  SysTickCnt = HAL_GetTick();
  gState.tick[ (uint8_t)event ] = SysTickCnt;
} // SaveSysTickCntEvent()

/**
  * @brief   ProcessSysTickCntEvent
  * @param   обработка системного счетчика  
  * @retval  Time_ms -, event - , on_off - включение-выключение таймера
             0 если время еще не прошло
  *
  */
uint32_t ProcessSysTickCntEvent( uint32_t Time_ms, eEvent_t event, uint8_t on_off )
{
  SysTickCnt = HAL_GetTick();
  uint32_t delta = abs_i( SysTickCnt - gState.tick[ (uint8_t)event ] );
  
  if (0 == gState.tick[ (uint8_t)event ]) return 0;
  
  if ( delta >= Time_ms  )     
  { 
    if ( _ON == on_off ) SaveSysTickCntEvent( event );
    return Time_ms; // TODO установить флаг
  }  
  else return 0;  
} // ProcessSysTickCntEvent()


/**
  * @brief Вернуть время начала события 
  * @param  
  * @retval 
  */
CommonTicks_t GetEventTicks( eEvent_t event )
{
  return gState.tick[ event ];
}// GetEventTicks()

/**
  * @brief
  * @param  
  * @retval 
  */
SyncTim_mSec_t  GetSysTicksValue( void )
{
  SysTickCnt = HAL_GetTick();
  return SysTickCnt;
  
}//GetSysTicksValue()

/**
  * @}
  */
/**
  * @}
  */ 
/** (END OF FILE  : SysTikc.c) 
*******************************/ 
