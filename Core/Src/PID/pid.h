
#ifndef __PID_H_
#define __PID_H_

typedef struct _CONFIG
{
  /// коэффициенты ПИД- регулятора:
  uint16_t pid_P;
  uint16_t pid_I;
  uint16_t pid_D;

} ConfigReg_t;     // длина структуры 18 * Sizeof(uint16_t)

typedef struct _SPID
{
  float      dState;      	      // Last position input
  float      iState;      	      // Integrator state
  float      const iMin, iMax;    // Maximum and minimum allowable integrator state
  float      outMin,outMax;

  float      pGain,               // proportional gain
             iGain,               // integral gain
             dGain,               // derivative gain
             cProp;               // коэффициент пропорциональности в обход всего звена ПИД

  int32_t    Err;                 // Ошибкка
  uint32_t   min_Err;
  int32_t    relErr;              // relative Error
  int32_t    preErr;
  uint32_t   Pos;                 // Posision - текущие измерение
  volatile   uint32_t   Com;                 // команда, уставка  // 0 - 4095
  uint32_t   preCom;              // предыдущая команда
  int32_t    dCom;                // (preCom - Com)

  uint32_t   start_pwm;
  uint32_t   pwm; ///
  uint32_t   pwm_max; ///
  uint32_t   pwm_min;                
//  uint32_t   initPos;             // начальная позиция  (измерение, записывается в момент получения очередной команды)
  float      step;                // Шаг интерполяции 
  float      fCom;
  union REG_REGUL{
    uint16_t word;
    struct BITS {
      uint16_t   bEnDis      : 1;     // 1 - регулятор разрешен, 0 - запрещен
      uint16_t   bIdSaturation : 1;   // 1 - Насыщение при использовании регулировочной хар-ки
      uint16_t   bSaturation : 1;     // 1 - Достигнуто насыщение регулятора, его работа не изменяет контролируемую величину
      uint16_t   bSaturOut   : 1;     // 1 - Насыщение сигнала выходного воздействия
      uint16_t   bSaturIntegral : 1;  // 1 - Насыщения интегральной составляющей

      uint16_t   bUpdateCom: 1;     // 1 - Изменение уставки с ВУ. Установка в UpdateComVen() сброс в IsRegStable();

      uint16_t   bSetReached : 1;     // 1 - Уставка достигнута
      uint16_t   bSetTimeOut : 1;     // 1 - Время вышло - Уставка не достигнута
    }bit;
  }reg;
} SPid_t;

extern    SPid_t*       pPID;
extern    ConfigReg_t CoefPID;

float CalcPID( SPid_t * pid );
float Calc_iState( SPid_t * pid, float out );

#endif