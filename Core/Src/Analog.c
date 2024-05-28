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
    
#include    "Regulator.h"  
#include    "Filters.h"
    
extern    uint16_t gAddr;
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

SumAdc_t AvAdc = {0,0,};

float fVal[eChanMax ] = {0.0, 0.0,};

extern ADC_HandleTypeDef hadc1;

ADC_data_t AdcData;  // todo

// Смещения для ЦАПов
int16_t Dac1_Shift[NUMBERS_CELLS] = {-6,-2, 4, 9,15,20};
int16_t Dac2_Shift[NUMBERS_CELLS] = {-13, -8, -3, 4,9,13};

static
LineFloat_t      DefLineCoefMes[NUMBERS_CELLS][ CntLineFloat ] = {
 
  {{ 8.10990557E-2,   -0.0 },           // current 1
  { 7.7990032733E-2,  -0.0 },           // current 2
  { 2.10782811E-1 ,   -0   }},          // Voltage

  {{7.89900049E-2,  -0.0 },             // current 1
  { 9.80999022E-2,  -0.0 },             // current 2
  { 2.09722682E-1 , -0   }},            // Voltage  

  {{1.09039902E-1,    -0.0 },           // current 1
  { 1.0739899422E-1,  -0.0 },           // current 2
  { 5.88036775E-1 ,   -0   }},          // Voltage

  {{ 1.18989996E-1,  -0.0 },            // current 1
  { 1.18820391E-1,   -0.0 },            // current 2
  { 0.46 ,   -0   }},                   // Voltage

  {{1.23990006E-1,  -0.0 },             // current 1
  { 1.23990006E-1,  -0.0 },             // current 2
  { 4.41263675E-1 , -0   }},            // Voltage

  {{ 1.2099E-1,     -0.0 },             // current 1
  { 1.10259898E-1,  -0.0 },             // current 2   TODO CALIBTATING
  { 4.12678271E-1 , -0   }},            // Voltage
};                                    
                                       
static
LineFloat_t      DefLineCoefSet[NUMBERS_CELLS][ CntLineFloat ] = {
  {{2.71, 0.0 },                   //  current 1
  { 1, 0.0 },                   //  current 2
  { 1, 0.0 }},                  //  Voltage
  {{3.27, 0.0 },                   //  current 1
  { 1, 0.0 },                   //  current 2
  { 1, 0.0 }},                  //  Voltage
  {{3, 0.0 },                   //  current 1
  { 1, 0.0 },                   //  current 2
  { 1, 0.0 }},                  //  Voltage
  {{2.8, 0.0 },                   //  current 1
  { 1, 0.0 },                   //  current 2
  { 1, 0.0 }},                  //  Voltage
  {{3, 0.0 },                   //  current 1
  { 1, 0.0 },                   //  current 2
  { 1, 0.0 }},                  //  Voltage
  {{3, 0.0 },                   //  current 1
  { 1, 0.0 },                   //  current 2
  { 1, 0.0 }}                   //  Voltage  
};

uint16_t DacOut1[ DAC_BUFF_SIZE ] = {0,};
uint16_t DacOut2[ DAC_BUFF_SIZE ] = {0,};
uint16_t DacOut1i[ DAC_BUFF_SIZE ] = {0,};
uint16_t DacOut2i[ DAC_BUFF_SIZE ] = {0,};

DACline_t gDacLine = {DAC_MAX,0};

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
/*
** TODO коррекция угла между каналами ЦАП = 5мкс
** TODO сдвиг между ячейками в соответствии с адресом
*/
void InitDacBuf( void ) 
{
  for (uint16_t d = 1; d <= DAC_BUFF_SIZE; d++ )
  {
    DacOut1i[ DAC_BUFF_SIZE - d ] = DacOut1[ DAC_BUFF_SIZE - d ] = DacOut2i[ DAC_BUFF_SIZE - d ] = DacOut2[ DAC_BUFF_SIZE - d ] = gDacLine.last + d * ((gDacLine.first - gDacLine.last) / DAC_BUFF_SIZE );
  }
}//InitDacBuf()

