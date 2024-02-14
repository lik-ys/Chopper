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
 * File: $Id: mb.c,v 1.27 2007/02/18 23:45:41 wolti Exp $
 */

    /*
    В Модуле mb.c определен интерфейс для прикладной программы. В нем содержаться основные
    функции и типы, необходимые для стека протоклов MB.

    Для начала прикладнпя программа (ПП) должна вызвать функцию eMBInit(). Если устройство готово
    для ответов на запросы сети ПП должна вызввать eMBEnable() для активизации работы протокола.

    В основном цикле периодически должна вызываться  функция eMBPoll(). Период ее вызова зависит
    от настройки timeout в MB. Если используется RTOS, то должна создаваться задача и она должна
    вызывать функцию eMBPoll().



    */
/* ----------------------- System includes ----------------------------------*/
#include <stdlib.h>
#include <string.h>
#include "stm32f3xx_hal.h"
/* ----------------------- Platform includes --------------------------------*/
#include "port.h"
#include "Debug.h"
#include "CommonType.h"
#include "Config.h"
/* ----------------------- Modbus includes ----------------------------------*/
#include "MB_RegComm.h"
   
#include "include\mb.h"
#include "mbconfig.h"
#include "include\mbframe.h"
#include "include\mbproto.h"
#include "include\mbfunc.h"
#include "include\mbport.h"
   
#include "mb_slave.h"
#include "modbus.h"
#include "..\SysTikc.h"
#include "addres.h"

#if MB_RTU_ENABLED == 1
  #include "rtu\mbrtu.h"
  #include "rtu\mbcrc.h"
  #define MB_PORT_HAS_CLOSE 0
#endif

#if MB_ASCII_ENABLED == 1
  #include "ascii\mbascii.h"
#endif

#if MB_TCP_ENABLED == 1
  #include "tcp\mbtcp.h"
  #define MB_PORT_HAS_CLOSE 1
#endif

#ifndef MB_PORT_HAS_CLOSE
#define MB_PORT_HAS_CLOSE 0
#endif

/* ----------------------- Static variables ---------------------------------*/

static UCHAR    ucMBAddress;            // адрес устройства
static eMBMode  eMBCurrentMode;         // Режим работы RTU, ASCII, TCP (см. mb.h)

static eMBState_t   eMBState = STATE_NOT_INITIALIZED;
sMbStatistics_t     sMbStat  = { 0, 0, 0, 0};

/* Functions pointer which are initialized in eMBInit( ). Depending on the
 * mode (RTU or ASCII) the are set to the correct implementations.
 */
static peMBFrameSend    peMBFrameSendCur;
static pvMBFrameStart   pvMBFrameStartCur;
static pvMBFrameStop    pvMBFrameStopCur;
static peMBFrameReceive peMBFrameReceiveCur;
static pvMBFrameClose   pvMBFrameCloseCur;

/* Callback functions required by the porting layer. They are called when
 * an external event has happend which includes a timeout or the reception
 * or transmission of a character.
 */
BOOL( *pxMBFrameCBByteReceived ) ( void );
BOOL( *pxMBFrameCBTransmitterEmpty ) ( void );
BOOL( *pxMBPortCBTimerExpired ) ( void );

BOOL( *pxMBFrameCBReceiveFSMCur ) ( void );
BOOL( *pxMBFrameCBTransmitFSMCur ) ( void );

/* An array of Modbus functions handlers which associates Modbus function
 * codes with implementing functions.
 */
