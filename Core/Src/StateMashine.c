/*******************************************************************************
*
* Copyright (C) 2022 Sharopin Yuri
*
* File              : StateMashine.c
* Compiler          : IAR EWA 8.32
* Version           : 0.0
* Created File      : 28.09.2022
* Last modified     : 28.09.2022
*
* Support mail      : yshar@ngs.ru
*
* Target MCU        : MCU: stm32f334 @ (Xtal = MHz | CPUclk = MHz)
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
// TODO
// soft start - плавный разворот
// после выключения по компаратору - пауза (10мс)  - опять выключаем таймер
    
    /*

  1. контроль фаз - [OBRIV_FASA]-InPhaseFailure(PB3) - только информирование ВУ
  2. термозащита  - [TERMO_DIN_EEV7]- Ev7_Thermo(PB4)- 
  3. защита драйвера 1 - [DRV1] 
  4. защита драйвера 2 - [DRV2] 
  5. over current 1 - [] COMP2
  6. over current 2 - [] COMP6

*/

/*===============================[ IMPORT DECLARATIONS ]=======================*/ 
                      // Все системные, библиотечные и заголовочные файлы 
/* ----------------------------- [ System includes   ]-------------------------*/
//#include   <> //  MCS 
/*-------------------------------[ Platform level    ]-------------------------*/
//#include   <> //  IDE, OS
/*-------------------------------[ Standart libs     ]-------------------------*/
//#include   <> // 
/*-------------------------------[ Application Level ]-------------------------*/

#include    "StateMashine.h"          //
#include    "addres.h"    
#include    "main.h"
#include    "Analog.h"  
#include    "Regulator.h"
#include    "Slope\SlopeCntrl.h" 
#include    "mb.h"  
#include    "modbus.h"
#include    "SysTikc.h"
#include    "MB_RegComm.h"
#include    "ee.h"
#include    "PID\pid.h"
    

/*===============================[ PRIVATE CONSTANTS ]=========================*/ 
// Все частные #defines и constants должны быть объявлены в данном разделе. 
/*===============================[ PRIVATE TYPES ]=============================*/ 
// Все частные типы, которые используются в данном исходном файле, должны быть объявлены в данном разделе.  
/*===============================[ PRIVATE VARIABLES ]=========================*/ 
// В этом разделе объявляются все частные переменные.  
/*===============================[ PUBLIC  VARIABLES ]=========================*/ 
// Все глобальные переменные должны быть заданы в этом разделе. 

  InitPhase_t gPh;  
  
  uint16_t  gPhase;     // TODO
  
  State_t   gState = { ST_IDLE, 0, 0,};
  Mode_t    gManAvt = eManual;
  RgCntrl_t   gCntrl = { 0,};
  Cntrl_t   gTechn;
  
  uint32_t  gSec = 0;
  
  uint16_t StSync = 0;
  
  HAL_StatusTypeDef  HAL_st;  
    
  uint16_t ProcessTable[ 24 ];  

  uint32_t cntAdcDma = 0; // for debug
  
  extern uint16_t DataADC[ 4 ];
  extern float error;
  extern ADC_HandleTypeDef hadc1;

  extern uint16_t gAddr;
  
/*===============================[ PRIVATE PSEUDO FUNCTIONS ]==================*/ 
// Все макросы должны быть объявлены в этом разделе.  
/*===============================[ PRIVATE FUNCTIONS ]=========================*/ 
// Все частные функции, используемые в данном исходном файле.
  void  getADC( void );
  void  InitPhase( void );
  void  TestWritePid( void );  
/** @defgroup 
  * @{
  */ 
/**
  * @}
  */
/*===============================[ PUBLIC FUNCTIONS ]==========================*/
// Все экспортируемые фукнции.
   
/*
*
*/    
uint8_t ModeIs( Mode_t mode )
{
  if ( mode == gManAvt ) return 1;
  else return 0;
}//ModeIs();

/*
*
*/
void SetMode( Mode_t mode )
{
  gManAvt = mode;
  switch( mode ) 
  {
  case eManual: 
    SetStRegComm( BIT_ST_UNIT_AUTO_MANUAL ); break;
  case eAuto: 
    ClrStRegComm( BIT_ST_UNIT_AUTO_MANUAL ); break;
  default:;
  }
}// SetMode();

