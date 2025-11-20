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
    
  static    SPid_t  PID =  { 0, 0, -10000*4095, 10000*4095 };
  static    SPid_t  PID1 = { 0, 0, -10000*4095, 10000*4095 };
  static    SPid_t  PID2 = { 0, 0, -10000*4095, 10000*4095 };
  
  SPid_t*   pReg1;
  SPid_t*   pReg2;

  SPid_t*   pReg;                // структура регулятора ПИД  
  
  extern Mode_t   gManAvt;
  
/*===============================[ PRIVATE PSEUDO FUNCTIONS ]==================*/ 
// Все макросы должны быть объявлены в этом разделе.  
/*===============================[ PRIVATE FUNCTIONS ]=========================*/ 
// Все частные функции, используемые в данном исходном файле.
  bool IsRegStable( SPid_t* );
  void FixCommand( SPid_t*  );
/*===============================[ PUBLIC FUNCTIONS ]==========================*/
// Все экспортируемые фукнции.

/**
* @brief  инициализация параметров регулятора
* @param  
* @retval 
*/  
void InitReg( void )  
{
  pReg  = &PID; pReg1  = &PID1; pReg2  = &PID2;
  pReg->dState  = 0;  pReg->iState  = 0;  
  pReg1->dState = 0;  pReg1->iState = 0;
  pReg2->dState = 0;  pReg2->iState = 0;
  pReg1->fCom = 0.0;  pReg2->fCom = 0.0;
  
  pReg->reg.word = 0;  pReg1->reg.word = 0;  pReg2->reg.word = 0;
  pReg->pwm_max = 100 - PH_SHIFT;  pReg1->pwm_max = 100 - PH_SHIFT;  pReg2->pwm_max = 100 - PH_SHIFT;
  pReg->pwm_min = PH_SHIFT;   pReg1->pwm_min = PH_SHIFT;   pReg2->pwm_min = 1;  
  
  pReg1->min_Err = MIN_REGULATOR_ERROR;
  pReg2->min_Err = MIN_REGULATOR_ERROR;
  pReg1->pwm = 0; 
  pReg2->pwm = 0;  
  pReg1->start_pwm = (TIM_PERIOD_B / 100 ) * 90;
  pReg2->start_pwm = (TIM_PERIOD_B / 100 ) * 90; 

  pReg->Com = 0;  
  
  pReg1->pGain = PID_P / PID_KOEFF_P; 
  pReg1->iGain = PID_I / PID_KOEFF_I; 
  pReg1->dGain = PID_D / PID_KOEFF_D; 

  pReg1->Com = 0;   

  pReg2->pGain = PID_P / PID_KOEFF_P; 
  pReg2->iGain = PID_I / PID_KOEFF_I; 
  pReg2->dGain = PID_D / PID_KOEFF_D; 

  pReg2->Com = 0;   
}// InitReg( )

/**
* @brief  Обновление уставки 
* @param  
* @retval 
*/
void UpDateCom( uint32_t com )
{
  pReg->Com = com;  
  pReg1->Com = com/2;
  pReg2->Com = com/2;
  
  gState.bit.bUpdateCom = 1;   
  
  pReg1->reg.bit.bUpdateCom = pReg2->reg.bit.bUpdateCom = 1;
    
  pReg->reg.bit.bUpdateCom = 1;
  pReg->reg.bit.bSetReached  = 0;
  pReg->reg.bit.bSetTimeOut  = 0;
  pReg->reg.bit.bSaturOut = 0;
  
  pReg1->reg.bit.bSetReached  = 0;
  pReg1->reg.bit.bSetTimeOut  = 0;
  pReg1->reg.bit.bSaturOut = 0;
  
  pReg2->reg.bit.bSetReached  = 0;
  pReg2->reg.bit.bSetTimeOut  = 0;
  pReg2->reg.bit.bSaturOut = 0;
  
  if ( 0 != mbRegSet.I && 0 != mbRegSet.P) 
  {
    pReg1->pGain = mbRegSet.P / PID_KOEFF_P;
    pReg1->iGain = mbRegSet.I / PID_KOEFF_I;    
    pReg1->dGain = mbRegSet.D / PID_KOEFF_D;
    
    pReg2->pGain = mbRegSet.P / PID_KOEFF_P;
    pReg2->iGain = mbRegSet.I / PID_KOEFF_I;  
    pReg2->dGain = mbRegSet.D / PID_KOEFF_D;
  }
}// UpDateCom()