static xMBFunctionHandler xFuncHandlers[MB_FUNC_HANDLERS_MAX] =
{
  #if MB_FUNC_OTHER_REP_SLAVEID_ENABLED > 0
      {MB_FUNC_OTHER_REPORT_SLAVEID, eMBFuncReportSlaveID},
  #endif
  #if MB_FUNC_READ_INPUT_ENABLED > 0
      {MB_FUNC_READ_INPUT_REGISTER, eMBFuncReadInputRegister},
  #endif
  #if MB_FUNC_READ_HOLDING_ENABLED > 0
      {MB_FUNC_READ_HOLDING_REGISTER, eMBFuncReadHoldingRegister},
  #endif
  #if MB_FUNC_WRITE_MULTIPLE_HOLDING_ENABLED > 0
      {MB_FUNC_WRITE_MULTIPLE_REGISTERS, eMBFuncWriteMultipleHoldingRegister},
  #endif
  #if MB_FUNC_WRITE_HOLDING_ENABLED > 0
      {MB_FUNC_WRITE_REGISTER, eMBFuncWriteHoldingRegister},
  #endif
  #if MB_FUNC_READWRITE_HOLDING_ENABLED > 0
      {MB_FUNC_READWRITE_MULTIPLE_REGISTERS, eMBFuncReadWriteMultipleHoldingRegister},
  #endif
  #if MB_FUNC_READ_COILS_ENABLED > 0
      {MB_FUNC_READ_COILS, eMBFuncReadCoils},
  #endif
  #if MB_FUNC_WRITE_COIL_ENABLED > 0
      {MB_FUNC_WRITE_SINGLE_COIL, eMBFuncWriteCoil},
  #endif
  #if MB_FUNC_WRITE_MULTIPLE_COILS_ENABLED > 0
      {MB_FUNC_WRITE_MULTIPLE_COILS, eMBFuncWriteMultipleCoils},
  #endif
  #if MB_FUNC_READ_DISCRETE_INPUTS_ENABLED > 0
      {MB_FUNC_READ_DISCRETE_INPUTS, eMBFuncReadDiscreteInputs},
  #endif
};

/* ----------------------- Start implementation -----------------------------*/
eMBErrorCode
eMBInit( eMBMode eMode, UCHAR ucSlaveAddress, UCHAR ucPort, ULONG ulBaudRate, eMBParity eParity )
{
    eMBErrorCode    eStatus = MB_ENOERR;

    /* check preconditions */
    if( ( ucSlaveAddress == MB_ADDRESS_BROADCAST ) ||
        ( ucSlaveAddress < MB_ADDRESS_MIN ) || ( ucSlaveAddress > MB_ADDRESS_MAX ) )
    {
        eStatus = MB_EINVAL;
    }
    else
    {
        ucMBAddress = ucSlaveAddress;           // Назначение адреса устройству

        switch ( eMode )
        {
#if MB_RTU_ENABLED > 0
        case MB_RTU:
            pvMBFrameStartCur = eMBRTUStart;
            pvMBFrameStopCur = eMBRTUStop;
            peMBFrameSendCur = eMBRTUSend;
            peMBFrameReceiveCur = eMBRTUReceive;
            pvMBFrameCloseCur = MB_PORT_HAS_CLOSE ? vMBPortClose : NULL;
            pxMBFrameCBByteReceived = xMBRTUReceiveFSM;         /// ISR USART
            pxMBFrameCBTransmitterEmpty = xMBRTUTransmitFSM;    /// ISR USART
            pxMBPortCBTimerExpired = xMBRTUTimerT35Expired;     /// ISR TIMER

            //pTestInputValue = TestInputValue;

            eStatus = eMBRTUInit( ucMBAddress, ucPort, ulBaudRate, eParity );
            break;
#endif
#if MB_ASCII_ENABLED > 0
        case MB_ASCII:
            pvMBFrameStartCur = eMBASCIIStart;
            pvMBFrameStopCur = eMBASCIIStop;
            peMBFrameSendCur = eMBASCIISend;
            peMBFrameReceiveCur = eMBASCIIReceive;
            pvMBFrameCloseCur = MB_PORT_HAS_CLOSE ? vMBPortClose : NULL;
            pxMBFrameCBByteReceived = xMBASCIIReceiveFSM;
            pxMBFrameCBTransmitterEmpty = xMBASCIITransmitFSM;
            pxMBPortCBTimerExpired = xMBASCIITimerT1SExpired;

            eStatus = eMBASCIIInit( ucMBAddress, ucPort, ulBaudRate, eParity );
            break;
#endif
        default:
            eStatus = MB_EINVAL;
        }

        if( eStatus == MB_ENOERR )
        {
            if( !xMBPortEventInit(  ) )
            {
                /* port dependent event module initalization failed. */
                eStatus = MB_EPORTERR;
            }
            else
            {
                eMBCurrentMode = eMode;
                eMBState = STATE_DISABLED;
            }
        }
    }
    return eStatus;
} // eMBInit()