///*
//*
//*/
//void TechProcess( void ) 
//{
//  switch( gTechn.Process )
//  {
//  case ePROCESS_WAITING    :
//    mbRegStatusRocess.bit.bWaiting = 1;
//    break;
//  case ePROCESS_BURN       :
//    mbRegStatusRocess.bit.bBurn  = 1;
//    break;
//  case ePROCESS_CUTTING    :
//    mbRegStatusRocess.bit.bCutting = 1;
//    break;
//  case ePROCESS_EXTINCTION :
//    mbRegStatusRocess.bit.bExtinguishing = 1;
//    break;
//  case ePROCESS_TRUE_HOLLE :
//    mbRegStatusRocess.bit.bTrueHole = 1;
//    break;
//  default:;
//  }
//} //TechProcess()

/**
  * @brief
  * @param  
  * @retval 
  */
void GetState ( void )
{
  if ( 1 == gTechn.Cntrl )
  {
    SetMBRg( REG_R_STATE_PROCESS, 1 );
  }else
    SetMBRg( REG_R_STATE_PROCESS, 0 );
 
  if ( gState.bit.bSysTic10 ) 
  {
    gState.st = ST_HIGHT_PROCESS; 
    gState.bit.bSysTic10 = 0;
  }
  if ( gState.bit.bSysTic100 ) 
  {
    gState.st = ST_MEDIUM_PROCESS; 
    gState.bit.bSysTic100 = 0;
  }
  if ( gState.bit.bSysTic1000 ) 
  {
    gState.st = ST_SLOW_PROCESS; 
    gState.bit.bSysTic1000 = 0;
  }  
  
  if ( 1 == gState.bit.bChangeAddr ) // todo
  {
    //InitDacBuf();
    gState.bit.bChangeAddr = 0;
  }else;  
  
  if ( ( 1 == gState.bit.bUpdatePID_P )|| ( 1 == gState.bit.bUpdatePID_I ) || ( 1 == gState.bit.bUpdatePID_D ) )
  {
    gState.bit.bUpdatePID = 1;
  }else;  
  
  if (gState.bit.bLastChange || gState.bit.bFirstChange )
  {
    gState.st = ST_CALC_SLOPE;    
  }
} //GetState();

/**
  * @brief
  * @param  
  * @retval 
  */
void StateMashine( void )
{   
  ADC_Process( );
    
  GetState( );
  
  RegErrorProcess(); 
  
  switch( gState.st )    // 
  {
    case ST_IDLE:  
      if ( MB_ENOERR != eMBInit( MB_RTU, gAddr, MB_NUM_USART, MB_BAUD_RATE, (eMBParity)MB_PAR_NONE ) )
      {
        MB_DEBUG("Ошибка инициализации протокола МБ_");   // ошибка инициализации протокола МБ
      }
      else {
        eMBEnable( );
      } 
      InitReg( );  ReadAddres( ); InitPhase( );
      ClrStRegComm( BIT_ST_UNIT_AUTO_MANUAL );
      gState.st = ST_INPUT;
      break;
    case ST_ON:
      gState.st = ST_INPUT;break;
    case ST_OFF:
      gState.st = ST_INPUT;break;
      
    case ST_PID_WRITE: // TODO TESTING
      //gState.bit.bEepromWrite = ee_write( EE_LastAddr, sizeof(CoefPID), (uint8_t*)&CoefPID );
//      if ( gState.bit.bEepromWrite )
//      {
//        gState.bit.bUpdatePID = 0;
//        EE_LastAddr += sizeof( CoefPID );        
//      }else;
      gState.st = ST_INPUT;
      break;
      
    case ST_INPUT:
      ReadAddres( );
      gState.st = ST_OUTPUT;
    case ST_MOD_BUS:
      if ( MB_EILLSTATE == eMBPoll( ) )      /*--- Обработка Событий ModBus ---*/
      {
        eMBEnable();
      }        
      break;      
      
    case ST_OUTPUT:  
      gState.st =  ST_ADC;
      break;  
      
    case ST_ADC:
      if ( eManual == gManAvt )  
      { 
        if (gState.bit.bSetPwm1 ) gState.st =  ST_SET_PHASE;  // RegOnOff( pReg, 0 );  
        RegOnOff( pReg1, 0 );  RegOnOff( pReg2, 0 );
        break;
      }
      else if ( eAuto == gManAvt )
      { 
        if ( 0 == gState.bit.RegBlock ) gState.st =  ST_REGULATOR;  
      }
    case ST_REGULATOR:
    case ST_REGULATOR_ERROR:     
      //if ( CNTRL_START == gCntrl.Cntrl ) 
        //Regulator( );
      Regulator2ch( );
      if ( ( 0 == pReg->Com ) &&  ( 0 == mbRegSet.Current ) )
      {
        gManAvt = eManual;
        mbRegStatus.bit.bAutoManualM = 0;
        RegOnOff(pReg, _OFF );
      }else 
      {
        gManAvt = eAuto;
        mbRegStatus.bit.bAutoManualM = 1;  // set Auto mode
        RegOnOff( pReg1,_ON );
        RegOnOff( pReg2,_ON );
      }        
      gState.st = ST_INPUT;
      break;      
  
    case ST_SET_PHASE:
      gState.st =  ST_INPUT;
      if (0 == gState.bit.bEv3Comp6 && 0 == gState.bit.bEv1Comp2) 
      {
        SetPhase( (TIM_PERIOD_B / 100 ) * mbRegSet.Pwm );  // TODO  точнось от 0 до 100%
        gState.bit.bSetPwm1 = 0;
      }
      break;      
      
    case ST_HIGHT_PROCESS:
      gState.st = ST_INPUT;
      break;
    case ST_MEDIUM_PROCESS:
      FaultDrv( );
      ThermoFault( );
      gState.st = ST_INPUT;
      break;  
    case ST_SLOW_PROCESS:
      PhaseFailure();      
      ReadAddres( ); 
      InitPhase();
      TestWritePid();
      gState.st = ST_INPUT;
      break;
      
    case ST_ERROR:              // TODO
      gState.bit.Error = 0;
      WR_DEBUG("Error \r\n");
      gState.st = ST_INPUT;
      break;
    case ST_CALC_SLOPE:
      CalcSlopeDacBuf( );
      gState.bit.bDac1Shift = 0;
      InitPhase();
      gState.st = ST_INPUT;
      gState.bit.bLastChange = gState.bit.bFirstChange = 0;
      break;      
    default:
      break;
  } // switch(  )   
} // StateMashine()