/**
  * @brief  Установка угла открыти для двух ключей одновременно
  * @param  
  * @retval	 
  */

void  SetPhase( int32_t phase )
{
  float   data;
  
  static  int16_t pre_data = 0; 
      
  if ( fabs( phase -  pre_data ) > 15 ) 
       pre_data =  phase;
  else;// return;                                        939
  
  if ( PH_SHIFT >= phase )    {
    phase = PH_SHIFT;
    WR_DEBUG("error");
  }
  if ( phase > TIM_PERIOD_B)  {
    WR_DEBUG("error");
    phase = TIM_PERIOD_B - 5;
  }
  
  data = (TIM_PERIOD_B - PH_SHIFT) * phase / TIM_PERIOD_B;
  
  if ( ( 0 == pReg->reg.bit.bSaturOut) /*&& (data > 5)*/ && (data < TIM_PERIOD_B) )
  {
    if ( TIM_PERIOD_B >= ( gPh.ph1 + data ) + PH_SHIFT )
    {
      hhrtim1.Instance->sTimerxRegs[ HRTIM_TIMERINDEX_TIMER_B ].CMP1xR  = (uint16_t)floor( gPh.ph1 ); 
      hhrtim1.Instance->sTimerxRegs[ HRTIM_TIMERINDEX_TIMER_B ].CMP2xR  = (uint16_t)floor( gPh.ph1  + data ); 
      
    }else  if ( TIM_PERIOD_B < ( gPh.ph1 + data ) - PH_SHIFT)
    {
      hhrtim1.Instance->sTimerxRegs[ HRTIM_TIMERINDEX_TIMER_B ].CMP1xR  = (uint16_t)floor( gPh.ph1 ); 
      hhrtim1.Instance->sTimerxRegs[ HRTIM_TIMERINDEX_TIMER_B ].CMP2xR  = (uint16_t)floor( fabs(gPh.ph1 + data - TIM_PERIOD_B)); 
    }  
    if ( TIM_PERIOD_B >= ( gPh.ph2 + data ) + PH_SHIFT )
    { 
      hhrtim1.Instance->sTimerxRegs[ HRTIM_TIMERINDEX_TIMER_B ].CMP3xR  = (uint16_t)floor( gPh.ph2 );
      hhrtim1.Instance->sTimerxRegs[ HRTIM_TIMERINDEX_TIMER_B ].CMP4xR  = (uint16_t)floor( gPh.ph2  + data);
      
    }else  if ( TIM_PERIOD_B < ( gPh.ph2 + data ) - PH_SHIFT)
    {
      hhrtim1.Instance->sTimerxRegs[ HRTIM_TIMERINDEX_TIMER_B ].CMP3xR  = (uint16_t)floor( gPh.ph2 );
      hhrtim1.Instance->sTimerxRegs[ HRTIM_TIMERINDEX_TIMER_B ].CMP4xR  = (uint16_t)floor( fabs(gPh.ph2 + data - TIM_PERIOD_B));      
    }      
  }else;  
} // SetPhase()

/**
  * @brief  Управления угом открытия двух силовых ключей
  * @param  phase - угол открытия в счетных значения таймера-счетчика, ch- номер ключа
  * @retval	  
  */