#if ( MB_TCP_ENABLED > 0 )
eMBErrorCode
eMBTCPInit( USHORT ucTCPPort )
{
    eMBErrorCode    eStatus = MB_ENOERR;

    if( ( eStatus = eMBTCPDoInit( ucTCPPort ) ) != MB_ENOERR )
    {
        eMBState = STATE_DISABLED;
    }
    else if( !xMBPortEventInit(  ) )
    {
        /* Port dependent event module initalization failed. */
        eStatus = MB_EPORTERR;
    }
    else
    {
        pvMBFrameStartCur       = eMBTCPStart;
        pvMBFrameStopCur        = eMBTCPStop;
        peMBFrameReceiveCur     = eMBTCPReceive;
        peMBFrameSendCur        = eMBTCPSend;
        pvMBFrameCloseCur       = MB_PORT_HAS_CLOSE ? vMBTCPPortClose : NULL;
        ucMBAddress             = MB_TCP_PSEUDO_ADDRESS;
        eMBCurrentMode          = MB_TCP;
        eMBState                = STATE_DISABLED;
    }
    return eStatus;
}
#endif

eMBErrorCode
eMBRegisterCB( UCHAR ucFunctionCode, pxMBFunctionHandler pxHandler )
{
    int             i;
    eMBErrorCode    eStatus;

    // в MB коды функций от 1 до 127
    if( ( 0 < ucFunctionCode ) && ( ucFunctionCode <= 127 ) )
    {
        ENTER_CRITICAL_SECTION(  );
        if( pxHandler != NULL )
        {
            for( i = 0; i < MB_FUNC_HANDLERS_MAX; i++ )
            {
                // если  пусто или тоже самое, записываем код функции MB
                if( ( xFuncHandlers[i].pxHandler == NULL ) ||
                    ( xFuncHandlers[i].pxHandler == pxHandler ) )
                {
                    xFuncHandlers[i].ucFunctionCode = ucFunctionCode;
                    xFuncHandlers[i].pxHandler = pxHandler;
                    break;
                }
            }
            eStatus = ( i != MB_FUNC_HANDLERS_MAX ) ? MB_ENOERR : MB_ENORES;
        }
        else
        {
            for( i = 0; i < MB_FUNC_HANDLERS_MAX; i++ )
            {
                if( xFuncHandlers[i].ucFunctionCode == ucFunctionCode )
                {
                    xFuncHandlers[i].ucFunctionCode = 0;
                    xFuncHandlers[i].pxHandler = NULL;
                    break;
                }
            }
            /* Remove can't fail. */
            eStatus = MB_ENOERR;
        }
        EXIT_CRITICAL_SECTION(  );
    }
    else
    {
        eStatus = MB_EINVAL;
    }
    return eStatus;
}


eMBErrorCode
eMBClose( void )
{
    eMBErrorCode    eStatus = MB_ENOERR;

    if( eMBState == STATE_DISABLED )
    {
        if( pvMBFrameCloseCur != NULL )
        {
            pvMBFrameCloseCur(  );
        }
    }
    else
    {
        eStatus = MB_EILLSTATE;
    }
    return eStatus;
}

eMBErrorCode
eMBEnable( void )
{
    eMBErrorCode    eStatus = MB_ENOERR;

    if( eMBState == STATE_DISABLED )
    {
        /* Activate the protocol stack. */
        pvMBFrameStartCur(  );
        eMBState = STATE_ENABLED;
    }
    else
    {
        eStatus = MB_EILLSTATE;
    }
    return eStatus;
}

