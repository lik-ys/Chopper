/*********************************************************************************************
*
* Copyright (C) 2006 Sharopin Yuri
*
* File              : Ethernet_cntrl_1.c
* Compiler          : IAR EWAAVR 3.10a
* Version           : 0.0
* Create file       : 24-10-2008
* Last modified     :
* Support mail      : yshar@iit.tusur.ru
*
* Target MCU        : Atmega64 @ 7.38 MHz
* Description       : ModBUS client, server (RTU, ASCII, TCP/IP)
*                   : Release based on free_ModBus project

* Hardware          : Eth_control_2.sch
*
********************************************************************************************/
#include  "stm32f3xx_hal.h"

#include  "MB_RegComm.h"
#include  "modbus.h"
#include  "mb_slave.h"
#include  "StateMashine.h"
#include  "Analog.h"
#include  "Regulator.h"
#include  "../Slope/SlopeCntrl.h"
/* ----------------------- Static variables - ModBus Data -------------------*/

/**
  * @brief  апдейт регистров чтения
  * @param
  * @retval
  */
void UpDateReadRg( eMBReg_t numRg )
{
  switch( numRg )    // 
  {
    case REG_R_PWM           : 
      // -- Записываем прочитанное из ячеек, далее сравниваем    
      SetMBRg( REG_R_PWM, GetMBRg(REG_W_SET_OUT_PWM) );
      break;
    case REG_R_FIRST_DAC           : 
      SetMBRg( REG_R_FIRST_DAC, GetMBRg(REG_W_FIRST_DAC ));
      break;
    case REG_R_LAST_DAC:
      SetMBRg( REG_R_LAST_DAC, GetMBRg(REG_W_LAST_DAC));
      break;
    case REG_R_CURR_1:
      {
        #if (0 == REG_DEBUG )
        fVal[eCurrent1] = 1000 * ConvADCtoFloat( GetAdc( eCurrent1 ), CURR_1);
        SetMBRg( REG_R_CURR_1, (uint16_t)(1*fVal[eCurrent1] )); 
        #endif 
      }
      break;
    case REG_R_CURR_2:
      {
        #if (0 == REG_DEBUG )
        fVal[eCurrent2] = 1000 * ConvADCtoFloat( GetAdc( eCurrent2 ), CURR_2);
        SetMBRg( REG_R_CURR_2, (uint16_t)(1*fVal[eCurrent2] ));   
        #endif
      }
      break;
    case REG_R_IN_VOLT:
      {
        #if (0 == REG_DEBUG )// comment for testing Reg.
        fVal[eVoltage ] = 1000 * ConvADCtoFloat( GetAdc( eVoltage ), VOLT);
        #endif
        SetMBRg( REG_R_IN_VOLT, (uint16_t)(1*fVal[eVoltage] ));
      }
      break;
    case REG_R_STATE_UNIT:
      SetMBRg( REG_R_STATE_UNIT,  mbRegStatus.reg);
      break;
    case REG_R_STATE_PROCESS:
      SetMBRg( REG_R_STATE_PROCESS,  mbRegStatusRocess.rg);
      break;    
      
    default:
      break; 
  } // switch(  )switch()
  
} // UpDateReadRg()

/*--------------[ Обработка регистров записи и управления ]-------------------*/
#define  SIZE_MBR_FIFO 128

/**
  * @brief  апдейт регистров записи
  * @param
  * @retval
  */
