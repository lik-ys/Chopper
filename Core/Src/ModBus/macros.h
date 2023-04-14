// -------------------- macros.h ----------------------

#define _setL(port,bit) port&=~(1<<bit)
#define _setH(port,bit) port|=(1<<bit)

#define _bitL(port,bit) (!(port&(1<<bit)))
#define _bitH(port,bit) (port&(1<<bit))

#define _m_setL(port,mask) port&=~(mask)
#define _m_setH(port,mask) port|=(mask)

#define _m_bitL(port,mask) (!(port&(mask)))
#define _m_bitH(port,mask) (port&(mask))

//------------------------------------------------
