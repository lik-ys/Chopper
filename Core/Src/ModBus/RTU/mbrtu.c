/*
 * FreeModbus Libary: A portable Modbus implementation for Modbus ASCII/RTU.
 * Copyright (c) 2006 Christian Walter <wolti@sil.at>
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. The name of the author may not be used to endorse or promote products
 *    derived from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE AUTHOR ``AS IS'' AND ANY EXPRESS OR
 * IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
 * OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
 * IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT
 * NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
 * THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
 * File: $Id: mbrtu.c,v 1.18 2007/09/12 10:15:56 wolti Exp $
 */

/* ----------------------- System includes ----------------------------------*/
#include  <stdlib.h>
#include  <string.h>
#include  <intrinsics.h>
#include  "stm32f3xx_hal.h"
#include  "CommonType.h"

#include  "Debug.h"
/* ----------------------- Platform includes --------------------------------*/
#include  "..\port.h"

/* ----------------------- Modbus includes ----------------------------------*/
#include  "MB_RegComm.h"
#include  "modbus.h"

#include "mb.h"
#include "mbrtu.h"
#include "mbframe.h"

#include "mbcrc.h"
#include "mbport.h"

#include "mb_slave.h"

/* ----------------------- Static variables ---------------------------------*/
static __IO eMBSndState eSndState;
static __IO eMBRcvState eRcvState;
       __IO eMBRcvState gMBRcvState; // копия eRcvState

__IO UCHAR  ucRTUBuf[ MB_SER_PDU_SIZE_MAX ]; // Буфер приема / передачи данных MB
__IO UCHAR  RTU_Buf;

static __IO UCHAR *pucSndBufferCur;          // Указатель на передаваемый байт в пакете
static __IO USHORT usSndBufferCount;         // Длина передаваемого пакета
static __IO USHORT usRcvBufferPos;           // Текущая позиция обрабатываемого байта

static struct 
{
  uint16_t rx;
  uint16_t rx_frame;  
  uint16_t rx_idle;
  uint16_t rx_init;
  uint16_t timExp;
  uint16_t tx;  
  uint16_t init;
} Cnt = {0,0,0,0,0,0,0};
/*
__IO UCHAR *pucSndBufferCur;          // Указатель на передаваемый байт в пакете
__IO USHORT usSndBufferCount;         // Длина передаваемого пакета
__IO USHORT usRcvBufferPos;           // Текущая позиция обрабатываемого байта
*/
/* ----------------------- Start implementation -----------------------------*/

eMBErrorCode
eMBRTUInit( UCHAR ucSlaveAddress, UCHAR ucPort, ULONG ulBaudRate, eMBParity eParity )
{
    eMBErrorCode    eStatus = MB_ENOERR;
    ULONG           usTimerT35_50us;
    
    uint32_t freq;
    freq = HAL_RCC_GetPCLK1Freq( );
    

    ENTER_CRITICAL_SECTION(  );

    /* Modbus RTU uses 8 Databits. */
    if( xMBPortSerialInit( ucPort, ulBaudRate, 8, eParity ) != TRUE )
    {
        eStatus = MB_EPORTERR;
    }
    else
    {
        usTimerT35_50us = (int)floor( freq / ( (MB_TIM_PERIOD_ARR) * ( ulBaudRate/3.5 ) ));

        if( xMBPortTimersInit( ( USHORT ) usTimerT35_50us ) != TRUE )
        {
            eStatus = MB_EPORTERR;
        }
    }
    EXIT_CRITICAL_SECTION(  );

    return eStatus;
} // eMBRTUInit()

/**
*
*/
void
eMBRTUStart( void )
{
    ENTER_CRITICAL_SECTION(  );
    /* Initially the receiver is in the state STATE_RX_INIT. we start
     * the timer and if no character is received within t3.5 we change
     * to STATE_RX_IDLE. This makes sure that we delay startup of the
     * modbus protocol stack until the bus is free.
     */
    eRcvState = STATE_RX_INIT;

    usRcvBufferPos = 0;               // Инициализация буфера приема
    eEventState = STATE_IDLE;         // Инициализация переменной контроля событий

    vMBPortSerialEnable( RX_ON, TX_OFF );

    EXIT_CRITICAL_SECTION(  );
}//

void
eMBRTUStop( void )
{
    ENTER_CRITICAL_SECTION(  );
    vMBPortSerialEnable( RX_OFF, TX_OFF);
    vMBPortTimersDisable(  );
    EXIT_CRITICAL_SECTION(  );
}//

