/*******************************************************************************
*
* Copyright (C) 2016 Sharopin Yuri
*
* File              : MbTcpPort.h
* Compiler          : IAR EWAAVR 7.50
* Version           : 0.0
* Created File      : 04.10.2016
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
#ifndef __MB_TCP_PORT_H__ 
#define __MB_TCP_PORT_H__
/*===============================[ SPECIAL ]===================================*/ 
                       // Ѕлок операторов условной компил€ции 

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
// ¬се частные #defines и constants должны быть объ€влены в данном разделе. 
#define         MB_BUF_LENGHT           1024
#define         MB_TCP_PORT             502

/*===============================[ TYPE DEFINITIONS ]==========================*/ 

typedef   struct
{
  uint8_t *     tx_buf;         // указатель на буфер передачи
  uint8_t *     rx_buf;         // .. и приЄма
  int16_t       lenRx;          // ƒлина прин€тых данных
  int16_t       lenTx;          // ƒлина переданных данных

}TCPDataBuf_t;

/*===============================[ EXTERN VAR ]================================*/ 

//extern    int ext_var;

/*===============================[ PSEUDO/INLINE FUNCTIONS ]===================*/ 
//inline                 // Inline функции (методы класса)
                       
/*===============================[ EXPORTED FUNCTIONS ]========================*/ 
BOOL            xMBTCPPortInit( USHORT usTCPPort );

void            vMBTCPPortClose( void );

void            vMBTCPPortDisable( void );

BOOL            xMBTCPPortGetRequest( UCHAR **ppucMBTCPFrame, USHORT * usTCPLength );

BOOL            xMBTCPPortSendResponse( const UCHAR *pucMBTCPFrame, USHORT usTCPLength );

void            MBTCP_ReceiveIrq( void );

/*===============================[ END REDEFINITION DEFENCE]===================*/ 
                         // ќкончание однократно включаемого h-файла
                       
#endif
/** (END OF FILE  : MbTcpPort.h) 
*******************************/
 