void UpDateWriteRg( eMBReg_t numRg )
{
  switch( numRg )
  {
    case REG_W_CONTROL        : 
      gCntrl.reg = (sMBcntrl_t)GetMBRg( REG_W_CONTROL );    
      if ( CNTRL_STOP == gCntrl.bit.bOnOffPwr )
      {        
        Pwm.time = GetMBRg( REG_W_TIME_CUR_SLOPE_F );        
        if ( Pwm.time == 0 ) 
        {
          Pwm.time = DEF_SLOPE_TIME;          
        }else;
        Pwm.slope = 0 - mbRegSet.Pwm; // спад до нуля
        if (0 != Pwm.slope ) 
          //SlopeStartPwm();
        ;else {  
        }
        StopPWM();
      };
      if ( CNTRL_START == gCntrl.bit.bOnOffPwr )
      { 
        Pwm.slope = mbRegSet.Pwm - DEF_PWM_START;  // TODO DEBUG
        Pwm.time = GetMBRg( REG_W_TIME_CUR_SLOPE_R );
        if ( 0 == Pwm.time ) Pwm.time = DEF_SLOPE_TIME;
        //mbRegSet.Pwm = DEF_PWM_START;
        mbRegSet.Pwm = GetMBRg( REG_W_SET_OUT_PWM );
        if (0 == ( pReg2->reg.bit.bEnDis | pReg1->reg.bit.bEnDis )) SetPhase( ( TIM_PERIOD_B/100 ) * mbRegSet.Pwm ); // запускаем разворот ШИМа        
        StartPWM( );    
        ///SlopeStartPwm();     
      };      
      break;
    case REG_W_CNTRL_PROCESS  : 
      gTechn.Process = (sMBprocess_t)GetMBRg( REG_W_CNTRL_PROCESS ); 
      gState.bit.bSetProcess = 1;
      //TODO if (P_CURR_MONITOR) {}  ///SlopeStartPwm(); 50 -> 95     
      break;
      
    case REG_W_PID_P:
      mbRegSet.P = GetMBRg( REG_W_PID_P );
      pReg1->pGain=pReg2->pGain=pReg->pGain = (float)(mbRegSet.P/PID_KOEFF_P);
      gState.bit.bUpdatePID_P = 1;
      break;
    case REG_W_PID_I:
      mbRegSet.I = GetMBRg( REG_W_PID_I );
      pReg1->iGain=pReg2->iGain=pReg->iGain = (float)(mbRegSet.I/PID_KOEFF_I);
      gState.bit.bUpdatePID_I = 1;
      break;
    case REG_W_PID_D:
      mbRegSet.D = GetMBRg( REG_W_PID_D );
      pReg1->dGain=pReg2->dGain=pReg->dGain = (float)(mbRegSet.D/PID_KOEFF_D);
      gState.bit.bUpdatePID_D = 1;
      break;
      
    case REG_W_SET_OUT_PWM:
      if ( 1 == gCntrl.bit.bOnOffPwr ){
        // фиксируем разницу
        Pwm.oldSet  = mbRegSet.Pwm;
        mbRegSet.Pwm = GetMBRg( REG_W_SET_OUT_PWM );
        Pwm.slope = mbRegSet.Pwm - Pwm.oldSet;
        if ( abs( Pwm.slope ) > 25 ) 
        {
          Pwm.time = GetMBRg( REG_W_TIME_CUR_SLOPE_R );
          if ( 0 == Pwm.time ) Pwm.time  = DEF_SLOPE_TIME;  
          //if (gTechn.Process!=P_TEST_SHORT_CURR) SlopeStartPwm();
        }
        else {
          Pwm.slope = 0;
        }         
        if (pReg->pwm_max > 0 ) if ( pReg->pwm_max < mbRegSet.Pwm)  mbRegSet.Pwm = pReg->pwm_max;
        if (pReg->pwm_min > 0 ) if ( pReg->pwm_min > mbRegSet.Pwm)  mbRegSet.Pwm = pReg->pwm_min;
      }
      gState.bit.bSetPwm1 = 1;
      gState.bit.bUpdateSet = 1;
      break;    

    case REG_W_SET_OUT_CURRENT: 
      mbRegSet.Current = (uint32_t)floor( ConvSetToCurrent((CURR_SET_COEFF/(float)NUMBERS_CELLS) * GetMBRg( REG_W_SET_OUT_CURRENT ) , CURR_1 )); // уставка тока 1/6 для одной ячейки от общего тока
      if (mbRegSet.Current)
      {
        UpDateCom( mbRegSet.Current ); 
        SetMode( eAuto ); 
      }
      gState.bit.bUpdateSet = 1;
      break;
    case REG_W_FIRST_DAC:
      mbRegSet.Slope1 = gDacLine.first = GetMBRg( REG_W_FIRST_DAC );
      if (gDacLine.first > DAC_MAX) gDacLine.first = DAC_MAX;
      gState.bit.bFirstChange = 1;
      break;
    case REG_W_LAST_DAC:
      mbRegSet.Slope2 = gDacLine.last = GetMBRg( REG_W_LAST_DAC );
      if (gDacLine.last > DAC_MAX)  gDacLine.last = DAC_MAX;
      gState.bit.bLastChange = 1;
      break;
      
    case REG_W_CURRENT0       : ProcessTable[ 0 ] = GetMBRg( REG_W_CURRENT0    ); break;
    case REG_W_CURRENT1       : ProcessTable[ 1 ] = GetMBRg( REG_W_CURRENT1    ); break;
    case REG_W_CURRENT2       : ProcessTable[ 2 ] = GetMBRg( REG_W_CURRENT2    ); break;
    case REG_W_CURRENT3       : ProcessTable[ 3 ] = GetMBRg( REG_W_CURRENT3    ); break;
    case REG_W_CURRENT4       : ProcessTable[ 4 ] = GetMBRg( REG_W_CURRENT4    ); break;
    case REG_W_CURRENT5       : ProcessTable[ 5 ] = GetMBRg( REG_W_CURRENT5    ); break;
    case REG_W_CURRENT6       : ProcessTable[ 6 ] = GetMBRg( REG_W_CURRENT6    ); break;
    case REG_W_CURRENT7       : ProcessTable[ 7 ] = GetMBRg( REG_W_CURRENT7    ); break;
    case REG_W_CURRENT8       : ProcessTable[ 8 ] = GetMBRg( REG_W_CURRENT8    ); break;
    case REG_W_CURRENT9       : ProcessTable[ 9 ] = GetMBRg( REG_W_CURRENT9    ); break;
    case REG_W_CURRENT10      : ProcessTable[ 10 ] = GetMBRg( REG_W_CURRENT10   ); break;
    case REG_W_CURRENT12      : ProcessTable[ 11 ] = GetMBRg( REG_W_CURRENT12   ); break;
    case REG_W_TIME0          : ProcessTable[ 12 ] = GetMBRg( REG_W_TIME0       ); break;
    case REG_W_TIME1          : ProcessTable[ 13 ] = GetMBRg( REG_W_TIME1       ); break;
    case REG_W_TIME2          : ProcessTable[ 14 ] = GetMBRg( REG_W_TIME2       ); break;
    case REG_W_TIME3          : ProcessTable[ 15 ] = GetMBRg( REG_W_TIME3       ); break;
    case REG_W_TIME4          : ProcessTable[ 16 ] = GetMBRg( REG_W_TIME4       ); break;
    case REG_W_TIME5          : ProcessTable[ 17 ] = GetMBRg( REG_W_TIME5       ); break;
    case REG_W_TIME6          : ProcessTable[ 18 ] = GetMBRg( REG_W_TIME6       ); break;
    case REG_W_TIME7          : ProcessTable[ 19 ] = GetMBRg( REG_W_TIME7       ); break;
    case REG_W_TIME8          : ProcessTable[ 20 ] = GetMBRg( REG_W_TIME8       ); break;
    case REG_W_TIME9          : ProcessTable[ 21 ] = GetMBRg( REG_W_TIME9       ); break;
    case REG_W_TIME10         : ProcessTable[ 22 ] = GetMBRg( REG_W_TIME10      ); break;
    case REG_W_TIME12         : ProcessTable[ 23 ] = GetMBRg( REG_W_TIME12      ); break;
    
    default:;
  }
 
} // UpDateWriteRg( void )

