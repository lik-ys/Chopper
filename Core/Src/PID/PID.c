/*******************************************************************************
*
* Copyright (C) 2009 Sharopin Yuri
*
* File              : PID.c
* Compiler          : IAR EWAARM 5.11a
* Version           : 0.0
* Last modified     : 01.03.2009
*
* Support mail      : yshar@ngs.ru
*
* Target MCU        : MCU: AT91SAM7x256 @ (Xtal = MHz | CPUclk = MHz)
* Description       : ПИД - регулятор
*                   :

* Hardware          : .sch .pcb
*
********************************************************************************/

/*===============================[ IMPORT DECLARATIONS ]=======================*/
// Все системные, библиотечные и заголовочные файлы
#include    "main.h"    //
#include    "PID.h"

ConfigReg_t CoefPID = {100,10,0};

float CalcPID( SPid_t * pid )
{
  float pTerm = 0,  dTerm = 0, iTerm = 0;

  pTerm = (pid->pGain) * pid->Err;

  // Проверка на насыщение
  //pid->reg.bit.bSaturation
  if ( ( 0 == pid->reg.bit.bSaturIntegral ) && ( 0 == pid->reg.bit.bSaturation ) && (0 == pid->reg.bit.bSaturOut) )
    pid->iState += pid->Err;

  if  ( pid->iState > pid->iMax )
  {
    pid->iState = pid->iMax;
    if ( 0 == pid->reg.bit.bSaturIntegral ) { DBG_ITM_Event( ITM_CH4,  444 ); pid->reg.bit.bSaturIntegral = 1;  }
  }
  else pid->reg.bit.bSaturIntegral = 0;

  if ( pid->iState < pid->iMin )
  {
    pid->iState = pid->iMin;
    if ( 0 == pid->reg.bit.bSaturIntegral ) { DBG_ITM_Event( ITM_CH4,  222 ); pid->reg.bit.bSaturIntegral = 1; }
  }
  else pid->reg.bit.bSaturIntegral = 0;

  iTerm = (pid->iGain) * pid->iState;  // calculate the integral term

  dTerm = (pid->dGain) * (pid->Err - pid->dState);

  pid->dState = pid->Err;

  return  (pTerm + iTerm + dTerm ); 
}

float Calc_iState( SPid_t * pid, float out )
{
  float pTerm = pid->pGain * pid->Err;
  float dTerm = (pid->dGain) * (pid->Pos - pid->dState);
  float iState = out - pTerm - dTerm - pid->cProp;

  return pid->iState = iState;
}

/** (END OF FILE  : PID.c)
*******************************/