eMBErrorCode
eMBDisable( void )
{
    eMBErrorCode    eStatus;

    if( eMBState == STATE_ENABLED )
    {
        pvMBFrameStopCur(  );
        eMBState = STATE_DISABLED;
        eStatus = MB_ENOERR;
    }
    else if( eMBState == STATE_DISABLED )
    {
        eStatus = MB_ENOERR;
    }
    else
    {
        eStatus = MB_EILLSTATE;
    }
    return eStatus;
}

eMBErrorCode
eMBPoll( void )
{
    static UCHAR   *ucMBFrame;        // указатель на кадр PDU
    // как он должен инициализироваться

    static UCHAR    ucRcvAddress;     // полученный адрес
    static UCHAR    ucFunctionCode;   // код функцмм MB
    static USHORT   usLength;         // длина данных
    static eMBException eException;   // исключительные ситуации протокола

    // static uint32_t CntMBError = 0;        // счетчик ошибок МБ

    int             i;
    eMBErrorCode    eStatus = MB_ENOERR;  // общий статус протокола
    eMBEventType    eEvent;               // событие протокла (готов, кадр получен, ?функция выполнена?, кадр отправлен)

    if (eMBCurrentMode != MB_RTU)
    {
      // Ошибка инициализации МБ
    }
    /* Check if the protocol stack is ready. */
    switch( eMBState )    // 
    {
      case STATE_DISABLED:        
        return eMBEnable();
        break;
      case STATE_NOT_INITIALIZED:

        if ( MB_ENOERR != eMBInit( MB_RTU, gAddr, MB_NUM_USART, MB_BAUD_RATE, (eMBParity)MB_PAR_NONE ) )
        {
          WR_DEBUG("Ошибка инициализации протокола МБ_");   // ошибка инициализации протокола МБ
        }        
       
        break;
      default:
        break;
    } // switch(  )    

    /* Check if there is a event available. If not return control to caller.
     * Otherwise we will handle the event. */
    if( xMBPortEventGet( &eEvent ) == TRUE )
    {  // произошло любое событие, получен, отправлен кадр или выполнена функция, обработаем его
        switch ( eEvent )
        {
        case EV_READY: // лишний код, или TODO
            break;

        case EV_FRAME_RECEIVED: // кадр получен
            //SaveSysTickCntEvent( EV_MB_FRAME_RECEIVED );// Вычисление времени ответа на запрос МБ. Засечь время
            WR_DEBUG("usRcvBufferPos == %i", GetBufPos());

            eStatus = peMBFrameReceiveCur( &ucRcvAddress, &ucMBFrame, &usLength );
            if( eStatus == MB_ENOERR )
            {
                /* Check if the frame is for us. If not ignore the frame. */
                if( ( ucRcvAddress == ucMBAddress ) || ( ucRcvAddress == MB_ADDRESS_BROADCAST ) )
                {
                    ( void )xMBPortEventPost( EV_EXECUTE ); // ?записать прошлое событие?
                } else{}// error++
            }else{}// error++
            break;

        case EV_EXECUTE: // выполнение  функции
            ucFunctionCode = ucMBFrame[MB_PDU_FUNC_OFF];

            //HlSoftDetermination( ucFunctionCode );        // определить версию ПО по первой функции МБ

            eException = MB_EX_ILLEGAL_FUNCTION;
            for( i = 0; i < MB_FUNC_HANDLERS_MAX; i++ )
            {
                /* No more function handlers registered. Abort. */
                if( xFuncHandlers[i].ucFunctionCode == 0 )
                {
                    break;
                }
                else if( xFuncHandlers[i].ucFunctionCode == ucFunctionCode )
                {
                    eException =   xFuncHandlers[i].pxHandler( ucMBFrame, &usLength );
                    break;
                }
            }
            /* If the request was not sent to the broadcast address we
             * return a reply. */
            // На широковещательную посылку нет ответа
            if( ucRcvAddress != MB_ADDRESS_BROADCAST )
            {
                if( eException != MB_EX_NONE )
                {
                    /* An exception occured. Build an error frame. */
                    usLength = 0;
                    ucMBFrame[usLength++] = ( UCHAR )( ucFunctionCode | MB_FUNC_ERROR );
                    ucMBFrame[usLength++] = eException; // error++
                }
                //vMBPortSerialEnable( RX_OFF, TX_ON );
                //eEventState = STATE_TRANSMITTED;
                eStatus = peMBFrameSendCur( ucMBAddress, ucMBFrame, usLength );                
            }
            break;

        case EV_FRAME_SENT:   // кадр передан
          SaveSysTickCntEvent( EV_MB_CONNECT ); // Вычисление времени ответа на запрос МБ. Засечь время - вычислить разницу.
          //sMbStat.CntFrame ++;sMbStat.SumCntFrame ++;
          //sMbStat.SumDeltaTimeFrame += g_State.tick[ EV_MB_FRAME_SENT ] - g_State.tick[ EV_MB_FRAME_RECEIVED ];
            break;
        } // switch ( eEvent )

        
    } // if( xMBPortEventGet( &eEvent ) == TRUE )
    else  // Распознать зависание МБ - отсутствие связи МБ
    { 
      MB_DEBUG("Error");
      usLength = 0;
      
      if ( ProcessSysTickCntEvent( MB_TIME_OUT_NO_FRAME, EV_MB_CONNECT, _ON ) ) 
      {
        //ChangeBitErrors( SET, (eBits16_t )BIT_CONNECT_ERROR, (eMbRgErr_t)REG_R_ES_ERRORS_SWEEP );
        //eMBClose( );
        //eMBState = STATE_NOT_INITIALIZED;
        //eMBEnable( );
        gState.st = ST_IDLE;
        //sMbStat.SumCntFrame = 0; sMbStat.SumDeltaTimeFrame = 0;
        //NVIC_SystemReset();
      }else;
    } // else
    return eStatus;
} // eMBPoll( void )

