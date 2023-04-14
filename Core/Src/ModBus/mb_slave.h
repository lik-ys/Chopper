/*******************************************************************************
*
* Copyright (C) 2009 Sharopin Yuri
*
* File              : mb_slave.h
* Compiler          : IAR EWAAVR 5.xx
* Version           : 0.0
* Last modified     : 28.06.2009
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
#ifndef __MB_SLAVE_H__ 
#define __MB_SLAVE_H__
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
/* ----------------------- Modbus includes ----------------------------------*/
#include "include\mb.h"

/*===============================[ PRIVATE CONSTANTS ]=======================*/ 
// Все частные #defines и constants должны быть объявлены в данном разделе. 
///////////////////////////////////////////////////////////////////////////////
// Определения модуля




// Константы определения параметров контроля наличия соединения
// Номер используемого Виртуального таймера
#define MB_NUM_VT_TIMER       1
// Время тайм-аута на прием своего пакета (в единицах виртуального таймера) - 3 сек
#define MB_TIME_OUT_DATA      30


#define MB_PDU_FUNC_READ_ADDR_OFF           ( MB_PDU_DATA_OFF )
#define MB_PDU_FUNC_READ_REGCNT_OFF         ( MB_PDU_DATA_OFF + 2 )
#define MB_PDU_FUNC_READ_DISCCNT_OFF        ( MB_PDU_DATA_OFF + 2 )
#define MB_PDU_FUNC_READ_SIZE               ( 4 )
#define MB_PDU_FUNC_READ_REGCNT_MAX         ( 0x007D )



#define MB_PDU_FUNC_WRITE_ADDR_OFF          ( MB_PDU_DATA_OFF )
#define MB_PDU_FUNC_WRITE_VALUE_OFF         ( MB_PDU_DATA_OFF + 2 )
#define MB_PDU_FUNC_WRITE_SIZE              ( 4 )


#define MB_PDU_FUNC_WRITE_MUL_REGCNT_OFF    ( MB_PDU_DATA_OFF + 2 )
#define MB_PDU_FUNC_WRITE_MUL_BYTECNT_OFF   ( MB_PDU_DATA_OFF + 4 )
#define MB_PDU_FUNC_WRITE_MUL_VALUES_OFF    ( MB_PDU_DATA_OFF + 5 )
#define MB_PDU_FUNC_WRITE_MUL_SIZE_MIN      ( 5 )
#define MB_PDU_FUNC_WRITE_MUL_REGCNT_MAX    ( 0x0078 )

/*===============================[ TYPE DEFINITIONS ]==========================*/ 

typedef enum
{
  STATE_IDLE,
  STATE_RECEIVED,
  STATE_TRANSMITTED,
} eMBEventState;

/*===============================[ EXTERN VAR ]================================*/ 
extern volatile eMBEventState   eEventState;

/*===============================[ PSEUDO/INLINE FUNCTIONS ]===================*/ 
//inline                 // Inline функции (методы класса)

/*===============================[ EXPORTED FUNCTIONS ]========================*/ 

///////////////////////////////////////////////////////////////////////////////
// Обработчик функций работы с регистрами


// Контроль наличия соединения
BOOL eMBCheckConnection(void);
void eMBConnectionOn(void);

// Callback функции работы с протоколом Modbus
// Индикация начала обработки входящего пакета
void eMBStateRxStart(void);
// Индикация завершения обработки входящего пакета
void eMBStateTxFinish(void);

/*===============================[ END REDEFINITION DEFENCE]===================*/ 
// Окончание однократно включаемого h-файла
#endif
/** (END OF FILE  : mb_slave.h) 
*******************************/