/**
  * @brief  
  * @param  
  * @retval	  
  */
void  getADC1( void )
{
//  HAL_GPIO_WritePin( LED1_GPIO_Port , LED1_Pin, GPIO_PIN_SET );
  HAL_ADC_Start(&hadc1);
  HAL_st = HAL_ADC_PollForConversion( &hadc1,10 );
  DataADC[ eVoltage ] = HAL_ADC_GetValue(&hadc1);
  fVal[ eVoltage  ]  = ConvADCtoFloat( AvAdc.Voltage, VOLT);
  //HAL_ADC_Stop( &hadc1 );
  
  HAL_ADC_Start(&hadc1);
  HAL_st = HAL_ADC_PollForConversion( &hadc1,10 );
  DataADC[ eCurrent1 ] = HAL_ADC_GetValue(&hadc1);
  fVal[ eCurrent1  ]  = ConvADCtoFloat( AvAdc.Current1, CURR_1);

  
  HAL_ADC_Start(&hadc1);
  HAL_st = HAL_ADC_PollForConversion( &hadc1,10 );
  DataADC[ eCurrent1 ] = HAL_ADC_GetValue(&hadc1); 
  fVal[ eCurrent2  ]  = ConvADCtoFloat( AvAdc.Current2, CURR_2);

  
  HAL_ADC_Start(&hadc1);
  HAL_st = HAL_ADC_PollForConversion( &hadc1,10 );   
  //DataADC[ eVManual ] = HAL_ADC_GetValue(&hadc1);    
  //fVal[ eVManual  ]  = ConvADCtoFloat( AvAdc.VManual, V_MANUAL);

//  HAL_GPIO_WritePin( LED1_GPIO_Port, LED1_Pin, GPIO_PIN_RESET );
  
  if ( HAL_TIMEOUT == HAL_st ) {
      HAL_GPIO_WritePin( ZUM_GPIO_Port, ZUM_Pin, GPIO_PIN_SET );
      HAL_Delay(2000);
      HAL_GPIO_WritePin( ZUM_GPIO_Port, ZUM_Pin, GPIO_PIN_RESET );    
  }
  else;
} // getADC()

/**
  * @brief  
  * @param  
  * @retval	  
  */
