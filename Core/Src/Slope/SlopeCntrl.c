/*******************************************************************************
*
* Copyright (C) 2022 Sharopin Yuri
*
* File              : SlopeCntrl.c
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
#include    "main.h"    // 
#include    "SlopeCntrl.h"          //
#include    "Regulator.h"
#include    "StateMashine.h"    

void vMBTimerISR( void );  

/*===============================[ PRIVATE CONSTANTS ]=========================*/ 
// Все частные #defines и constants должны быть объявлены в данном разделе. 
/*===============================[ PRIVATE TYPES ]=============================*/ 
// Все частные типы, которые используются в данном исходном файле, должны быть объявлены в данном разделе.  
/*===============================[ PRIVATE VARIABLES ]=========================*/ 
// В этом разделе объявляются все частные переменные.  


static uint32_t    gTime_ms = 0;
static StSlope_t   gStateSlope;

Slope_t Pwm = {0,0,0, 0.0, 0.0};

// TODO Плавный разворот за 500 мс уставки ШИМ от старта поджига до устаки ШИМ
 
/*===============================[ PUBLIC  VARIABLES ]=========================*/ 
// Все глобальные переменные должны быть заданы в этом разделе.  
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

uint16_t isSlopeMode(StSlope_t mode)    
{
  if ( gStateSlope == mode ) return 1;
  else return 0;
}
/**
  * @brief
  * @param  
  * @retval 
  */
void SlopeStart( SPid_t*   p_reg )
{
  if ( SLOPE_IDLE != gStateSlope) return;  // 
  // TODO плавный развор ШИМ
  p_reg->dCom = p_reg->Com - p_reg->Pos;
  p_reg->step = p_reg->dCom / (float)DEF_SLOPE_TIME;
  p_reg->fCom = p_reg->Com = p_reg->Pos;
  gTime_ms = 0;
  
  gStateSlope = SLOPE_START;
  
  if ( HAL_TIM_Base_Start_IT(&htim3) != HAL_OK )
  {
    Error_Handler();
  }   
}// SlopeStart()

/*
*
*/
void SlopeEnd( void )
{
  if (HAL_TIM_Base_Stop_IT(&htim3) != HAL_OK )
  {
    Error_Handler();
  }  
  gStateSlope = SLOPE_IDLE;
  Pwm.acc = 0.0;
  Pwm.step = 0.0;
  Pwm.slope = 0;
}
/**
  * @brief
  * @param  
  * @retval 
  */
void SlopeInc( SPid_t*   p_reg )
{  
  if ( ++gTime_ms > DEF_SLOPE_TIME )  
  {
    gStateSlope = SLOPE_END;
    SlopeEnd( );   
  }
  else
  { 
    p_reg->fCom += p_reg->step;
    gStateSlope = SLOPE_RUN;
    //if ( p_reg->fCom < 0 )  p_reg->fCom = 0;
    if ( p_reg->fCom < 2*ADC_MAX )
    {
      p_reg->Com  = (int)floor(p_reg->fCom);
    }else
    {
      p_reg->fCom = 2*ADC_MAX;
    }
  }  
}//SlopeInc()

/**
  * @brief
  * @param  
  * @retval 
  */
void HAL_TIM_PeriodElapsedCallback( TIM_HandleTypeDef *htim )
{
  if ( htim == pSlopeTim )  
  {
    //SlopeInc( pReg1 ); // todo - переключение на плавнй разворот регулятором
    //SlopeInc( pReg2 );
    SlopeIncPwm(); // разворот ШИМом
    
  }else;
  if ( htim == pMBTim    )  vMBTimerISR( );
  
}//HAL_TIM_PeriodElapsedCallback()


/**
  * @brief
  * @param  
  * @retval 
  */
void SlopeStartPwm( void )
{
  if ( SLOPE_IDLE != gStateSlope) return;  //

  if ( Pwm.slope != 0 ) // Pwm.slope TODO
  {
    gStateSlope = SLOPE_START;
    
    Pwm.acc  = Pwm.oldSet; // начинаем от текущей уставки
    Pwm.tick = 0;
    if ( Pwm.time > 0 )
    {
      Pwm.step = Pwm.slope / (float)Pwm.time;    
      if ( HAL_TIM_Base_Start_IT(&htim3) != HAL_OK ){
        Error_Handler();
      }      
    }
    else{
      gStateSlope = SLOPE_IDLE; SlopeEnd();   
    }
  }else;     
}// SlopeStart()

/**
*
*/
void SlopeIncPwm( void )
{  
  if ( ++Pwm.tick > Pwm.time ) //
  {
    gStateSlope = SLOPE_END;  
    if ( Pwm.slope < 0 ) {
      StopPWM(); 
    }
    SlopeEnd( );
  }
  else
  { 
    Pwm.acc += Pwm.step;    
    if (Pwm.acc < 0  ) Pwm.acc = 0;
    if (Pwm.acc > 99 ) Pwm.acc = 95;
    
    mbRegSet.Pwm = (int)floor(Pwm.acc); //
    gState.bit.bSetPwm1 = 1;
    gStateSlope = SLOPE_RUN;

    if ( mbRegSet.Pwm > pReg->pwm_max )
    {
      mbRegSet.Pwm = pReg->pwm_max;
    }else;
  }   
}// SlopeIncPwm()

/**
  * @}
  */
/**
  * @}
  */ 
/** (END OF FILE  : SlopeCntrl.c) 
*******************************/ 