eMBState_t  isMBState( void )
{
  return eMBState;
}

#if ( 1 ==  MB_TCP_ENABLED )
/**
  * @brief
  * @param
  * @retval
  */
eMBState_t MBTCP_Start( void )
{
#if ( 1  == MOD_BUS_TCP_ENABLE )
  if ( MB_ENOERR != eMBTCPInit(  MB_TCP_PORT ) ) // 502
  {
    WR_DEBUG("Error MB_TCP Init !!! \r\a\n");
    return eMBState = STATE_NOT_INITIALIZED;
  }
  else {
    eMBEnable(  );
    return eMBState = STATE_ENABLED;
  }
#endif
} // MBTCP_Start( )

/**
  * @brief test mb-connect
  * @param
  * @retval
  */
void eMBTestConnect( void )
{
  #if ( 1  == MOD_BUS_TCP_ENABLE )
  if ( ST_SOCK_ESTABLISHED != g_SOCKs_St.aSockSt[SOCK_MB]  &&
       ST_SOCK_LISTEN      != g_SOCKs_St.aSockSt[SOCK_MB]  &&
       ST_SOCK_UDP         != g_SOCKs_St.aSockSt[SOCK_MB]  )
  {
      MBTCP_Start( );//RepairMBConnect();
  }else;

  if ( ST_SOCK_ESTABLISHED == g_SOCKs_St.aSockSt[SOCK_MB])
  {
    if ( 0 == sMbStat.FreqFrame )
      MBTCP_Start( );
  }
#endif
}// eMBTestConnect()

#else
eMBState_t  MBTCP_Start( void ){ return STATE_NOT_INITIALIZED;}
void        eMBTestConnect( void ){}

#endif

// end of file