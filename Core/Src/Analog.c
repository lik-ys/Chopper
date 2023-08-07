/*******************************************************************************
*
* Copyright (C) 2022 Sharopin Yuri
*
* File              : Analog.c
* Compiler          : IAR EWA 8.32
* Version           : 0.0
* Created File      : 30.09.2022
* Last modified     : 30.09.2022
*
* Support mail      : yshar@ngs.ru
*
* Target MCU        : MCU:  @ (Xtal = MHz | CPUclk = MHz)
* Description       : ADC + An Comp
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

#include    "Config.h"
#include    "main.h"    // 
#include    "Analog.h"          //
#include    "StateMashine.h"    
    
/*===============================[ PRIVATE CONSTANTS ]=========================*/ 
// Все частные #defines и constants должны быть объявлены в данном разделе. 
/*===============================[ PRIVATE TYPES ]=============================*/ 
// Все частные типы, которые используются в данном исходном файле, должны быть объявлены в данном разделе.  
/*===============================[ PRIVATE VARIABLES ]=========================*/ 
// В этом разделе объявляются все частные переменные.  
/*===============================[ PUBLIC  VARIABLES ]=========================*/ 
// Все глобальные переменные должны быть заданы в этом разделе.  
    
uint16_t DataADC[ eChanMax ] = {0,0,};

ADC_data_t ADCdata[ ADC_BUF_LENGHT ] = {0,0,};

SumAdc_t SumAdc = {0,0,};
SumAdc_t AvAdc = {0,0,};

float fVal[eChanMax ] = {0.0, 0.0,};

extern ADC_HandleTypeDef hadc1;

ADC_data_t AdcData;  // todo

static
LineFloat_t      DefLineCoefMes[ CntLineFloat ] = {
  { 2.5/4095,    0.0  },                  // Resistor Voltage 
  { 1.3990E-1,  -31.0 },                  // current 1
  { 1.3990E-1,  -31.0 },                  // current 2
  { 1.1169*2.12E-1 ,   -72   }                   // Voltage
};                                     
                                       
static
LineFloat_t      DefLineCoefSet[ CntLineFloat ] = {
  { 1,  0.0 },                   //  Resistor Voltage 
  { 1,  0.0 },                   //  current 1
  { 1,  0.0 },                   //  current 2
  { 1,  0.0 }                    //  Voltage
};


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
  * @brief Установить значения коэф.. поумолчанию из набора конфигурационных констант ...  
  * @param  
  * @retval	  
  */
LineFloat_t DefaultLineCoefSet( NumParams_t  n_param )
{

  return DefLineCoefSet[ n_param ];  
} // DefaultLineCoefSet()

/**
  * @brief Установить значения коэф.. поумолчанию из набора конфигурационных констант ...  
  * @param  
  * @retval	  
  */
LineFloat_t DefaultLineCoefMeas( NumParams_t  n_param )
{  

  return DefLineCoefMes[ n_param ]; 
} // DefaultLineCoefMeas()


/**
  * @brief
  * @param  
  * @retval 
  */
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
    getADC( );
}

/**
  * @brief
  * @param  
  * @retval 
  */
uint16_t  GetAdc( ADC_Channels_t adc_channel )
{
  if ( adc_channel > eVManual ) 
  {
    gState.st = ST_ERROR;
    gState.bit.Error = 1;
    return 0;
  }
  
  return DataADC[ adc_channel ];
}// GetAdc()

/**
  * @brief  Преобразование кода АЦП в вещественное число  в физических величинах
  * @param
  * @retval
  */
float ConvADCtoFloat( int32_t adc, NumParams_t Channel )
{
  float data  = (( DefLineCoefMes[ Channel ].kp * adc + DefLineCoefMes[ Channel ].b ) );

  if ( 0 > data ) data = 0;
  return data;
} // ConvADCtoFloat()

/**
  * @brief  
  * @param
  * @retval
  */
void ADC_Process( void ) 
{
  if ( gState.bit.Adc )
  {  
    gState.bit.Adc = 0;
    for ( uint16_t i = 0; i < ADC_BUF_LENGHT; i++ )
    {
      SumAdc.Current1 += ADCdata[ i ].Current1;
      SumAdc.Current2 += ADCdata[ i ].Current2;
      SumAdc.VManual  += ADCdata[ i ].VManual;
      SumAdc.Voltage  += ADCdata[ i ].Voltage;
    }
    
    AvAdc.Current1 = SumAdc.Current1 / ADC_BUF_LENGHT;
    AvAdc.Current2 = SumAdc.Current2 / ADC_BUF_LENGHT;
    AvAdc.VManual  = SumAdc.VManual  / ADC_BUF_LENGHT;   
    AvAdc.Voltage  = SumAdc.Voltage  / ADC_BUF_LENGHT;   
    
    SumAdc.Current1 = SumAdc.Current2 = SumAdc.VManual = SumAdc.Voltage =  0;
  }  
  DBG_ITM_Event(ITM_CH1, SumAdc.Current1 );
} // ADC_Process()
/**
  * @}
  */
/**
  * @}
  */
 
/** (END OF FILE  : Analog.c) 
*******************************/ 
