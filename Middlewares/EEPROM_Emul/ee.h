#ifndef __EEPROM_H
#define __EEPROM_H

/*
  Author:     Nima Askari
  WebSite:    http://www.github.com/NimaLTD
  Instagram:  http://instagram.com/github.NimaLTD
  Youtube:    https://www.youtube.com/channel/UCUhY7qY1klJm1d2kulr9ckw
  
  Version:    2.0.3

  (2.0.3)
  Add F411.
  
  (2.0.2)
  Add L4.  
  
  (2.0.1)
  Change function name to ee_commit().
  
  Reversion History:
  (2.0.0)
  Rewrite again.

*/

#ifdef __cplusplus
 extern "C" {
#endif

#include <stdbool.h>
#include "eeConfig.h"   
#include "main.h"

//################################################################################################################
bool      ee_init(void);
bool      ee_format(bool keepRamData);
bool      ee_read(uint32_t startVirtualAddress, uint32_t len, uint8_t* data);
bool      ee_write(uint32_t startVirtualAddress, uint32_t len, uint8_t* data);
bool      ee_writeToRam(uint32_t startVirtualAddress, uint32_t len, uint8_t* data); //  only use when _EE_USE_RAM_BYTE is enabled
bool      ee_commit(void);  //  only use when _EE_USE_RAM_BYTE is enabled
uint32_t  ee_maxVirtualAddress(void);

#define     EEPROM_START_ADDRESS    _EE_ADDR_INUSE

#define     INIT_ADDR_CFG        EEPROM_START_ADDRESS 

#define     INIT_VIRT_ADDR_CFG   0x0      //

// Адреса в памяти EEPROM
typedef enum _EEPROM_ADDRESS
{
  EEA_START = INIT_VIRT_ADDR_CFG ,
  EEA_CONFIG = EEA_START   ,
  EEA_PID_P ,
  EEA_PID_I ,
  EEA_PID_D ,  
  EEA_PID1_P ,
  EEA_PID1_I ,
  EEA_PID1_D ,
  EEA_PID2_P ,
  EEA_PID2_I ,
  EEA_PID2_D ,
 
  EEA_LAST     
} EEpromMap_t;
//################################################################################################################

extern uint32_t EE_LastAddr;
extern uint32_t EE_CurrentAddr;

#ifdef __cplusplus
}
#endif

#endif