// Индикация начала обработки входящего пакета
void eMBStateRxStart(void)
{
  //LED_ON();
}
// Индикация завершения обработки входящего пакета
void eMBStateTxFinish(void)
{
  //LED_OFF();
}

/* ----------------------- Define CallBack functions  -----------------------*/

eMBErrorCode
eMBRegInputCB( UCHAR * pucRegBuffer, USHORT usAddress, USHORT usNRegs )
{
    eMBErrorCode    eStatus = MB_ENOERR;
    int             iRegIndex;

    if( ( usAddress >= REG_INPUT_START )
        && ( usAddress + usNRegs <= REG_INPUT_START + REG_INPUT_NREGS ) )
    {
        iRegIndex = ( int )( usAddress - usRegInputStart );
        while( usNRegs > 0 )
        {
            *pucRegBuffer++ =
                ( unsigned char )( usRegInputBuf[iRegIndex] >> 8 );
            *pucRegBuffer++ =
                ( unsigned char )( usRegInputBuf[iRegIndex] & 0xFF );
            iRegIndex++;
            usNRegs--;
        }
    }
    else
    {
        eStatus = MB_ENOREG;
    }

    return eStatus;
} // eMBRegInputCB()

eMBErrorCode
eMBRegDiscreteCB( UCHAR * pucRegBuffer, USHORT usAddress, USHORT usNDiscrete )
{
  // TODO - пока не поддерживается
    return MB_ENOREG;
} // eMBRegDiscreteCB ()