void SetChPhase( int32_t phase, NumParams_t ch )
{  
  SPid_t*   p_reg;
  
  if ( ch == CURR_1)  p_reg = pReg1;
  if ( ch == CURR_2)  p_reg = pReg2;
    
  if ( NULL == p_reg ) return;
                                                          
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
    phase = TIM_PERIOD_B - 100;
  
  }else;
  
  data = (TIM_PERIOD_B - PH_SHIFT) * phase / TIM_PERIOD_B;
  
  if ( ( 0 == p_reg->reg.bit.bSaturOut) /*&& (data > 5)*/ && (data < TIM_PERIOD_B) )
  {  
    switch( ch )
    {
    case CURR_1:
      if ( TIM_PERIOD_B >= ( gPh.ph1 + data ) + PH_SHIFT )
      {
        hhrtim1.Instance->sTimerxRegs[ HRTIM_TIMERINDEX_TIMER_B ].CMP1xR  = (uint16_t)floor( gPh.ph1 ); 
        hhrtim1.Instance->sTimerxRegs[ HRTIM_TIMERINDEX_TIMER_B ].CMP2xR  = (uint16_t)floor( gPh.ph1  + data ); 
        
      }else  if ( TIM_PERIOD_B < ( gPh.ph1 + data ) - PH_SHIFT)
      {
        hhrtim1.Instance->sTimerxRegs[ HRTIM_TIMERINDEX_TIMER_B ].CMP1xR  = (uint16_t)floor( gPh.ph1 ); 
        hhrtim1.Instance->sTimerxRegs[ HRTIM_TIMERINDEX_TIMER_B ].CMP2xR  = (uint16_t)floor( fabs(gPh.ph1 + data - TIM_PERIOD_B)); 
      }       
      break;
    case CURR_2:
      if ( TIM_PERIOD_B >= ( gPh.ph2 + data ) + PH_SHIFT )
      { 
        hhrtim1.Instance->sTimerxRegs[ HRTIM_TIMERINDEX_TIMER_B ].CMP3xR  = (uint16_t)floor( gPh.ph2 );
        hhrtim1.Instance->sTimerxRegs[ HRTIM_TIMERINDEX_TIMER_B ].CMP4xR  = (uint16_t)floor( gPh.ph2  + data);
        
      }else  if ( TIM_PERIOD_B < ( gPh.ph2 + data ) - PH_SHIFT)
      {
        hhrtim1.Instance->sTimerxRegs[ HRTIM_TIMERINDEX_TIMER_B ].CMP3xR  = (uint16_t)floor( gPh.ph2 );
        hhrtim1.Instance->sTimerxRegs[ HRTIM_TIMERINDEX_TIMER_B ].CMP4xR  = (uint16_t)floor( fabs(gPh.ph2 + data - TIM_PERIOD_B));      
      }       
      break;
    }
  }
} // SetChPhase()

/**
  * @brief Включение,выключение регулятора по команде
  * @param  
  * @retval 
  */
void RegOnOff( SPid_t* preg, uint16_t Enable )
{  
  if ( NULL == pReg ) return;
  
  if ( preg->reg.bit.bEnDis == Enable ) 
  {
    return; 
  }else 
    preg->reg.bit.bEnDis = Enable;
  
  gState.bit.RegBlock  = 0;
  if ( _OFF == Enable )
  {
    pReg1->Pos = 0;
    pReg2->Pos = 0;
    preg->start_pwm = (TIM_PERIOD_B / 100 ) * 90;
    preg->pwm = 0;
    preg->reg.bit.bIdSaturation = 0;
    preg->reg.bit.bUpdateCom  = 0;
    preg->reg.bit.bSaturation = 0;
    preg->reg.bit.bSaturIntegral = 0;
    preg->reg.bit.bSaturOut = 0;
    preg->reg.bit.bSetReached = 0;
    preg->iState = 0;
    preg->preCom = 0;
    SaveSysTickCntEvent( EV_REGULATOR_OFF );

  }else
  {
    SaveSysTickCntEvent( EV_REGULATOR_START ); // фиксация времени старта регуливарония 
  }
} // RegOnOff()

#define MINUS_PWM 500
/**
  * @brief Стабилизация двухконтурная. Вычисление углов открытия двух ключей.
  * @param  
  * @retval 
  */
