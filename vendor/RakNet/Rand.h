// by reqtv & larevisegod
#ifndef __RAND_H
#define __RAND_H 

#include "Export.h"

 
 
extern void RAK_DLL_EXPORT seedMT( unsigned int seed );


extern unsigned int RAK_DLL_EXPORT reloadMT( void );



extern unsigned int RAK_DLL_EXPORT randomMT( void );



extern float RAK_DLL_EXPORT frandomMT( void );

#endif
