// by reqtv & larevisegod
#ifndef __GET_TIME_H
#define __GET_TIME_H

#include "Export.h"
#include "NetworkTypes.h" 



namespace RakNet
{
	
	RakNetTime RAK_DLL_EXPORT GetTime( void );
	RakNetTimeNS RAK_DLL_EXPORT GetTimeNS( void );
}

#endif