/*
*  заоплнение прямой по двум точкам gDacLine.first, .... gDacLine.last
*/
void CalcSlopeDacBuf( void ) 
{
  for (uint16_t d = 1; d <= DAC_BUFF_SIZE; d++ )
  {
    DacOut1i[ DAC_BUFF_SIZE - d ] = DacOut1[ DAC_BUFF_SIZE - d ] = DacOut2i[ DAC_BUFF_SIZE - d ] = DacOut2[ DAC_BUFF_SIZE - d ] = gDacLine.last + d * ((gDacLine.first - gDacLine.last) / DAC_BUFF_SIZE );
  }
}//CalcSlopeDacBuf()
/*
** Сдвиг буфера ЦАП
shift = +3
|1 2 3 4 5 6 7 8 9|
|7 8 9 1 2 3 4 5 6|789
*/
void ShiftDacBuf( uint16_t* pBuf, int16_t shift )
{
  if ( fabs(shift) >= DAC_BUFF_SIZE ) return;
  
  if ( 0 == shift ) return;
  
  shift = - shift;
  //uint16_t tmp[ DAC_BUFF_SIZE ] = {0,};
      
  uint16_t d;
  
  if ( shift > 0 )
  {
    for ( d = 0; d < DAC_BUFF_SIZE - shift; d++ )
    {
      //if (d < shift) tmp[d] = DacOut1i[ d ]; 
      pBuf[ d ] = DacOut1i[ d + shift ];
    }  
    for ( ; d < DAC_BUFF_SIZE; d++ )
    {
      pBuf[ d ] = DacOut1i[ d - (DAC_BUFF_SIZE - shift )];
    }    
  }
  else
  {   
    for ( d = DAC_BUFF_SIZE - 1; d >= -shift; d-- )
    {
      //if (d >= DAC_BUFF_SIZE + shift) tmp[ d ] = DacOut1i[ d ];
      pBuf[d] = DacOut1i[d + shift];
    }
    for ( d = 0; d < -shift; d++)
    {
      pBuf[ d ] = DacOut1i[DAC_BUFF_SIZE +shift + d];
    }
  }
}//ShiftDacBuf()

/**
  * @brief Установить значения коэф.. поумолчанию из набора конфигурационных констант ...  
  * @param  
  * @retval	  
  */
//LineFloat_t DefaultLineCoefSet( NumParams_t  n_param )
//{
//
//  return DefLineCoefSet[ n_param ];  
//} // DefaultLineCoefSet()

/**
  * @brief Установить значения коэф.. поумолчанию из набора конфигурационных констант ...  
  * @param  
  * @retval	  
  */
LineFloat_t DefaultLineCoefMeas( NumParams_t  n_param )
{  

  return DefLineCoefMes[gAddr-1][ n_param ]; 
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
  if ( adc_channel > eChanMax ) 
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
  float data  = (( DefLineCoefMes[gAddr-1][ Channel ].kp * adc + DefLineCoefMes[gAddr-1][ Channel ].b ) );


  if ( 0 > data ) data = 0;
  return data;
} // ConvADCtoFloat()

uint16_t ConvSetToCurrent(float set, NumParams_t Channel)
{
  uint16_t data = 0;
  data = (uint16_t)floor((DefLineCoefSet[gAddr-1][Channel].kp * set +  DefLineCoefSet[gAddr-1][Channel].b)/(float)NUMBERS_CELLS);
  return  data;
}                                       

static ADC_data_t min = { 10000, 10000, 10000 };
static ADC_data_t max = { 0,0,   };


float32_t        Cur1Buf[ SIZE_CUR_BUF ] = { 0,0, };
float32_t        Cur2Buf[ SIZE_CUR_BUF ] = { 0,0, };
FifoBuf_t        Cur1_Fifo = { FIFO_EMPTY, 0, sizeof(Cur1Buf), 0,0, sizeof(float32_t), Cur1Buf, SIZE_CUR_BUF - 1 };
FifoBuf_t        Cur2_Fifo = { FIFO_EMPTY, 0, sizeof(Cur2Buf), 0,0, sizeof(float32_t), Cur2Buf, SIZE_CUR_BUF - 1 };

float Cur1rms = 0;
float Cur1Std = 0;
float Cur2rms = 0;
float Cur2Std = 0;

static int add_ch1 = -15;
static int add_ch2 = -15;
#define N_FILTERS_ADC  (float)5.0
/**
  * @brief   BUG: Измерение синхронно ШИМу. Без него измерение не стартует.
  * @param
  * @retval
  */
