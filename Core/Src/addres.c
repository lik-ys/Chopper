/*******************************************************************************
*
* Copyright (C) 2022 Sharopin Yuri
*
* File              : .c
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
#include <math.h>
#include "main.h"
#include "Analog.h"
#include "StateMashine.h"
#include "MB_RegComm.h"
#include "Config.h"

/*===============================[ PRIVATE CONSTANTS ]=========================*/ 
// Все частные #defines и constants должны быть объявлены в данном разделе. 
/*===============================[ PRIVATE TYPES ]=============================*/ 
// Все частные типы, которые используются в данном исходном файле, должны быть объявлены в данном разделе.  
/*===============================[ PRIVATE VARIABLES ]=========================*/ 
// В этом разделе объявляются все частные переменные.  
/*===============================[ PUBLIC  VARIABLES ]=========================*/ 
// Все глобальные переменные должны быть заданы в этом разделе.  
uint16_t gAddr  = 0; // Адресс модбас-модуля. Номера Ячеек 1,2,..6

extern uint16_t gPhase;
extern Mode_t   gManAvt;
extern RegStatus_t  mbRegStatus;

/*===============================[ PRIVATE PSEUDO FUNCTIONS ]==================*/ 
// Все макросы должны быть объявлены в этом разделе.  
/*===============================[ PRIVATE FUNCTIONS ]=========================*/ 
// Все частные функции, используемые в данном исходном файле.
/** @defgroup 
  * @{
  */ 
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
uint8_t ReadAddres( void )
{ 
  static uint8_t bst = 0;
  uint32_t time0, time1;
  
  //static uint16_t  cntManAvto = 0;
  static uint16_t  stAddr = 0;
  
//  if ( 0 == HAL_GPIO_ReadPin( KYE_MAN_AVT_GPIO_Port, KYE_MAN_AVT_Pin) ) 
//  {
//    while( 0 ==  HAL_GPIO_ReadPin( KYE_MAN_AVT_GPIO_Port, KYE_MAN_AVT_Pin) );
//    HAL_Delay( 100 );
//    if ( 1 == HAL_GPIO_ReadPin( KYE_MAN_AVT_GPIO_Port, KYE_MAN_AVT_Pin) ) cntManAvto++;
//    if ( 1 == cntManAvto ){
//      gManAvt = eAuto;
//      SetStReg( BIT_ST_UNIT_AUTO_MANUAL );      
//    }
//    if ( 2 == cntManAvto ){
//      cntManAvto = 0;
//      gManAvt = eManual;      
//      ClrStReg( BIT_ST_UNIT_AUTO_MANUAL );
//    }
//  }else;
  
  if ( 0 == bst ) 
  {
    bst = 1;
    time0 = HAL_GetTick();
    time1 = time0 + 1300;
  }else
    time1 = HAL_GetTick( );
  
  if ( fabs( time1 - time0 ) > 1000 )
  {
    gAddr  = HAL_GPIO_ReadPin( Addr_0_GPIO_Port, Addr_0_Pin );
    gAddr |= HAL_GPIO_ReadPin( Addr_1_GPIO_Port, Addr_1_Pin ) << 1;
    gAddr |= HAL_GPIO_ReadPin( Addr_2_GPIO_Port, Addr_2_Pin ) << 2;
    
    if ( gAddr == 0 ) {
      gAddr = 1;
      /// ERROR!!! TODO
    }
    if (gAddr > NUMBERS_CELLS ) gAddr = NUMBERS_CELLS; 
    if ( stAddr != gAddr ) 
    {
      gState.bit.bChangeAddr = 1;
      gState.bit.bDac1Shift = 0;
      stAddr = gAddr;
    }else;
    
//#if ( TEST_PHASE == 1  )  
   // if ( gAddr > 3 ) gAddr -=3;
//#endif
    
    time0 = HAL_GetTick( );
    
    if ( 0 != gAddr )
    {
      if ( gAddr > 3 ) gPhase = 360 / (gAddr - 3);
      else  gPhase = 360 / gAddr;
    }
    else gPhase = 0;
    
  }else return 0;
  
  return 1;  
}// ReadAddres();

/**
  * @}
  */
/**
  * @}
  */
 
/** (END OF FILE  : .c) 
*******************************/ 
