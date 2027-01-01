// by reqtv & larevisegod
#ifndef __RPC_MAP
#define __RPC_MAP

#include "RPCNode.h"
#include "DS_List.h"
#include "NetworkTypes.h"
#include "Export.h"




struct RAK_DLL_EXPORT RPCMap
{
public:
	RPCMap();
	~RPCMap();
	void Clear(void);
    RPCNode *GetNodeFromIndex(RPCIndex index);
	RPCNode *GetNodeFromFunctionName(int *uniqueIdentifier);
	RPCIndex GetIndexFromFunctionName(int *uniqueIdentifier);
	void AddIdentifierWithFunction(int *uniqueIdentifier, void *functionPointer, bool isPointerToMember);
	void AddIdentifierAtIndex(RPCIndex insertionIndex);
	void RemoveNode(int *uniqueIdentifier);
protected:
	DataStructures::List<RPCNode *> rpcSet;
};

#endif

