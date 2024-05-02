/*******************************************************************************
*
* Copyright (C) 2022 Sharopin Yuri
*
* File              : StateMashine.h
* Compiler          : IAR EW ARM 8.32
* Version           : 0.0
* Created File      : 28.09.2022
* Last modified     : 28.09.2022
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
#ifndef __STATE_MASHINE_H__ 
#define __STATE_MASHINE_H__ 
/*===============================[ SPECIAL ]===================================*/ 
                       // Блок операторов условной компиляции 
/*===============================[ IMPORT DECLARATIONS ]=======================*/
/* ----------------------------- [ System includes   ]-------------------------*/
#include "stm32f3xx_hal.h"
/* ------------------------------[ Platform includes ]-------------------------*/
//#include   <> // IDE, OS
#ifdef __cplusplus
 extern "C" {
#endif

#include <stdbool.h>
#include "main.h"
/*-------------------------------[ Standart libs     ]-------------------------*/
//#include   <> // 
/* ------------------------------[ Application level ]-------------------------*/

#include   "MB_RegComm.h"

/*===============================[ PUBLIC CONSTANTS ]=======================*/ 
// Все частные #defines и constants должны быть объявлены в данном разделе. 

#define     SYS_TICK_DIV_10    10
#define     SYS_TICK_DIV_100   100
#define     SYS_TICK_DIV_1000  1000

/*===============================[ TYPE DEFINITIONS ]==========================*/

typedef  enum
{
  ST_IDLE   ,
  ST_ON     ,
  ST_OFF    ,
  ST_INPUT  ,
  ST_OUTPUT ,
  ST_ADC    ,
  ST_SET_PHASE,
  ST_REGULATOR,
  ST_REGULATOR_ERROR,
  ST_MOD_BUS,
  
  ST_HIGHT_PROCESS,
  ST_MEDIUM_PROCESS,
  ST_SLOW_PROCESS,
  
  ST_PID_WRITE  ,
  
  ST_FAULT_DRV1 ,
  ST_FAULT_DRV2 ,
  
  ST_Ev1Comp2   ,
  ST_Ev3Comp6   ,
  
  ST_HtimFlt3   ,
  ST_HtimEv4    ,
  
  ST_OVER_TEMPER,
  
  ST_CALC_SLOPE,
  
  ST_ERROR,
  ST_END
} M_State_t;

/*
*
*/
typedef struct
{
  uint16_t bIdle             : 1;
  uint16_t Input             : 1;
  uint16_t Otput             : 1;
  uint16_t Adc               : 1; // 
  uint16_t SetPhase          : 1;
  uint16_t Regul             : 1;
  uint16_t RegError          : 1; 
  uint16_t RegBlock          : 1; 
  uint16_t ModBus            : 1;
  
  uint16_t bSysTic10         : 1;
  uint16_t bSysTic100        : 1;
  uint16_t bSysTic1000       : 1;
  
  uint16_t bFlt2Drv1         : 1;  // Выход аварии драйвера 1 Flt2
  uint16_t bFlt3Drv2         : 1;  // Выход аварии драйвера 2 Flt3
                             
  uint16_t bEv1Comp2         : 1;  // COMP2 (PA7 )  Curr1
  uint16_t bEv3Comp6         : 1;  // COMP6 (PB11)  Curr2
  uint16_t bHtimFlt3         : 1;
  uint16_t bHtimEv4          : 1;  
  uint16_t bHtimEv7Thermo    : 1;  // Тепловая защита
                             
  uint16_t bCmdOnOffPWM      : 1;  // 
  uint16_t bUpdateCom        : 1;
  
  uint16_t bUpdatePID_P      : 1;
  uint16_t bUpdatePID_I      : 1;
  uint16_t bUpdatePID_D      : 1;
  
  uint16_t bUpdatePID        : 1;
  
  uint16_t bSetProcess       : 1;
  uint16_t bSetPwm1          : 1;
  uint16_t bUpdateSet        : 1; // Изменение с ВУ уставки тока или ШИМ
 
  uint16_t bChangeAddr       : 1;
  
  uint16_t bHardError        : 1;
  
  uint16_t bEepromFormat     : 1; // 1- formating OK
  uint16_t bEepromRead       : 1;
  uint16_t bEepromWrite      : 1;
  uint16_t bDac1Shift        : 1;
  uint16_t bDac2Shift        : 1;
  uint16_t bFirstChange      : 1;
  uint16_t bLastChange       : 1;
  
                             
  uint16_t Error             : 1;
}StBit_t;

typedef  enum
{
  EV_IDLE       ,           // 0
  EV_COMMAND    ,           // 1
  EV_MB_CONNECT ,           // 2
  EV_ADC_DATA   ,           // 3  
  EV_REGULATOR_REACHED  ,   // 4
  EV_REGULATOR_ERROR ,      // 5
  EV_REGULATOR_START ,      // 6
  EV_REGULATOR_OFF  ,       // 7
  EV_CURR_PROTECT_1 ,       // 8
  EV_CURR_PROTECT_2 ,       // 9
  
  EV_OVER_CURR_1 ,       // 9
  EV_OVER_CURR_2 ,       // 10 
  
  EV_COUNTS  
}eEvent_t;

typedef struct
{
  M_State_t st;
  StBit_t   bit;
  eEvent_t  Events;  
  uint32_t  tick[ EV_COUNTS ];
  uint16_t cntError;
  
  uint32_t cntExtIrq0;
  uint32_t cntExtIrq1;  
  
}State_t;

typedef struct
{
  float ph1;
  float ph2;
} InitPhase_t;

typedef enum
{
  eManual   = 0,
  eAuto     = 1
} Mode_t;


/*===============================[ EXTERN VAR ]================================*/ 
extern    uint32_t      gSec;
extern    InitPhase_t   gPh; 
extern    State_t       gState;

extern    uint16_t      ProcessTable[ 24 ];
extern    RgCntrl_t     gCntrl;
extern    Cntrl_t       gTechn;

extern    uint32_t cntAdcDma;

/*===============================[ PSEUDO/INLINE FUNCTIONS ]===================*/ 
//inline                 // Inline функции (методы класса)
                       
/*===============================[ EXPORTED FUNCTIONS ]========================*/ 
void StateMashine( void );

void CompCurr1StateIrq(void);
void CompCurr2StateIrq(void);
void PhaseFailure( void );
void HRTIM_FaultProcess( void );

void ThermoFault( void );
void FaultDrv( void );
void StartPWM( void );
void StopPWM( void );

void ClrInputFault( void );

void    getADC( void );
uint8_t ModeIs( Mode_t);
void    SetMode( Mode_t s);
/*===============================[ END REDEFINITION DEFENCE]===================*/ 
                         // Окончание однократно включаемого h-файла
                       
#endif
/** (END OF FILE  : StateMashine.h) 
*******************************/
 
