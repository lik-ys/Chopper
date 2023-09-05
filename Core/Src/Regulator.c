/*******************************************************************************
*
* Copyright (C) 2022 Sharopin Yuri
*
* File              : Regulator.c
* Compiler          : IAR EWA 8.32
* Version           : 0.0
* Created File      : 12.10.22.2022
* Last modified     : 12.10.22.2022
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
#include    "main.h"            //
#include    "Config.h"    
#include    "Regulator.h"       //
#include    "StateMashine.h"    //
#include    "Slope\SlopeCntrl.h"//
#include    "ee.h"
#include    "SysTikc.h"
 
/*===============================[ PRIVATE CONSTANTS ]=========================*/ 
// Все частные #defines и constants должны быть объявлены в данном разделе. 
/*===============================[ PRIVATE TYPES ]=============================*/ 
// Все частные типы, которые используются в данном исходном файле, должны быть объявлены в данном разделе.  
/*===============================[ PRIVATE VARIABLES ]=========================*/ 
// В этом разделе объявляются все частные переменные.  
/*===============================[ PUBLIC  VARIABLES ]=========================*/ 
// Все глобальные переменные должны быть заданы в этом разделе. 
    
  static    SPid_t  PID = { 0, 0, 0, 10000*4095 };
  SPid_t*   pReg;
  /// uint16_t  aPID[ 3 ] = { 0, 0, 0 }; // 

  SPid_t*   pReg;                // структура регулятора ПИД  
  
/*===============================[ PRIVATE PSEUDO FUNCTIONS ]==================*/ 
// Все макросы должны быть объявлены в этом разделе.  
/*===============================[ PRIVATE FUNCTIONS ]=========================*/ 
// Все частные функции, используемые в данном исходном файле.
  bool IsRegStable( void );
/*===============================[ PUBLIC FUNCTIONS ]==========================*/
// Все экспортируемые фукнции.

/**
* @brief  
* @param  
* @retval 
*/  
bool ReadPIDCoef( void )
{  
//  if ( 1 == ee_read( EEA_PID_P,  sizeof(aPID), (uint8_t*)aPID) )
//  {
//    return 1;
//  }
//  else 
//  {
    return 0;
//  }  
} // ReadPIDCoef();

/**
* @brief  
* @param  
* @retval 
*/  
void InitReg( void )  
{
  pReg  = &PID;
  pReg->dState      = 0;
  pReg->iState      = 0;
  pReg->bSetReached = 0;
  
  pReg->pwm_max = 0;

  pReg->bSaturation     = 0;
  pReg->bSaturOut       = 0;
  pReg->bSaturIntegral  = 0;
  pReg->bUpdateCom    = 0;  
  
  if ( 0 == ReadPIDCoef( ) ) // default coefficient
  {
    pReg->pGain = PID_P / PID_KOEFF_P; // 0.4;
    pReg->iGain = PID_I / PID_KOEFF_I; // 0.001;
    pReg->dGain = PID_D / PID_KOEFF_D; // 0;
  }
  else
  {
    SetMBRg( REG_W_PID_P, (int)floor( pReg->pGain * PID_KOEFF_P ));
    SetMBRg( REG_W_PID_I, (int)floor( pReg->iGain * PID_KOEFF_I ));
    SetMBRg( REG_W_PID_D, (int)floor( pReg->dGain * PID_KOEFF_D ));
  }
  pReg->Com = 0;  
}// InitReg( )

/**
* @brief  
* @param  
* @retval 
*/
void UpDateCom( uint32_t com )
{
  pReg->Com = com;  
  
  gState.bit.bUpdateCom = 1;   
    
  pReg->bUpdateCom = 1;
  pReg->bSetReached  = 0;
  pReg->bSetTimeOut  = 0;
  
}// UpDateCom()

/**
  * @brief  установка тока
  * @param  
  * @retval 
  */
void SetCurr( float cur )  
{
  //pReg->Com = cur;//
}// SetCurr()

