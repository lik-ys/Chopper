/*******************************************************************************
*
* Copyright (C) 2022 Sharopin Yuri
*
* File              : Analog.h
* Compiler          : IAR EW ARM 8.32
* Version           : 0.0
* Created File      : 30.09.2022
* Last modified     : 30.09.2022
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
#ifndef __ANALOG_H__ 
#define __ANALOG_H__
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
/*===============================[ PUBLIC CONSTANTS ]=======================*/ 
// Все частные #defines и constants должны быть объявлены в данном разделе. 
#define ADC_MAX         4095
#define DAC_MAX         4095

#define     SIZE_CUR_BUF    16
#define ADC_BUF_LENGHT  16
//#define DAC_BUFF_SIZE   66
/*===============================[ TYPE DEFINITIONS ]==========================*/ 
// ф-я линии для перехода от бит АЦП-ЦАП к физическим числам
typedef struct
{
  float kp; // коэф. проп.
  float b;  // смещение

} LineFloat_t;

typedef   enum
{
  //eVManual   ,  // Команда от переменного резистора 
  eCurrent1  ,  // eVoltage
  eCurrent2  ,
  eVoltage   ,  
  eChanMax
} ADC_Channels_t;

typedef struct
{
  uint16_t Current1  ; /// Voltage
  uint16_t Current2  ;
  uint16_t Voltage   ;
} ADC_data_t;

typedef struct
{
  uint32_t Current1  ; /// Voltage
  uint32_t Current2  ;  
  uint32_t Voltage   ;
} SumAdc_t;

typedef enum
{
  CURR_1    = 0,     // -  
  CURR_2 	= 1,     // -  
  VOLT   	= 2,      // -  
  CntLineFloat
} NumParams_t;

typedef struct{
  float Std;
  float rms; 
  float mean;
  float min;
  float max;
} statistics_t;

/*
** точки линии ЦАП 
*/
typedef struct
{
  uint16_t first;
  uint16_t last;  
}DACline_t;

/*===============================[ EXTERN VAR ]================================*/ 
extern    float         fVal[ eChanMax ];
extern    ADC_data_t    ADCdata[ ];
extern    SumAdc_t      SumAdc ;
extern    SumAdc_t      AvAdc  ;

extern uint16_t DacOut1[ ];
extern uint16_t DacOut2[ ];
extern int16_t Dac1_Shift[];
extern int16_t Dac2_Shift[];

extern DACline_t gDacLine;

/*===============================[ PSEUDO/INLINE FUNCTIONS ]===================*/ 
//inline                 // Inline функции (методы класса)
                       
/*===============================[ EXPORTED FUNCTIONS ]========================*/ 
uint16_t  GetAdc( ADC_Channels_t adc_channel );

LineFloat_t DefaultLineCoefSet( NumParams_t  n_param );
LineFloat_t DefaultLineCoefMeas( NumParams_t  n_param );

float ConvADCtoFloat( int32_t adc, NumParams_t Channel );
uint16_t ConvSetToCurrent(float set, NumParams_t Channel);

void ADC_Process( void );

void InitDacBuf( void );
void ShiftDacBuf( uint16_t* pBuf, int16_t shift );

void CalcSlopeDacBuf( void );
/*===============================[ END REDEFINITION DEFENCE]===================*/ 
                         // Окончание однократно включаемого h-файла
                       
#endif
/** (END OF FILE  : Analog.h) 
*******************************/
 