void  getADC( void )
{
  fVal[ eVoltage  ]  = 10*ConvADCtoFloat( AvAdc.Voltage,  VOLT  );
  /// test regulator
  ///fVal[ eCurrent1 ]  = 10*usRegHoldingBuf[0];/// 10*ConvADCtoFloat( AvAdc.Current1, CURR_1);
  ///fVal[ eCurrent2 ]  = 10*usRegHoldingBuf[1];/// 10*ConvADCtoFloat( AvAdc.Current2, CURR_2);  
  fVal[ eCurrent1 ]  = 10*ConvADCtoFloat( AvAdc.Current1, CURR_1);
  fVal[ eCurrent2 ]  = 10*ConvADCtoFloat( AvAdc.Current2, CURR_2); 
  //fVal[ eVManual  ]  = ConvADCtoFloat( AvAdc.VManual,  V_MANUAL);

} // getADC()

/**
  * @brief  Установка начальной фазы
  *         TIM_PERIOD_B == 360 гр  (360/12  = 30)      12 ключей
  *         X            == 30 гр
  * @param   
  * @retval	  
  */
void InitPhase( void )
{  
  float grad30 = TIM_PERIOD_B/(NUMBERS_SWITCH);     // 180 TODO test не равномерно распределены импулллльсы
  
  int addr = gAddr;
  //if (addr > 3) addr -= 3;  //???
  
  if ( addr >= 1 && addr <= NUMBERS_CELLS )
  {
      gPh.ph1 = (addr-1)* grad30 + 2;
      gPh.ph2 = (addr  )* grad30;      
      //hhrtim1.Instance->sMasterRegs.MCMP1R = (int)floor( gPh.ph1 );
      //hhrtim1.Instance->sMasterRegs.MCMP2R = (int)floor( gPh.ph2 + 1 );      
      ClrStReg( BIT_ST_ERROR_JMP_CFG ); 
      
      if ( 0 == gState.bit.bDac1Shift ) { 
        ShiftDacBuf( DacOut1,Dac1_Shift [gAddr-1] );  
        ShiftDacBuf( DacOut2,Dac2_Shift [gAddr-1] ); 
        gState.bit.bDac1Shift = 1;
      }
  }else 
  {   // Error Configuration JMP- input
      SetStReg( BIT_ST_ERROR_JMP_CFG );    
  }  
}//InitPhase()

void StartDAC(void)
{
  HAL_DAC_Init(&hdac1);

  if (HAL_DAC_Start(&hdac1, DAC_CHANNEL_1) != HAL_OK)   //   при HAL_DAC_Start_DMA() -  HardFault() !!!
  {
    /* Start Error */
    Error_Handler();
  }
  /*##-4- Enable DAC Channel1 ################################################*/
  if (HAL_DAC_Start(&hdac1, DAC_CHANNEL_2) != HAL_OK)
  {
    /* Start Error */
    Error_Handler();
  }     
}

void StopDAC(void)
{
  if (HAL_DAC_Stop(&hdac1, DAC_CHANNEL_1) != HAL_OK)   //   при HAL_DAC_Start_DMA() -  HardFault() !!!
  {
    /* Start Error */
    Error_Handler();
  }
  /*##-4- Enable DAC Channel1 ################################################*/
  if (HAL_DAC_Stop(&hdac1, DAC_CHANNEL_2) != HAL_OK)
  {
    /* Start Error */
    Error_Handler();
  }

  //HAL_DAC_DeInit(&hdac1);
  //__HAL_RCC_DAC1_RELEASE_RESET();
  //__HAL_RCC_DAC1_CLK_DISABLE();  
  Init_dac(); // TODO Синхронность пилы и ШИМ только после перезагрузки  !!! 
}

