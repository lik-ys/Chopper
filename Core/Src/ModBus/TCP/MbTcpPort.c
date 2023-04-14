/*******************************************************************************
*
* Copyright (C) 2016 Sharopin Yuri
*
* File              : MbTcpPort.c
* Compiler          : IAR EWA 7.50
* Version           : 0.0
* Created File      : 04.10.2016
*
* Support mail      : yshar@ngs.ru
*
* Target MCU        : MCU: STM32F407 @ (Xtal = MHz | CPUclk = MHz)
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
#include    "includes.h"           // 
#include    "MbTcpPort.h"          //
    
#if ( 1 == MOD_BUS_TCP_ENABLE )
/*===============================[ PRIVATE CONSTANTS ]=========================*/ 
// Все частные #defines и constants должны быть объявлены в данном разделе. 
/*===============================[ PRIVATE TYPES ]=============================*/ 
// Все частные типы, которые используются в данном исходном файле, должны быть объявлены в данном разделе.  
/*===============================[ PRIVATE VARIABLES ]=========================*/ 
// В этом разделе объявляются все частные переменные.  
/*===============================[ PUBLIC  VARIABLES ]=========================*/ 
// Все глобальные переменные должны быть заданы в этом разделе.  

uint8_t         TxBuf[ MB_BUF_LENGHT ]; //
uint8_t         RxBuf[ MB_BUF_LENGHT ]; //

TCPDataBuf_t    MBBuf = { TxBuf, RxBuf, 0, 0 };
  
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
  * @brief
  * @param  
  * @retval 1 - ок,   0 - ошибка
  */
BOOL  xMBTCPPortInit( USHORT usTCPPort )
{
  // установить порт и сокет
  ConfigIPNet( ST_MOD_BUS_START );
  
  return 1;
} // xMBTCPPortInit( )

/**
  * @brief
  * @param  
  * @retval 
  */
void  vMBTCPPortClose( void )
{
  SocketClose( SOCK_MB ); 
} // vMBTCPPortClose()

/**
  * @brief ??
  * @param  
  * @retval 
  */
void  vMBTCPPortDisable( void )
{
  
  WR_DEBUG("Disable TCP-ModBus \r\n");
  
} // vMBTCPPortDisable( )

/**
  * @brief
  * @param  
  * @retval 1 - ок,   0 - ошибка
  */
BOOL  xMBTCPPortGetRequest( UCHAR **ppucMBTCPFrame, USHORT * usTCPLength )
{
  *ppucMBTCPFrame = MBBuf.rx_buf;
    
  *usTCPLength = MBBuf.lenRx;// = recv( SOCK_MB, MBBuf.rx_buf, MBBuf.lenTx);
  
  if ( MBBuf.lenRx  > 0 ) return 1;
  else return 0;
  
} // xMBTCPPortGetRequest( )

/**
  * @brief
  * @param  
  * @retval 0 - error, 1 - succsses
  */
BOOL  xMBTCPPortSendResponse( const UCHAR *pucMBTCPFrame, USHORT usTCPLength )
{
  
  if ( usTCPLength != send( SOCK_MB, (uint16_t*)pucMBTCPFrame, usTCPLength ))  
    return FALSE;
  else 
  {
    xMBPortEventPost( EV_FRAME_SENT );
    return TRUE;
  }
  
} // xMBTCPPortGetRequest( )

// xMBPortEventPost( )

/**
  * @brief  
  * @param  
  * @retval	  
  */
void MBTCP_ReceiveIrq( void )
{
  int16_t len;
    
  if ( (len = getSn_RX_RSR( (uint8_t)SOCK_MB) ) > 0) 		    // check Rx data
  {
    if ( len < MB_BUF_LENGHT )   
    {
      len           = recv( SOCK_MB, MBBuf.rx_buf, len);	    // read the received data
  
    }else;
  }else;
  
  if ( len > 0 )  
  {
    MBBuf.lenRx = len;
    xMBPortEventPost( EV_FRAME_RECEIVED );
  }
} // MBTCP_ReceiveIrq( )
#else

#endif

/**
  * @}
  */

/**
  * @}
  */
 
/** (END OF FILE  : MbTcpPort.c) 
*******************************/ 