/**
  * @brief сдвиг фазы 
  * @param  phase from 0 to ADC_MAX
  * @retval	  
  */
void  SetPhase( int16_t phase )
{
  if ( NULL == pReg ) return;
  
  float   data;
  
  static  int16_t pre_data = 0; 
      
  if ( fabs( phase -  pre_data ) > 15 ) 
       pre_data =  phase;
  else;// return;  
  
  if ( PH_SHIFT >= phase )    {
    phase = PH_SHIFT;
    WR_DEBUG("error");
  }
  if ( phase > TIM_PERIOD_B)  {
    WR_DEBUG("error");
    phase = TIM_PERIOD_B - 5;
  }
  
  data = (TIM_PERIOD_B - PH_SHIFT) * phase / TIM_PERIOD_B;
  
  if ( ( 0 == pReg->bSaturOut) /*&& (data > 5)*/ && (data < TIM_PERIOD_B) )
  {
    if ( TIM_PERIOD_B >= ( gPh.ph1 + data ) + PH_SHIFT )
    {
      hhrtim1.Instance->sTimerxRegs[ 1 ].CMP1xR  = (int)floor( gPh.ph1  + data );  
      
    }else  if ( TIM_PERIOD_B < ( gPh.ph1 + data ) - PH_SHIFT)
    {
      hhrtim1.Instance->sTimerxRegs[ 1 ].CMP1xR  = (int)floor( gPh.ph1  + data) - TIM_PERIOD_B; 
    }  
    if ( TIM_PERIOD_B >= ( gPh.ph2 + data ) + PH_SHIFT )
    { 
      hhrtim1.Instance->sTimerxRegs[ 1 ].CMP2xR  = (int)floor( gPh.ph2 + PH_SHIFT/2  + data);
    }else  if ( TIM_PERIOD_B < ( gPh.ph2 + data ) - PH_SHIFT)
    {
      hhrtim1.Instance->sTimerxRegs[ 1 ].CMP2xR  = (int)floor( gPh.ph2 + PH_SHIFT/2 + data) - TIM_PERIOD_B;      
    }      
    //mbRegSet.Pwm1 = hhrtim1.Instance->sTimerxRegs[ 1 ].CMP1xR;
    //mbRegSet.Pwm2 = hhrtim1.Instance->sTimerxRegs[ 1 ].CMP2xR;
  }else;
  
  if ( phase > TIM_PERIOD_B  )  
  {
    phase = TIM_PERIOD_B;
    if ( pReg->bEnDis ) pReg->bSaturOut = 1; 
  }
  else 
  {
    if ( phase < PH_SHIFT )  
    {
      phase = PH_SHIFT;
      if ( pReg->bEnDis ) pReg->bSaturOut = 1; 
    }else
      if ( pReg->bEnDis ) pReg->bSaturOut = 0; 
  }  
} // SetPhase()

/**
  * @brief 
  * @param  
  * @retval	  
  */
void GetPhase( void )
{          
  SetMBRg( REG_R_PWM1, hhrtim1.Instance->sTimerxRegs[ 1 ].CMP1xR );
  SetMBRg( REG_R_PWM2, hhrtim1.Instance->sTimerxRegs[ 1 ].CMP2xR );
} // GetPhase();

/**
  * @brief 
  * @param  
  * @retval 
  */
void RegOnOff( uint16_t Enable )
{  
  if ( NULL == pReg ) return;
  
  pReg->bEnDis = Enable;  
  gState.bit.RegBlock  = 0;
  if ( 0 == Enable )
  {
    pReg->bIdSaturation = 0;
    pReg->bUpdateCom  = 0;
    pReg->bSaturation = 0;
    pReg->bSaturIntegral = 0;
    pReg->bSaturOut = 0;
    pReg->bSetReached = 0;
    pReg->iState = 0;
    pReg->preCom = 0;
    SaveSysTickCntEvent( EV_REGULATOR_OFF );
    gCntrl.Cntrl =  CNTRL_STOP;
  }else
  {
    gCntrl.Cntrl = CNTRL_START;
    SaveSysTickCntEvent( EV_REGULATOR_START ); 
  }
} // RegOnOff()