static uint16_t cntStart = 0;
/*
*
*/
void StartPWM( void )
{
  if ( cntStart > 0) return;
  
  //HRTIM1_Init();
  ////HAL_Delay(15); // TODO !!!
  StartDAC();
  gState.cntExtIrq0 = gState.cntExtIrq1 = 0;
  //MX_HRTIM1_Init();
  ///HAL_COMP_Init(pCompCur1);  от внутреннего компаратора перешли на внешний
  ///HAL_COMP_Init(pCompCur2);
  ClrInputFault();
  
  volatile uint16_t data =  TstStReg( BIT_ST_ERROR_JMP_CFG);
  
  if ( data ) {
    StopPWM();
    InitPhase();
    return;
  }  
  data = 2*data;
  
  cntStart ++;

  //hhrtim1.Instance->sTimerxRegs[HRTIM_TIMERINDEX_MASTER ].CNTxR = 0;
  hhrtim1.Instance->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_C].CNTxR = 0;
  hhrtim1.Instance->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_E].CNTxR = 0;
  hhrtim1.Instance->sMasterRegs.MCNTR = 0;
  //hhrtim1.Instance->sCommonRegs..MCNTR = 0;
     
  hhrtim1.hdmaMaster->Instance->CNDTR = 0;
  hhrtim1.hdmaTimerC->Instance->CNDTR = 0;
  hhrtim1.hdmaTimerB->Instance->CNDTR = 0;
  hhrtim1.hdmaTimerE->Instance->CNDTR = 0;
  
  if ( HAL_OK !=   HAL_HRTIM_SimpleBaseStart( &hhrtim1, HRTIM_TIMERINDEX_MASTER ))
  {
    Error_Handler();    
  }
  if ( HAL_OK != HAL_HRTIM_SimpleBaseStart( &hhrtim1, HRTIM_TIMERINDEX_TIMER_C))
  {
    Error_Handler();    
  }
  if ( HAL_OK != HAL_HRTIM_SimpleBaseStart( &hhrtim1, HRTIM_TIMERINDEX_TIMER_E) )
  {
    Error_Handler();    
  }
  if ( HAL_OK != HAL_HRTIM_SimplePWMStart( &hhrtim1, HRTIM_TIMERINDEX_TIMER_B, HRTIM_OUTPUT_TB1 + HRTIM_OUTPUT_TB2))
  {
    Error_Handler();    
  }
  if ( HAL_OK !=  HAL_HRTIM_SimplePWMStart_IT(&hhrtim1, HRTIM_TIMERINDEX_TIMER_B, HRTIM_OUTPUT_TB1))
  {
    Error_Handler();
  }  
  if ( HAL_OK != HAL_HRTIM_SimplePWMStart_IT(&hhrtim1, HRTIM_TIMERINDEX_TIMER_B, HRTIM_OUTPUT_TB2))
  {
    Error_Handler();
  }  
  if ( HAL_OK != HAL_HRTIM_WaveformOutputStart( &hhrtim1, HRTIM_OUTPUT_TB1 + HRTIM_OUTPUT_TB2)// + HRTIM_OUTPUT_TE1 + HRTIM_OUTPUT_TE2 ) //+ HRTIM_OUTPUT_TC1 + HRTIM_OUTPUT_TC2); 
      )
  {
    Error_Handler();
  }else 
//    if ( HAL_OK != HAL_HRTIM_WaveformCounterStart_DMA(&hhrtim1, HRTIM_TIMERID_MASTER )
//            )
//  {
//    Error_Handler();
//  }
//  else SetStReg( BIT_ST_UNIT_ON_OFF ); 
;
  // todo HAL_HRTIM_SimplePWMStart_DMA()
  
  if ( HAL_OK != HAL_HRTIM_WaveformCounterStart_DMA(&hhrtim1, HRTIM_TIMERID_TIMER_C ))
  {
    Error_Handler();
  } 
  if ( HAL_OK != HAL_HRTIM_WaveformCounterStart_DMA(&hhrtim1, HRTIM_TIMERID_TIMER_E ))
  {
    Error_Handler();
  }   
  
  if ( eAuto == gManAvt )
  { 
    RegOnOff( pReg1,_ON );
    RegOnOff( pReg2,_ON );    
  }else { 
    RegOnOff(pReg1, _OFF );
    RegOnOff(pReg2, _OFF );
  }
  //HAL_ADC_Start(&hadc1);
  mbRegStatus.bit.bOnOffPwr = 1;
  SetPhase( (TIM_PERIOD_B / 100 ) * mbRegSet.Pwm );
} // StartPWM();
/*
*
*/
void StopPWM( void )
{
  if (0 == mbRegStatus.bit.bOnOffPwr ) return;
  
  if ( cntStart > 0 ) cntStart--;
  ClrStRegComm( BIT_ST_UNIT_ON_OFF );
  //mbRegStatus.status.on_off = 0;
//  HAL_COMP_Init(pCompCur1);
//  HAL_COMP_Init(pCompCur2);  
  //ClrInputFault();

  if ( HAL_HRTIM_STATE_RESET != hhrtim1.State ){ 
    if ( HAL_OK != HAL_HRTIM_WaveformOutputStop( &hhrtim1, HRTIM_OUTPUT_TB1 + HRTIM_OUTPUT_TB2 ) //+ HRTIM_OUTPUT_TC1 + HRTIM_OUTPUT_TC2); 
        )
    {
      Error_Handler();
    }else if ( HAL_OK != HAL_HRTIM_WaveformCounterStop_DMA(&hhrtim1, HRTIM_TIMERID_MASTER + 
                                             HRTIM_TIMERID_TIMER_B )//+ HRTIM_TIMERID_TIMER_C )//;// + HRTIM_TIMERID_TIMER_D );
              )
    {
      Error_Handler();
    }
    else ClrStRegComm( BIT_ST_UNIT_ON_OFF ); 
    
    if ( HAL_OK != HAL_HRTIM_WaveformCounterStop_DMA(&hhrtim1, HRTIM_TIMERID_TIMER_C ))
    {
      Error_Handler();
    }  
  }
  
//  if (HAL_DAC_Stop(&hdac1, DAC_CHANNEL_1) != HAL_OK)
//  {
//    Error_Handler();
//  }
//  
//  if (HAL_DAC_Stop(&hdac1, DAC_CHANNEL_2) != HAL_OK)
//  {
//    Error_Handler();
//  }  
  HAL_HRTIM_SimpleBaseStop(&hhrtim1, HRTIM_TIMERINDEX_MASTER);
  HAL_HRTIM_SimpleBaseStop(&hhrtim1, HRTIM_TIMERINDEX_TIMER_C);
  HAL_HRTIM_SimplePWMStop( &hhrtim1, HRTIM_TIMERINDEX_TIMER_E, HRTIM_OUTPUT_TE1 + HRTIM_OUTPUT_TE2);
  
  hhrtim1.hdmaMaster->Instance->CNDTR =0;
  hhrtim1.hdmaTimerC->Instance->CNDTR =0;
  hhrtim1.hdmaTimerB->Instance->CNDTR =0;
  hhrtim1.hdmaTimerE->Instance->CNDTR =0;
  RegOnOff( pReg,  _OFF);
  RegOnOff( pReg1, _OFF);
  RegOnOff( pReg2, _OFF);
  mbRegStatus.bit.bOnOffPwr = 0;
  //HAL_ADC_Stop(&hadc1);
  StopDAC();
  ///HAL_DAC_SetValue(&hdac1, DAC_CHANNEL_1, DAC_ALIGN_12B_R, 0);  
  ///HAL_DAC_SetValue(&hdac1, DAC_CHANNEL_2, DAC_ALIGN_12B_R, 0);   
}