void Regulator2ch( void )
{  
  if ( NULL == pReg ) return;
  
  if ( gManAvt != eAuto) return;
  if ( 
      (0 == mbRegStatus.bit.bOnOffPwr )) return;
  
  if (0 == gState.bit.Regul) return;// устанавливаем при завершении измерений
  gState.bit.Regul = 0;
 
  int32_t static tmpf1 = 0;
  int32_t static tmpf2 = 0;
  int32_t data1, data2;
  
  data1 = (int)floor( fVal[ eCurrent1 ]);
  data2 = (int)floor( fVal[ eCurrent2 ]);
  
  data1 = (uint32_t) floor(((1/N_FILTERS_)  * data1 ) + ((N_FILTERS_ - 1) * (tmpf1 / N_FILTERS_)));
  data2 = (uint32_t) floor(((1/N_FILTERS_)  * data2 ) + ((N_FILTERS_ - 1) * (tmpf2 / N_FILTERS_)));
  
  pReg1->Pos = data1;
  tmpf1  = data1;
  pReg2->Pos = data2;
  tmpf2  = data2;  
    
  pReg1->preErr = pReg1->Err;   pReg2->preErr = pReg2->Err;
  pReg1->Err = pReg1->Com - pReg1->Pos;
  if (0 != pReg1->Com) pReg1->relErr = (int)floor( 100.0 * ((float)pReg1->Err / (float)pReg1->Com ) );
  pReg2->Err = pReg2->Com - pReg2->Pos;
  if (0 != pReg2->Com) pReg2->relErr = (int)floor( 100.0 * ((float)pReg2->Err / (float)pReg2->Com ) );  
  
  int static pwm1=0, pwm2=0;
  if ( 1 == IsRegStable( pReg1 ) )
  {
    pReg1->Err = pReg1->Err;
  }else
  {
    float out1 = CalcPID( pReg1 );
    pwm1 = (int)floor( out1 );
    pwm1 += pReg1->start_pwm; 
    if ( pwm1 < 0 ) {
      pwm1 += pReg1->pwm;
      if (pwm1 < 0) 
      {
        pwm1 = 0;
        pReg1->reg.bit.bSaturOut = 1;
      }
    }else
      pReg1->reg.bit.bSaturOut = 0;
    if (pwm1 > TIM_PERIOD_B-MINUS_PWM) 
    {
      pReg1->reg.bit.bSaturOut = 1;
      pwm1 =   TIM_PERIOD_B - MINUS_PWM;
    }
    else
      pReg1->reg.bit.bSaturOut = 0;    
  }
  if ( 1 == IsRegStable( pReg2 ) )
  {
    pReg2->Err = pReg2->Err; 
  }else
  {
    float out2 = CalcPID( pReg2 );
    pwm2 = (int)floor( out2 );
    pwm2 += pReg2->start_pwm;    
    if ( pwm2 < 0 ){ 
      pwm2 += pReg1->pwm;
      if (pwm2 < 0)
      {
        pwm2 = 0;
        pReg2->reg.bit.bSaturOut = 1;
      }
    }else
      pReg2->reg.bit.bSaturOut = 1; 

    if (pwm2 > TIM_PERIOD_B-MINUS_PWM)
    {
      pReg2->reg.bit.bSaturOut = 1;
      pwm2 =   TIM_PERIOD_B-MINUS_PWM;
    }else 
      pReg2->reg.bit.bSaturOut = 0;    
  }
  
  if ( 0 == mbRegStatus.bit.bAutoManualM )
  {
    mbRegStatus.bit.bAutoManualM = 1;    
  }
  if ( 1 == ModeIs( eManual) )
  {
      SetMode(eAuto);      
  }else;
  
  SetChPhase( pwm1, CURR_1 ); 
  pReg1->pwm = pwm1;

  SetChPhase( pwm2, CURR_2 );
  pReg2->pwm = pwm2;
  
  HAL_GPIO_TogglePin( Test_Toggle2_GPIO_Port, Test_Toggle2_Pin );
  
  FixCommand( pReg1 );
  FixCommand( pReg2 );
} // Regulator2ch()

/* Контроль насыщения регулятора
*
*/
void FixCommand( SPid_t* preg )
{
  if ( REG_COM_DIFF > fabs( preg->Com - preg->preCom ) )
  {
    preg->reg.bit.bSaturOut = 0;
    preg->reg.bit.bIdSaturation = 0;
    preg->reg.bit.bSaturation = 0;
    
    if ( preg->iState >= preg->iMax ) preg->iState -= 2;
    if ( preg->iState == preg->iMin ) preg->iState += 2;   
    
    preg->preCom =  preg->Com;    
  }else{
    if ( 1 == gState.bit.bUpdateCom ) 
    {      
      gState.bit.bUpdateCom = 0;
      SaveSysTickCntEvent( EV_REGULATOR_START );
    }
  }
  // Сброс бит, при смене знака ошибки
  if (0 == preg->reg.bit.bSetReached)
  if ( ((preg->Err > 0) && (preg->preErr < 0 )) || ((preg->Err < 0) && (preg->preErr > 0)) )
  {
    preg->reg.bit.bSaturOut     = 0;
    preg->reg.bit.bIdSaturation = 0;
    preg->reg.bit.bSaturation   = 0;    
    //preg->iState =  0.0;
  }else;    
}// FixCommand()

