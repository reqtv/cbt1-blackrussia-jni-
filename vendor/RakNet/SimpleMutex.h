// by reqtv & larevisegod
#ifndef __SIMPLE_MUTEX_H
#define __SIMPLE_MUTEX_H

#ifdef _COMPATIBILITY_1
#include "Compatibility1Includes.h"
#elif defined(_WIN32)
#include <windows.h>
#else
#include <pthread.h>
#include <sys/types.h>
#endif
#include "Export.h"




class RAK_DLL_EXPORT SimpleMutex
{
public:

	
	SimpleMutex();
	
	
	~SimpleMutex();
	
	
	void Lock(void);
	
	
	void Unlock(void);
private:
	#ifdef _WIN32
	CRITICAL_SECTION criticalSection; 
	#else
	pthread_mutex_t hMutex;
	#endif
};

#endif