/**
  * @brief стабилизация
  * @param  
  * @retval 
  */
void Regulator( void )
{  
  if ( NULL == pReg ) return;
  
  if //( 0 == pReg->bEnDis ||
      (0 == mbRegStatus.status.on_off ) return;
  
  int32_t static tmpf1 = 0;
  int32_t data;
  
  data = pReg->Pos = (int)floor( fVal[ eCurrent2 ]);// + fVal[ eCurrent2 ] ); //AvAdc.Current1+ AvAdc.Current2;
  
  data = (uint32_t) (((1/N_FILTERS_)  * data ) + ((N_FILTERS_ - 1) * (tmpf1 / N_FILTERS_)));
  
  pReg->Pos = data;
  tmpf1  = data;
  
  int Error = pReg->Com - pReg->Pos;  
  pReg->Err = Error;
  pReg->relErr = (int)floor( 100.0 * ((float)pReg->Err / (float)pReg->Com ) );
  
  if ( 1 == IsRegStable( ) ) return;
  
  float out = CalcPID( pReg );
  
  if ( 0 == mbRegStatus.status.autoManual )
  {
    mbRegStatus.status.autoManual = 1;    
  }
  if ( 1 == ModeIs( eManual) )
  {
      SetMode(eAuto);      
  }else;
  
  int pwm = (int)floor( out );
  
  SetPhase( pwm ); pReg->pwm = pwm;
  
  HAL_GPIO_TogglePin( Test_Toggle_GPIO_Port, Test_Toggle_Pin );
  
  DBG_ITM_Event( ITM_CH1, pReg->Pos );
  DBG_ITM_Event( ITM_CH2, pReg->Com );
  DBG_ITM_Event( ITM_CH3, pReg->preCom );
  DBG_ITM_Event( ITM_CH4, Error );
  
  if ( REG_COM_DIFF > fabs( pReg->Com - pReg->preCom ) )
  {
    pReg->bSaturOut = 0;
    pReg->bIdSaturation = 0;
    pReg->bSaturation = 0;
    
    if ( pReg->iState >= pReg->iMax ) pReg->iState -= 2;
    if ( pReg->iState == pReg->iMin ) pReg->iState += 2;   
    
    //SlopeStart( );
    
    pReg->preCom =  pReg->Com;    
  }else{
    if ( 1 == gState.bit.bUpdateCom ) 
    {      
      gState.bit.bUpdateCom = 0;
      SaveSysTickCntEvent( EV_REGULATOR_START );
      if ( SLOPE_THRESHOLD < abs( pReg->Com - pReg->preCom ) )
      { 
        SlopeStart( );
      }
    }
  }
  
  if ( ((pReg->Err > 0) && (pReg->preErr < 0 )) || ((pReg->Err < 0) && (pReg->preErr > 0)) )
  {
    pReg->bSaturOut     = 0;
    pReg->bIdSaturation = 0;
    pReg->bSaturation   = 0;    
  }else;    
} // Regulator()