#define COUNT_COMPARE_ON  2 // число совпадений компаратора, после которого будем выключать ШИМ
// 30.03.2023 - при 20 выключил защиту - убили 3ф мост
/*
** Indicate Event 3 COMP6 state OverCurr2
*/
void CompCurr2StateIrq( void )
{
  static uint8_t st = 0;
  
  st++;
  if ( COUNT_COMPARE_ON > st )  { return; }
  
  gState.bit.bEv3Comp6 = 1;
  
  SetStReg( BIT_ST_COM_CUR2 ); 
  SaveSysTickCntEvent( EV_CURR_PROTECT_2 ); SaveSysTickCntEvent( EV_CURR_PROTECT_1 );   
  //gState.bit.RegBlock = 1;  

  StopPWM( ); // todo плавно выключать
  pReg->pwm_max = mbRegSet.Pwm;

  SetPhase( (TIM_PERIOD_B / 100 ) * mbRegSet.Pwm );

  if ( HAL_HRTIM_STATE_RESET != hhrtim1.State ) {
//    if ( HAL_OK  != HAL_HRTIM_WaveformCounterStop( &hhrtim1, HRTIM_TIMERID_MASTER + HRTIM_TIMERID_TIMER_B ))
//    {
//      Error_Handler();
//    }else
//    {
      ClrStRegComm( BIT_ST_UNIT_ON_OFF );
      SaveSysTickCntEvent( EV_CURR_PROTECT_2 );
      gState.bit.RegBlock = 1;        
//    }
  }
//  if ( pCompCur1->Init.TriggerMode == COMP_TRIGGERMODE_IT_RISING )
//  {
//    HAL_GPIO_WritePin( LED2_GPIO_Port, LED2_Pin, GPIO_PIN_SET );
//    //pCompCur1->Init.TriggerMode = COMP_TRIGGERMODE_IT_FALLING;
//  }
//  else if ( pCompCur1->Init.TriggerMode == COMP_TRIGGERMODE_IT_FALLING ) 
//  {
//    HAL_GPIO_WritePin( LED2_GPIO_Port, LED2_Pin, GPIO_PIN_RESET ); 
//    //pCompCur1->Init.TriggerMode = COMP_TRIGGERMODE_IT_RISING;
//  }

}// CompCurr2StateIrq()