/*  Проверка достижения уставки по параметрам ошибки и времени регулирования
**  
*/
bool IsRegStable( SPid_t* p_reg )
{
  if ( NULL == p_reg ) return 0;
  
  uint32_t static time_reg = 0;  // время регулирования 
  if ( 1 == p_reg->reg.bit.bUpdateCom  ) time_reg = GetSysTicksValue( ) - GetEventTicks( EV_REGULATOR_START );
  
  if ( fabs( p_reg->Err ) <=  p_reg->min_Err )
  {
    if ( 0 == p_reg->reg.bit.bSetReached )
    {
      p_reg->reg.bit.bSetReached  = 1; 
      p_reg->reg.bit.bUpdateCom = 0;  // уставка достигнута, команда выполнена
      SaveSysTickCntEvent( EV_REGULATOR_REACHED );
    }else;
    p_reg->preCom = p_reg->Com;
    return 1;    
  }else
  {
    if ( ( 2*p_reg->min_Err > p_reg->Com ) && ( fabs( p_reg->relErr ) <= 2*p_reg->min_Err ) && ( time_reg > 500 ) )
    {
      p_reg->reg.bit.bUpdateCom  = 0;
      p_reg->reg.bit.bSetReached   = 1;
      p_reg->reg.bit.bIdSaturation = 0;
      p_reg->preCom = p_reg->Com;      
    }else;
    
    uint16_t to_ms =  REG_ERROR_TIME_OUT;
    
    if ( time_reg > to_ms )// проверка по времени регулирования 
    {
      time_reg = 0;
      p_reg->reg.bit.bSetTimeOut = 1;  
      p_reg->preCom = p_reg->Com;
      p_reg->reg.bit.bSetReached = 0;
      gState.bit.RegError =  1;
      //Ошибка регулятора - запустить таймер ожидания  отработки регулятора
      SaveSysTickCntEvent( EV_REGULATOR_ERROR );       
    }
    else if ( p_reg->reg.bit.bSetTimeOut ) 
    {
      //pReg->reg.bit.bSetTimeOut = 0;
    }    
    return 0;
  }
}// IsRegStable()

/**
  * @brief  Обработка ошибок процесса регулирования и переключение режима работы силовой ячейки с автоматического на ручной
  * @param  Автоматический режим (стабилизации по току) вклюячается при не нулевой уставе тока
  * @retval	  
  */
void  RegErrorProcess( void )
{
  if (  gState.bit.bUpdateCom )
  {
    UpDateCom( mbRegSet.Current );  
    //gState.bit.bUpdateCom = 0;  // на 3 ячеки регуляттор  не работает - не включается...
    gState.bit.RegBlock = 0;
  }else;
    
  if ( 1 == gState.bit.bUpdateCom && (0!= mbRegSet.Current))
  {
    if ( eAuto != gManAvt) SetMode( eAuto );    
  }else{}
  
  if ( pReg->reg.bit.bSetTimeOut ) // Повторное включение регулятора
  {
    if ( ProcessSysTickCntEvent(REG_OFF_TIME_OUT,  EV_REGULATOR_OFF, _OFF))  
    {
      pReg->reg.bit.bSetTimeOut = 0;
      UpDateCom( mbRegSet.Current );
      RegOnOff( pReg1, _ON );
      RegOnOff( pReg2, _ON );
      gState.bit.RegBlock = 0;
    }
  }
  
  if (( gState.bit.bEv3Comp6 || gState.bit.bEv1Comp2 || mbRegStatus.bit.bOnOffPwr )  )
  {
    if ( ProcessSysTickCntEvent( REG_ERROR_TIME_OUT,  EV_CURR_PROTECT_1, _OFF) || ProcessSysTickCntEvent(REG_ERROR_TIME_OUT,  EV_CURR_PROTECT_2, _OFF) )
    {
      if ( mbRegStatus.bit.bAutoManualM == 1)
      {
        RegOnOff(pReg1, _ON ); RegOnOff(pReg2, _ON ); 
      }
      gState.bit.bEv3Comp6 = 0;
      gState.bit.bEv1Comp2 = 0;
      gState.bit.RegBlock = 0;
      if ( 0 == mbRegStatus.bit.bOnOffPwr ) StartPWM();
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