/*
**
*/
bool IsRegStable( void )
{
  if ( NULL == pReg ) return 0;
  
  uint16_t min_Err;
  
  min_Err = MIN_REGULATOR_ERROR;
  
  uint32_t static time_reg = 0;
  if ( 1 == pReg->bUpdateCom  ) time_reg = GetSysTicksValue( ) - GetEventTicks( EV_REGULATOR_START );
  
  if ( fabs( pReg->Err ) <=  min_Err )
  {
    if ( 0 == pReg->bSetReached )
    {
      pReg->bSetReached  = 1; 
      pReg->bUpdateCom = 0;  // уставка достигнута, команда выполнена
      SaveSysTickCntEvent( EV_REGULATOR_REACHED );
    }else;
    pReg->preCom = pReg->Com;
    return 1;    
  }else
  {
    if ( ( 2*min_Err > pReg->Com ) && ( fabs( pReg->relErr ) <= 2*min_Err ) && ( time_reg > 500 ) )
    {
      pReg->bUpdateCom  = 0;
      pReg->bSetReached   = 1;
      pReg->bIdSaturation = 0;
      pReg->preCom = pReg->Com;      
    }else;
    
    uint16_t to_ms =  REG_ERROR_TIME_OUT;
    
    if ( time_reg > to_ms )
    {
      time_reg = 0;
      pReg->bSetTimeOut = 1;  
      pReg->preCom = pReg->Com;
      pReg->bSetReached = 0;
      gState.bit.RegError =  1;
      //Ошибка регулятора - запустить таймер ожидания  отработки регулятора
      SaveSysTickCntEvent( EV_REGULATOR_ERROR );       
    }
    else if ( pReg->bSetTimeOut ) 
    {
      //pReg->bSetTimeOut = 0;
    }    
    return 0;
  }
}// IsRegStable()

/**
  * @brief  
  * @param  
  * @retval	  
  */
void  RegErrorProcess( void )
{
  if (  gState.bit.bUpdateCom )
  {
    UpDateCom( mbRegSet.Current );  
    gState.bit.bUpdateCom = 0;
    gState.bit.RegBlock = 0;
  }else;
    
  if ( 1 == gState.bit.bUpdateCom && (0!= mbRegSet.Current))
  {
    SetMode( eAuto );    
  }else{}
  
  if ( (1 == gState.bit.RegError) && (1== pReg->bEnDis) )  // Ошибка регуляторв - выключаем
  {
//    if (fabs(  GetSysTicksValue( ) - GetEventTicks( EV_REGULATOR_ERROR ) ) >  REG_ERROR_TIME_OUT )
//    {
//      SaveSysTickCntEvent( EV_REGULATOR_OFF );
//      SetPhase( pReg->pwm/2 );
//      RegOnOff( _OFF );    
//    }
  }
  if ( pReg->bSetTimeOut ) // Повторное включение регулятора
  {
    if ( ProcessSysTickCntEvent(REG_OFF_TIME_OUT,  EV_REGULATOR_OFF, _OFF)) //(fabs(  GetSysTicksValue( ) - GetEventTicks( EV_REGULATOR_OFF ) ) > REG_OFF_TIME_OUT )  
    {
      pReg->bSetTimeOut = 0;
      UpDateCom( mbRegSet.Current );
      RegOnOff( _ON );
      gState.bit.RegBlock = 0;
    }
  }
  
  if (//(mbRegStatus.status.autoManual == 1)&&
      ( gState.bit.bEv3Comp6 || gState.bit.bEv1Comp2 || mbRegStatus.status.on_off )
        )
  {
    if ( ProcessSysTickCntEvent( REG_ERROR_TIME_OUT,  EV_CURR_PROTECT_1, _OFF) || ProcessSysTickCntEvent(REG_ERROR_TIME_OUT,  EV_CURR_PROTECT_2, _OFF) )
    {
      if (mbRegStatus.status.autoManual == 1)RegOnOff( _ON );
      gState.bit.bEv3Comp6 = 0;
      gState.bit.bEv1Comp2 = 0;
      gState.bit.RegBlock = 0;
      ////SetPhase( pReg->pwm/2 );
      if (0 == mbRegStatus.status.on_off) StartPWM();
    }
  } 
  
  if ( ProcessSysTickCntEvent( COM_EVENT_TIME_OUT,  EV_OVER_CURR_1, _OFF) || 
       ProcessSysTickCntEvent( COM_EVENT_TIME_OUT,  EV_OVER_CURR_2, _OFF) )
  {
    gState.cntExtIrq0 = gState.cntExtIrq1 = 0;
  }else;
} // RegErrorProcess()


/**
  * @}
  */
/**
  * @}
  */
 
/** (END OF FILE  : Regulator.c) 
*******************************/ 
