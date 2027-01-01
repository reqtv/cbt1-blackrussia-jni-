// by reqtv & larevisegod
#ifndef __RPC_NODE
#define __RPC_NODE

#include "NetworkTypes.h"
#include "Export.h"

class RakPeerInterface;










struct RAK_DLL_EXPORT RPCNode
{
 
 	
	int uniqueIdentifier;
	
 
	union
	{
		void ( *staticFunctionPointer ) ( RPCParameters *rpcParms );
		#if (defined(__GNUC__)  || defined(__GCCXML__))
  		void (*memberFunctionPointer)(void* _this, RPCParameters *rpcParms);
		#else
		void (__cdecl *memberFunctionPointer)(void* _this, RPCParameters *rpcParms);
		#endif

		void *functionPointer;
	};
	
	
	bool isPointerToMember;
};

#endif