eMBErrorCode
eMBRegCoilsCB( UCHAR * pucRegBuffer, USHORT usAddress, USHORT usNCoils,
               eMBRegisterMode eMode )
{
    eMBErrorCode    eStatus = MB_ENOERR;
    short           iNCoils = ( short )usNCoils;
    unsigned short  usBitOffset;

    /* Check if we have registers mapped at this block. */
    if( ( usAddress >= REG_COILS_START ) &&
        ( usAddress + usNCoils <= REG_COILS_START + REG_COILS_SIZE ) )
    {
        usBitOffset = ( unsigned short )( usAddress - REG_COILS_START );
        switch ( eMode )
        {
                /* Read current values and pass to protocol stack. */
            case MB_REG_READ:
                while( iNCoils > 0 )
                {
                    *pucRegBuffer++ =
                        xMBUtilGetBits( ucRegCoilsBuf, usBitOffset,
                                        ( unsigned char )( iNCoils >
                                                           8 ? 8 :
                                                           iNCoils ) );
                    iNCoils -= 8;
                    usBitOffset += 8;
                }
                break;

                /* Update current register values. */
            case MB_REG_WRITE:
                while( iNCoils > 0 )
                {
                    xMBUtilSetBits( ucRegCoilsBuf, usBitOffset,
                                    ( unsigned char )( iNCoils > 8 ? 8 : iNCoils ),
                                    *pucRegBuffer++ );
                    iNCoils -= 8;
                }
                break;
        }
    }
    else
    {
        eStatus = MB_ENOREG;
    }
    return eStatus;
} // eMBRegCoilsCB ()

///////////////////////////////////////////////////////////////////////////////
// Callback функции библиотеки Modbus RTU
// Обработчик записи / чтения информации регистров обмена

eMBErrorCode
eMBRegHoldingCB( uint8_t * pucRegBuffer, uint16_t usAddress, uint16_t usNRegs, eMBRegisterMode eMode )
{
  eMBErrorCode eStatus = MB_ENOERR;
  short iRegIndex;
  // Проверка на попадание в диапазон регистров MB
  if( ( usAddress >= REG_HOLDING_START ) &&
    ( usAddress + usNRegs <= REG_HOLDING_START + REG_HOLDING_NREGS ) )
  {
    iRegIndex = ( short )( usAddress - usRegHoldingStart );
    switch ( eMode )
    {
    case MB_REG_READ:                // Чтение Регистров

      while( usNRegs > 0 )
      {
        UpDateReadRg( (eMBReg_t)iRegIndex );  //

        *pucRegBuffer++ = ( unsigned char ) ( usRegHoldingBuf[iRegIndex] >> 8 );
        *pucRegBuffer++ = ( unsigned char ) ( usRegHoldingBuf[iRegIndex] & 0xFF );
        usNRegs--;
        iRegIndex++;
      }
      break;

    case MB_REG_WRITE:                // Запись Регистров
      {
        uint16_t mbData;
        while( usNRegs > 0 )
        {
          mbData   = *pucRegBuffer++ << 8;
          mbData  |= *pucRegBuffer++;

          //mbData   = TestInputValue( (eMBReg_t)iRegIndex, mbData );

          usRegHoldingBuf[iRegIndex] = mbData;
          UpDateWriteRg( (eMBReg_t)iRegIndex );   // передать новые данные если они не принадлежат данному МК

          usNRegs--;

          // MB_DEBUG(" REG_W_REGULATOR_SET %i = %i \t", iRegIndex, usRegHoldingBuf[iRegIndex]);

          iRegIndex++;
          // StData |= (1<<NEW_DATA);  // пришли новые данные
        }// while()

      } // case MB_REG_WRITE
    }// if в дипазоне
  } else eStatus = MB_ENOREG;
  return eStatus;
} // eMBRegHoldingCB()

///////////////////////////////////////////////////////////////////////////////
// end of files modbus.c
