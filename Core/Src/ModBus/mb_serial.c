/*******************************************************************************
*
* Copyright (C) 2009 Sharopin Yuri
*
* File              : mb_serial.c
* Compiler          : IAR EWAARM 8.32
* Version           : 0.0
* Last modified     : 17.10.2022
*
* Support mail      : yshar@ngs.ru
*
* Target MCU        : MCU: stm32f3xx @ (Xtal = MHz | CPUclk = MHz)
* Description       : UART для MB
*                   : 

* Hardware          : .sch .pcb
*
********************************************************************************/

/*===============================[ SPECIAL ]===================================*/ 
//  Условная компиляция

/*===============================[ IMPORT DECLARATIONS ]=======================*/ 
// Все системные, библиотечные и заголовочные файлы 
/* ----------------------------- [ System includes   ]-------------------------*/
//#include   <> //  MCS 
/*-------------------------------[ Platform level    ]-------------------------*/
#include "port.h"
#include "include/mbport.h"
#include "CommonType.h"
/*-------------------------------[ Standart libs     ]-------------------------*/
//#include   <> // 
/*-------------------------------[ Application Level ]-------------------------*/

#include   "mb_slave.h"
#include   "rtu/mbrtu.h" 
#include   "main.h"
#include   "modbus.h"

uint32_t   CntUart = 0;
uint32_t   CntUart1 = 0;

/*===============================[ PRIVATE CONSTANTS ]=======================*/ 
// Все частные #defines и constants должны быть объявлены в данном разделе. 
/*===============================[ PRIVATE TYPES ]===========================*/ 
// Все частные типы, которые используются в данном исходном файле, должны быть объявлены в данном разделе.  
/*===============================[ PRIVATE VARIABLES ]=======================*/ 
// В этом разделе объявляются все частные переменные.  
/*===============================[ PRIVATE PSEUDO FUNCTIONS ]================*/ 
// Все макросы должны быть объявлены в этом разделе.  
/*===============================[ PUBLIC  VARIABLES ]=========================*/ 
// Все глобальные переменные должны быть заданы в этом разделе. 

// extern __IO eMBEventState    eEventState; 


/*===============================[ PRIVATE FUNCTIONS ]=======================*/ 
// Все частные функции, используемые в данном исходном файле, должны быть объявлены в этом разделе.  


BOOL  xMBPortSerialInit( uint8_t ucPort,     ULONG     ulBaudRate,
                         UCHAR ucDataBits, eMBParity eParity )
{   
  // конфигурация UART в MX_USART3_UART_Init() 
  // TODO UART IRQ_RX
  return (BOOL)TRUE;
}

/**
* @brief  Управление приемо-передатчиком RS-485  
* @param  1 - _OUTPUT; 0 - _INPUT
* @retval	  
*/
void RS485_direction( uint8_t direction )
{
#if ( 0 == MB_DIR_HARDWARE_RS485 )  
#else
  if ( _INPUT == direction ){ 
    //for (uint32_t i = 2000; i>1; i--)__NOP();
    HAL_GPIO_WritePin( DIR_RS_GPIO_Port, DIR_RS_Pin, GPIO_PIN_RESET );
  }
  else  {
    //for (uint32_t i = 2000; i>1; i--)__NOP();
    HAL_GPIO_WritePin( DIR_RS_GPIO_Port, DIR_RS_Pin, GPIO_PIN_SET );
  }
#endif
}//RS485_direction()

//-------------------------- [  ] --------------------------
/*! \ingroup 
* Function Name  : vMBPortSerialInt
* \brief         : Разрешить/запретить прерывание от приемника/передаттчика
* \param Input   : None
* \param Output  : None
* \return        : None
*/
//------------------------------------------------------------------------------
void vMBPortSerialInt( Rx_on_off_t  rx,   Tx_on_off_t  tx)
{
  if ( RX_ON == rx )
  {    
    //HAL_UART_AbortTransmit_IT(pMBuart);
    HAL_UART_Receive_IT( pMBuart, (uint8_t *)&RTU_Buf, 1 );//10 * MB_SER_PDU_SIZE_MIN );
  }else 
  if ( TX_ON == tx ) 
  {
    //HAL_UART_AbortReceive_IT(pMBuart);
  }else;
} // vMBPortSerialInt()

///////////////////////////////////////////////////////////////////////////////
// Поддержка аппаратных функций USART