void ADC_Process( void ) 
{
  static float Cur_1 = 0.0;
  static float Cur_2 = 0.0;
  SumAdc_t SumAdc = {0,0,};
  
  if ( gState.bit.Adc )
  {  
    gState.bit.Adc = 0;
    gState.bit.Regul = 1;
    for ( uint16_t i = 0; i < ADC_BUF_LENGHT; i++ )
    {
      SumAdc.Voltage   += ADCdata[ i ].Voltage >>2; // выкидываем 2 бита  
      SumAdc.Current1  += ADCdata[ i ].Current1>>2;
      SumAdc.Current2  += ADCdata[ i ].Current2>>2; 
    }   
    SumAdc.Voltage   = SumAdc.Voltage  / (ADC_BUF_LENGHT >>2);  //возращаем 2 бита
    SumAdc.Current1  = SumAdc.Current1 / (ADC_BUF_LENGHT >>2);  
    SumAdc.Current2  = SumAdc.Current2 / (ADC_BUF_LENGHT >>2);  
    Cur_1 =  SumAdc.Current1;
    Cur_2 =  SumAdc.Current2;
    
    AvAdc.Voltage = SumAdc.Voltage;
    
    // если изменена уставка ШИМА или тока инициализировать значения, ищем экстремумы заново 
    if ( gState.bit.bUpdateSet )
    {    
      max.Current1 = 0;    max.Current2 = 0;    max.Voltage  = 0;      
      min.Current1 = 10000;min.Current2 = 10000;min.Voltage  = 10000;
      gState.bit.bUpdateSet = 0;      
    }else{}    
    
    if ( pReg->reg.bit.bEnDis || mbRegStatus.bit.bOnOffPwr )   
    {
      if ( SumAdc.Current1 < min.Current1 ) min.Current1 =  SumAdc.Current1;
      if ( SumAdc.Current2 < min.Current2 ) min.Current2 =  SumAdc.Current2;
      if ( SumAdc.Current1 > max.Current1 ) max.Current1 =  SumAdc.Current1;
      if ( SumAdc.Current2 > max.Current2 ) max.Current2 =  SumAdc.Current2; 
    }else;   
  }else;  

  float32_t  fCur1 = Cur_1 + add_ch1;
  float32_t  fCur2 = Cur_2 + add_ch2;
  
  //*  Fix БАГ: буфер Cur1Buf, Cur2Buf почти пустой - измерения == 0
  if ( fCur1 > 0.0 ) PushFIFO( &Cur1_Fifo, &fCur1 );
  else AvAdc.Current1 = (uint32_t)floor(Cur_1);
  if ( fCur2 > 0.0 ) PushFIFO( &Cur2_Fifo, &fCur2 );
  else AvAdc.Current2 = (uint32_t)floor(Cur_2);
  
  if ( FIFO_FREE != Cur1_Fifo.state )
  {
    static float scur1 = 0;
    AvAdc.Current1 = (uint32_t)floor(AverageN_DeleteX_f((float32_t*)Cur1_Fifo.pBuf, SIZE_CUR_BUF, SIZE_CUR_BUF / 4 ));    
    AvAdc.Current1 = (uint32_t) floor(((1/N_FILTERS_ADC)  * AvAdc.Current1 ) + ((N_FILTERS_ADC - 1) * (scur1 / N_FILTERS_ADC)));    
    arm_rms_f32( Cur1_Fifo.pBuf, SIZE_CUR_BUF, &Cur1rms );
    arm_std_f32( Cur1_Fifo.pBuf, SIZE_CUR_BUF, &Cur1Std );
    FlushFIFO( &Cur1_Fifo );
    DBG_ITM_Event(ITM_CH1, AvAdc.Current1 ); // не смог запустить графики   
    scur1 = AvAdc.Current1;
  }else{} 
  if ( FIFO_FREE != Cur2_Fifo.state )
  {
    static float scur2 = 0;
    AvAdc.Current2 = (uint32_t)floor(AverageN_DeleteX_f( (float32_t*)Cur2_Fifo.pBuf, SIZE_CUR_BUF, SIZE_CUR_BUF / 4 ));
    AvAdc.Current2 = (uint32_t) floor(((1/N_FILTERS_ADC)  * AvAdc.Current2 ) + ((N_FILTERS_ADC - 1) * (scur2 / N_FILTERS_ADC)));
    scur2 = AvAdc.Current2;
    arm_rms_f32( Cur2_Fifo.pBuf, SIZE_CUR_BUF, &Cur2rms ); // Result = sqrt(((pSrc[0] * pSrc[0] + pSrc[1] * pSrc[1] + ... + pSrc[blockSize-1] * pSrc[blockSize-1]) / blockSize));
    arm_std_f32( Cur2_Fifo.pBuf, SIZE_CUR_BUF, &Cur2Std ); // Result = sqrt((sumOfSquares - sum2 / blockSize) / (blockSize - 1))      
    FlushFIFO( &Cur2_Fifo );
    DBG_ITM_Event(ITM_CH2, AvAdc.Current2 );
  }else{}   
  //*/

  SumAdc.Current1 = SumAdc.Current2 = SumAdc.Voltage =  0;
} // ADC_Process()
/**
  * @}
  */
/**
  * @}
  */
 
/** (END OF FILE  : Analog.c) 
*******************************/ 
