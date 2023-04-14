/*******************************************************************************
*
* Copyright (C) 2009 Sharopin Yuri
*
* File              : CommonType.h
* Compiler          : IAR EWAAVR 5.xx
* Version           : 0.0
* Last modified     : 25.09.2009
*
* Support mail      : yshar@ngs.ru
*
* Target MCU        : MCU @ (Xtal = MHz | CPUclk = MHz)
* Description       : Общие для проекта типы
*                   : 

* Hardware          : .sch .pcb
*
********************************************************************************/

/*===============================[ REDEFINITION DEFENCE ]======================*/ 
#ifndef __COM_TYPE_H__ 
#define __COM_TYPE_H__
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

/*===============================[ PRIVATE CONSTANTS ]=======================*/ 
// Все частные #defines и constants должны быть объявлены в данном разделе. 

#ifndef _ON
#define 	_ON          	1   	// Включить
#endif
#ifndef _OFF
#define 	_OFF        	0   	// Выключить
#endif
#ifndef _TRUE
#define         _TRUE           1       // Истина
#endif
#ifndef _FALSE
#define         _FALSE          0       // Ложь
#endif

#ifndef _SET
#define 	_SET          	1   	// Установить
#endif

#ifndef _CLR
#define 	_CLR          	0   	// Очистить
#endif

#define		_INPUT		0	// Прием информации
#define		_OUTPUT		1	// Передача информации

#define   _RESET_STATIC_  3       // для  стирания статических переменных

/*===============================[ TYPE DEFINITIONS ]==========================*/ 

typedef unsigned long *  puint32_t;
typedef unsigned short*  puint16_t;
typedef unsigned char *  puint8_t;

typedef struct
{                        
  uint16_t      bit_0    : 1;
  uint16_t      bit_1    : 1;
  uint16_t      bit_2    : 1;
  uint16_t      bit_3    : 1;
  uint16_t      bit_4    : 1;
  uint16_t      bit_5    : 1;
  uint16_t      bit_6    : 1;
  uint16_t      bit_7    : 1;
  uint16_t      bit_8    : 1;
  uint16_t      bit_9    : 1;
  uint16_t      bit_10   : 1;
  uint16_t      bit_11   : 1;
  uint16_t      bit_12   : 1;
  uint16_t      bit_13   : 1;
  uint16_t      bit_14   : 1;
  uint16_t      bit_15   : 1;
  
}Bits16_t;

typedef enum
{
  BIT_0 ,
  BIT_1 ,
  BIT_2 ,
  BIT_3 ,
  BIT_4 ,
  BIT_5 ,
  BIT_6 ,
  BIT_7 ,
  BIT_8 ,
  BIT_9 ,
  BIT_10 ,
  BIT_11 ,
  BIT_12 ,
  BIT_13 ,
  BIT_14 ,
  BIT_15
} eBits16_t;

/*===============================[ EXTERN VAR ]================================*/ 

//extern    int ext_var;

/*===============================[ PSEUDO/INLINE FUNCTIONS ]===================*/ 
//inline                 // Inline функции (методы класса)

/*===============================[ EXPORTED FUNCTIONS ]========================*/ 

/*===============================[ END REDEFINITION DEFENCE]===================*/ 
// Окончание однократно включаемого h-файла

#endif
/** (END OF FILE  : CommonType.h) 
*******************************/