/*
** Indicate Event 1    COMP2 OverCurr1
*/
void CompCurr1StateIrq( void )
{
  static uint8_t st = 0;
  
  st++;
  if ( COUNT_COMPARE_ON > st )  { return; }
  
  gState.bit.bEv1Comp2 = 1;
  SetStReg( BIT_ST_COM_CUR1 ); 
  SaveSysTickCntEvent( EV_CURR_PROTECT_1 );  SaveSysTickCntEvent( EV_CURR_PROTECT_2 );  
  //gState.bit.RegBlock = 1;   
  
  StopPWM( );  

  pReg->pwm_max = mbRegSet.Pwm;

  SetPhase( (TIM_PERIOD_B / 100 ) * mbRegSet.Pwm );
  
  if ( HAL_HRTIM_STATE_RESET != hhrtim1.State )   {
//    if ( HAL_OK  != HAL_HRTIM_WaveformCounterStop( &hhrtim1, HRTIM_TIMERID_MASTER + HRTIM_TIMERID_TIMER_B ))
//    {
//      Error_Handler();
//    }else
//    {
      ClrStRegComm( BIT_ST_UNIT_ON_OFF );
      SaveSysTickCntEvent( EV_CURR_PROTECT_1 );
      gState.bit.RegBlock = 1;  
//    }
  }
//  if ( pCompCur1->Init.TriggerMode == COMP_TRIGGERMODE_IT_RISING )
//  {
//    HAL_GPIO_WritePin( LED2_GPIO_Port, LED2_Pin, GPIO_PIN_SET );
//  }
//  else if ( pCompCur1->Init.TriggerMode == COMP_TRIGGERMODE_IT_FALLING ) 
//  {
//    HAL_GPIO_WritePin( LED2_GPIO_Port, LED2_Pin, GPIO_PIN_RESET ); 
//  }
}// CompCurr1StateIrq()

/*
*  Сигнализация обрыва фазы
*  HARD_BUG: обрыв фазы возникает на мощности ячейки после 90% (50А)
*/
void PhaseFailure( void )
{
  static uint16_t cntF = 0;
  if ( GPIO_PIN_SET == HAL_GPIO_ReadPin( InPhaseFailure_GPIO_Port, InPhaseFailure_Pin ) )
  {
      if ( ++cntF > 10 && ( 0 == TstStRegComm( BIT_ST_UNIT_PHASE_FAILURE) ) ) 
      {
        //SetStRegComm( BIT_ST_UNIT_PHASE_FAILURE );
        cntF = 0;
      }
  }else{
      if ( ++cntF > 10 &&  (0 != TstStRegComm( BIT_ST_UNIT_PHASE_FAILURE) ) )
      {
        //ClrStRegComm( BIT_ST_UNIT_PHASE_FAILURE );
        cntF = 0;
      }
  }    
} // PhaseFailure();

/*
    // TODO записывать после достижения уставки ИЛИ стабильного выхода на режим
    // ++ функционал качества регулирования (достижение уставки за заданное время )
*/
void TestWritePid( void )
{
  if ( gState.bit.bUpdatePID && (pReg->reg.bit.bSetReached || pReg1->reg.bit.bSetReached || pReg->reg.bit.bSetReached )) 
    gState.st = ST_PID_WRITE; 
} // TestWritePid()

/*
*  OverHeat (PB4 - TERMO_DIN_EEV7)
*/
void ThermoFault( void )
{
  static uint16_t cntF = 0;
  if ( GPIO_PIN_SET == HAL_GPIO_ReadPin( OverHeatEEV7_GPIO_Port, OverHeatEEV7_Pin ) )
  {
      if ( ++cntF > 10 && ( 0 == TstStRegComm(BIT_ST_UNIT_OVERHEAT) ) ) 
      {
        SetStRegComm( BIT_ST_UNIT_OVERHEAT );
        cntF = 0;
        StopPWM( );
      }
  }else{
      if ( ++cntF > 10 &&  (0 != TstStRegComm( BIT_ST_UNIT_OVERHEAT) ) )
      {
        ClrStRegComm( BIT_ST_UNIT_OVERHEAT );
        cntF = 0;
      }
  }    
} // ThermoFault();