// Разрешение использования приемопередатчиков USART
void vMBPortSerialEnable( Rx_on_off_t xRxEnable,  Tx_on_off_t xTxEnable )
{ 
 
  if( xRxEnable == RX_ON  &&  xTxEnable == TX_ON)
  {
    MB_DEBUG(" Только полудуплексный режим ");
    assert(1);
    return;     /// Только полудуплексный режим 
  }
// Настройка приемника
  if( xRxEnable == RX_ON )
  {
    eEventState = STATE_RECEIVED;
    RS485_direction( _INPUT );                          // RS_DIR - Направление на вход    
    vMBPortSerialInt( RX_ON, TX_OFF );                  // разрешить прерывание при приеме
    return;
  } 
  else {                           
    vMBPortSerialInt( RX_OFF, TX_OFF );                 // Запрещение прерывания 
  }  
  // Настройка передатчика 
  if( xTxEnable == TX_ON )
  {                                                     // Настройка передатчика
    RS485_direction( _OUTPUT );                         // RS_DIR - Направление на выход
    vMBPortSerialInt( RX_OFF, TX_ON );                  // По пустому US_THR
    eEventState = STATE_TRANSMITTED;
    return;
  } 
  else {                                                // Запрещение передачи
    vMBPortSerialInt( RX_OFF, TX_OFF );           
  }
} // vMBPortSerialEnable()


static uint32_t cntUART1 = 0;
///////////////////////////////////////////////////////////////////////////////
// Обработчики прерываний приема передачи USART
void vMBSerialPortISR( void )
{
  static uint16_t cntTx = 0;  
  //uint32_t status = pMBuart->Instance->ISR; 
 
  switch( eEventState )    // 
  {
    case STATE_RECEIVED:    
      if ( isMBState( ) == STATE_ENABLED ) 
      {        
        pxMBFrameCBByteReceived( );    //== xMBRTUReceiveFSM()       
        IncRcvBufPos( pMBuart->RxXferSize - pMBuart->RxXferCount ); 
        cntUART1++;
        //xMBPortSerialGetByte(&data);         
      }else{
        assert( isMBState( ) );
      }      
      break;
      
    case STATE_TRANSMITTED:
      pxMBFrameCBTransmitterEmpty(); // xMBRTUTransmitFSM()
      cntTx ++;      
      break; 
      
    default:
      assert( (eEventState != STATE_RECEIVED) && (eEventState != STATE_TRANSMITTED) );
      break;
  } // switch( eEventState )  
} // vMBSerialPortISR()

/*
*
*/
BOOL     xMBPortSerialGetByte( uint8_t * pucByte )
{ 
  *pucByte = *(pMBuart->pRxBuffPtr - 1);
  return (BOOL)TRUE;
}

/*
*
*/
BOOL     xMBPortSerialPutByte( uint8_t ucByte )
{
  //pMBuart->Instance->TDR = ucByte;
  if ( HAL_OK == HAL_UART_Transmit_IT( pMBuart, &ucByte, 1) )  
    return (BOOL)TRUE;  
  else 
    return (BOOL)FALSE;
}

/*
*  заполнен весь буфер UART
*/
void HAL_UART_RxCpltCallback( UART_HandleTypeDef *huart )
{
  if ( huart == pMBuart ) 
  {
    //vMBPortSerialEnable( RX_ON, TX_OFF );
    CntUart++;
    vMBSerialPortISR( );
    vMBPortSerialInt( RX_ON, TX_OFF );
  }
}//

uint16_t cntError = 0;
/*
*
*/
void HAL_UART_ErrorCallback( UART_HandleTypeDef *huart )
{
  if ( huart == pMBuart ) 
  {
    MB_DEBUG( "ErrorCode = %i\r\n ", pMBuart->ErrorCode );
    cntError++;
  }
} // 

/*
*  
*/
void  HAL_UART_TxCpltCallback( UART_HandleTypeDef *huart )
{  
  if ( huart == pMBuart )
  {
    //vMBSerialPortISR( );
    RTU_TxComplete();
  }  
}

void HAL_UARTEx_RxEventCallback( UART_HandleTypeDef *huart, uint16_t size )
{
  if ( huart == pMBuart )
  {
    // запускаем таймер
    vMBPortTimersEnable(  );
    CntUart1++;
  }  
}
/** (END OF FILE  : mb_serial.c) 
*******************************/