// принять данные
eMBErrorCode
eMBRTUReceive( UCHAR * pucRcvAddress, UCHAR ** pucFrame, USHORT * pusLength )
{
    // BOOL            xFrameReceived = (BOOL)FALSE;  // ??
    eMBErrorCode    eStatus = MB_ENOERR;

    ENTER_CRITICAL_SECTION(  ); // запрет прерываний
    assert( usRcvBufferPos < MB_SER_PDU_SIZE_MAX );

    /* Length and CRC check */
    if( ( usRcvBufferPos >= MB_SER_PDU_SIZE_MIN )
        && ( usMBCRC16( (UCHAR*)ucRTUBuf, usRcvBufferPos ) == 0 ) )
    {
        /* Save the address field. All frames are passed to the upper layed
         * and the decision if a frame is used is done there.
         */
        *pucRcvAddress = ucRTUBuf[MB_SER_PDU_ADDR_OFF];
        Cnt.rx_frame++;

        /* Total length of Modbus-PDU is Modbus-Serial-Line-PDU minus
         * size of address field and CRC checksum.
         */
        *pusLength = ( USHORT )( usRcvBufferPos - MB_SER_PDU_PDU_OFF - MB_SER_PDU_SIZE_CRC );

        /* Return the start of the Modbus PDU to the caller. */
        *pucFrame = ( UCHAR * ) & ucRTUBuf[MB_SER_PDU_PDU_OFF];
    }
    else
    {
        eStatus = MB_EIO;
        MB_DEBUG("Ошибка CRC !!_");
    }

    usRcvBufferPos = 0;
    EXIT_CRITICAL_SECTION(  );
    return eStatus;
} // eMBRTUReceive()


// передать данные   peMBFrameSendCur
eMBErrorCode
eMBRTUSend( UCHAR ucSlaveAddress, const UCHAR * pucFrame, USHORT usLength )
{
    eMBErrorCode    eStatus = MB_ENOERR;
    USHORT          usCRC16;

    ENTER_CRITICAL_SECTION(  );

    /* Check if the receiver is still in idle state. If not we where to
     * slow with processing the received frame and the master sent another
     * frame on the network. We have to abort sending the frame.
     */
    if( eRcvState == STATE_RX_IDLE )
    {               
        /* First byte before the Modbus-PDU is the slave address. */
        pucSndBufferCur = ( UCHAR * ) pucFrame - 1;
        usSndBufferCount = 1;

        /* Now copy the Modbus-PDU into the Modbus-Serial-Line-PDU. */
        pucSndBufferCur[MB_SER_PDU_ADDR_OFF] = ucSlaveAddress;
        usSndBufferCount += usLength;

        /* Calculate CRC16 checksum for Modbus-Serial-Line-PDU. */
        usCRC16 = usMBCRC16( ( UCHAR * ) pucSndBufferCur, usSndBufferCount );
        ucRTUBuf[usSndBufferCount++] = ( UCHAR )( usCRC16 & 0xFF );
        ucRTUBuf[usSndBufferCount++] = ( UCHAR )( usCRC16 >> 8 );

        /* Activate the transmitter. */
        eSndState = STATE_TX_XMIT;  
        
        
        vMBPortSerialEnable( RX_OFF, TX_ON );
        //for  ( uint32_t i = 100000; i > 2; i-- ) __NOP();
    }
    else
    {
        eStatus = MB_EIO;
    }
    EXIT_CRITICAL_SECTION(  ); // TODO запрещать только прерывание от UART
    return eStatus;
} // eMBRTUSend()


// функции вызываются по прерываниям UART // Вызывается по указателю pxMBFrameCBByteReceived
BOOL
xMBRTUReceiveFSM( void )
{
    BOOL            xTaskNeedSwitch = (BOOL)FALSE;
    UCHAR           ucByte;
    
    ///assert( eSndState == STATE_TX_IDLE );

    /* Always read the character. */
    ( void )xMBPortSerialGetByte( ( uint8_t * ) & ucByte );

    switch ( eRcvState )
    {
        /* If we have received a character in the init state we have to
         * wait until the frame is finished.
         */
    case STATE_RX_INIT:
        vMBPortTimersEnable(  );
        
        Cnt.rx_init ++;
        //Cnt.rx = Cnt.rx_idle  = Cnt.timExp = Cnt.tx = 0;
        
        ucRTUBuf[ usRcvBufferPos++] = ucByte;// if ( usRcvBufferPos > MB_SER_PDU_SIZE_MIN ) 
        eRcvState = STATE_RX_RCV;
        
        break;

        /* In the error state we wait until all characters in the
         * damaged frame are transmitted.
         */
    case STATE_RX_ERROR:
        vMBPortTimersEnable( );
        break;

        /* In the idle state we wait for a new character. If a character
         * is received the t1.5 and t3.5 timers are started and the
         * receiver is in the state STATE_RX_RECEIVCE.
         */
    case STATE_RX_IDLE:
        //usRcvBufferPos = 0;
        ucRTUBuf[ usRcvBufferPos ++ ] = ucByte;
        //usRcvBufferPos++;
        
        Cnt.rx = 0;
        Cnt.rx++;
        
        Cnt.rx_idle++;
        //vMBPortTimersDisable( );
        //HAL_UART_Abort_IT(pMBuart);                
        //eMBRTUStart();                
        //HAL_UART_Receive_IT( pMBuart, (uint8_t*)ucRTUBuf, MB_SER_PDU_SIZE_MAX);
        eRcvState = STATE_RX_RCV;
        
        /* Enable t3.5 timers. */
        vMBPortTimersEnable( );
        break;

        /* We are currently receiving a frame. Reset the timer after
         * every character received. If more than the maximum possible
         * number of bytes in a modbus frame is received the frame is
         * ignored.
         */
    case STATE_RX_RCV:
        Cnt.rx++;   Cnt.rx_init = 0;
        if( usRcvBufferPos < MB_SER_PDU_SIZE_MAX )
        {
          ucRTUBuf[usRcvBufferPos++] = ucByte;
          //usRcvBufferPos++;
        }
        else
        {
            eRcvState = STATE_RX_ERROR;
        }
        vMBPortTimersEnable(  );
        break;
    }
    gMBRcvState = eRcvState;
    return xTaskNeedSwitch;
} // xMBRTUReceiveFSM( void )