/***
**
*/
void FaultDrv( void )
{

  if ( hhrtim1.Instance->sCommonRegs.ISR & HRTIM_ISR_FLT1 ) 
  {
    ///StopPWM( ); 
    //StartPWM();
    __HAL_HRTIM_CLEAR_IT( &hhrtim1, HRTIM_IT_FLT1 );
    SetStReg( BIT_ST_DRV1_FAULT );
    ClrStRegComm( BIT_ST_UNIT_ON_OFF );
  }else;
  if ( hhrtim1.Instance->sCommonRegs.ISR & HRTIM_ISR_FLT3 ) 
  {
    //StartPWM();
    //StopPWM( ); 
    __HAL_HRTIM_CLEAR_IT( &hhrtim1, HRTIM_IT_FLT3 );
    SetStReg( BIT_ST_DRV2_FAULT );
    
  }else;
}

    
/*
*
*/
void ClrInputFault( void )
{
  ClrStReg( BIT_ST_COM_CUR1 );
  ClrStReg( BIT_ST_COM_CUR2 );
  
  ClrStReg( BIT_ST_DRV1_FAULT );
  ClrStReg( BIT_ST_DRV2_FAULT );  
  ClrStRegComm( BIT_ST_UNIT_OVERHEAT );
  ClrStRegComm( BIT_ST_UNIT_PHASE_FAILURE );   
} // ClrInputFault()

/*
*   
*/
void HRTIM_FaultProcess( void )
{  
  FaultDrv();
}

/*
*   DRV1 - выход защиты драйвера1
*/
void HAL_HRTIM_Fault2Callback(HRTIM_HandleTypeDef *hhrtim)
{  
  FaultDrv();
  
}

/*
*    DRV2 - выход защиты драйвера2
*/
void HAL_HRTIM_Fault3Callback(HRTIM_HandleTypeDef *hhrtim)
{
  FaultDrv();
}
/*
*
*/
void HAL_HRTIM_Compare2EventCallback(HRTIM_HandleTypeDef *hhrtim, uint32_t TimerIdx)
{
  SetStReg( BIT_ST_EV2_ );
  HAL_HRTIM_WaveformCounterStart_DMA( hhrtim, HRTIM_TIMERID_TIMER_C );
}
/*
*
*/
void HAL_HRTIM_Compare3EventCallback(HRTIM_HandleTypeDef *hhrtim, uint32_t TimerIdx)
{
  SetStReg( BIT_ST_EV3_ );    
}
/*
*   (PB6)EEV4 - KN_ON
*/
void HAL_HRTIM_Compare4EventCallback(HRTIM_HandleTypeDef *hhrtim, uint32_t TimerIdx)
{
  SetStReg( BIT_ST_EV4_ );
}

/*
*   TERMO_DIN_EEV7
*/
void HAL_HRTIM_Compare7EventCallback(HRTIM_HandleTypeDef *hhrtim, uint32_t TimerIdx)
{
  SetStReg(BIT_ST_EV7_THERMO);  
}


/**
  * @brief  EXTI line detection callback.
  * @param  GPIO_Pin Specifies the port pin connected to corresponding EXTI line.
  * @retval None
    
    два внешних комапаратора по перегрузке тока по двум каналам
  */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{  
    switch(GPIO_Pin)
    {
      case OUTCOMP_CHB1_Pin:  gState.cntExtIrq0++;
        SaveSysTickCntEvent( EV_OVER_CURR_1 );  
        break;
      case OUTCOMP_CHB2_Pin:  gState.cntExtIrq1++;
        SaveSysTickCntEvent( EV_OVER_CURR_2 ); 
        break;
      default:;
    }
    
    if ( gState.cntExtIrq0 + gState.cntExtIrq1 > CNT_EVENT_STOP )
      StopPWM();
}  // HAL_GPIO_EXTI_Callback()


void HAL_HRTIM_Output1ResetCallback( HRTIM_HandleTypeDef *hhrtim,uint32_t TimerIdx)
{
  //if (*hhrtim == (HRTIM_HandleTypeDef*)HRTIM_TIMERID_TIMER_B)   {
    HAL_HRTIM_WaveformCounterStop_DMA( hhrtim, HRTIM_TIMERID_TIMER_C );  
  //}
}
void HAL_HRTIM_Output2ResetCallback( HRTIM_HandleTypeDef *hhrtim,uint32_t TimerIdx)
{
  //if (hhrtim == HRTIM_TIMERID_TIMER_B)   {
    HAL_HRTIM_WaveformCounterStop_DMA( hhrtim, HRTIM_TIMERID_MASTER);  
  //}
}

// TODO Проверить есть ли прерывание на выключение синхронизации
void HAL_HRTIM_SynchronizationEventCallback(HRTIM_HandleTypeDef * hhrtim)
{
   StSync++;// TODO
}
/**
  * @}
  */
/**
  * @}
  */
 
/** (END OF FILE  : StateMashine.c) 
*******************************/ 