/*
**
*/
void IncRcvBufPos( int32_t inc )
{
  //if ( inc > 0 )  usRcvBufferPos = inc;
  //else assert( inc < 0 || inc > 2);
  
  vMBPortTimersEnable( );
}

/* 
** вызывается в прерывании по указателю pxMBFrameCBTransmitterEmpty()
*/
BOOL
xMBRTUTransmitFSM( void )
{
    BOOL            xNeedPoll = (BOOL)FALSE;

    assert( eRcvState == STATE_RX_IDLE );

    switch ( eSndState )
    {
        /* We should not get a transmitter event if the transmitter is in
         * idle state.  */
    case STATE_TX_IDLE:
        /* enable receiver/disable transmitter. */
        vMBPortSerialEnable( RX_ON, TX_OFF );
        break;

    case STATE_TX_XMIT:
        /* check if we are finished. */
        if( usSndBufferCount != 0 )
        {          
            vMBPortSerialEnable( RX_OFF, TX_ON );

            //xMBPortSerialPutByte( ( CHAR )*pucSndBufferCur );  
            if (HAL_OK == HAL_UART_Transmit_IT( pMBuart, (uint8_t*)pucSndBufferCur, usSndBufferCount) )
            {
              usSndBufferCount = 0;
            }
            else ;
            Cnt.tx++;
            //pucSndBufferCur++;  /* next byte in sendbuffer. */
            //usSndBufferCount--;
            if ( 0 == usSndBufferCount )
            {
               xNeedPoll = FALSE;      //
            }
        }
        else
        {
            xNeedPoll = xMBPortEventPost( EV_FRAME_SENT );
            /* Disable transmitter. This prevents another transmit buffer
             * empty interrupt. */
            vMBPortSerialEnable( RX_ON, TX_OFF );
            eSndState = STATE_TX_IDLE;
            //usRcvBufferPos = 0;
        }
        break;
    default:
      assert(usSndBufferCount == 0);
    }

    return xNeedPoll;
} // xMBRTUTransmitFSM( void )

/*
*
*/
void RTU_TxComplete( void )
{
  xMBPortEventPost( EV_FRAME_SENT );
  /* Disable transmitter. This prevents another transmit buffer
   * empty interrupt. */
  
  //for  ( uint32_t i = 100000; i > 2; i-- ) __NOP();
  vMBPortSerialEnable( RX_ON, TX_OFF );

  eSndState = STATE_TX_IDLE;  
  usRcvBufferPos = 0;
} //RTU_TxComplete()


BOOL
xMBRTUTimerT35Expired( void )     // pxMBPortCBTimerExpired
{
    BOOL            xNeedPoll = (BOOL)FALSE;
         
    switch ( eRcvState )
    {
        /* Timer t35 expired. Startup phase is finished. */
    case STATE_RX_INIT:
        xNeedPoll = xMBPortEventPost( EV_READY );
        Cnt.init ++;
        break;

        /* A frame was received and t35 expired. Notify the listener that
         * a new frame was received. */
    case STATE_RX_RCV: 
        
        Cnt.timExp++;
        //usRcvBufferPos = 0;
        
        xNeedPoll = xMBPortEventPost( EV_FRAME_RECEIVED );
                
        eEventState = STATE_RECEIVED;       // Событие - принят новый пакет
        break;                               

        /* An error occured while receiving the frame. */
    case STATE_RX_ERROR:
        break;

        /* Function called in an illegal state. */
    default:
        assert( ( eRcvState == STATE_RX_INIT ) ||
                ( eRcvState == STATE_RX_RCV ) || ( eRcvState == STATE_RX_ERROR ) );
    }

    vMBPortTimersDisable(  );
    eRcvState = STATE_RX_IDLE;

    return xNeedPoll;                                            
} // xMBRTUTimerT35Expired( void )

