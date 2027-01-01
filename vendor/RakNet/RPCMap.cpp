// by reqtv & larevisegod
#include "RPCMap.h"
#include <string.h>
#include <stdio.h>

RPCMap::RPCMap()
{
}
RPCMap::~RPCMap()
{
	Clear();
}
void RPCMap::Clear(void)
{
	unsigned i;
	RPCNode *node;
	for (i=0; i < rpcSet.Size(); i++)
	{
		node=rpcSet[i];
		if (node)
		{
			delete node;
		}
	}
	rpcSet.Clear();
}
RPCNode *RPCMap::GetNodeFromIndex(RPCIndex index)
{
	if ((unsigned)index < rpcSet.Size())
		return rpcSet[(unsigned)index];
	return 0;
}
RPCNode *RPCMap::GetNodeFromFunctionName(int *uniqueIdentifier)
{
	unsigned index;
	index=(unsigned)GetIndexFromFunctionName(uniqueIdentifier);
	if ((RPCIndex)index!=UNDEFINED_RPC_INDEX)
		return rpcSet[index];
	return 0;
}
RPCIndex RPCMap::GetIndexFromFunctionName(int *uniqueIdentifier)
{
	
		
	unsigned index;
	for (index=0; index < rpcSet.Size(); index++)
		if (rpcSet[index] && (int *)rpcSet[index]->uniqueIdentifier == uniqueIdentifier)
			return (RPCIndex) index;
	return UNDEFINED_RPC_INDEX;
}


void RPCMap::AddIdentifierWithFunction(int *uniqueIdentifier, void *functionPointer, bool isPointerToMember)
{
#ifdef _DEBUG
	assert(rpcSet.Size()+1 < MAX_RPC_MAP_SIZE); 
	assert(uniqueIdentifier && uniqueIdentifier[0]);
	assert(functionPointer);
#endif

	unsigned index, existingNodeIndex;
	RPCNode *node;

	existingNodeIndex=GetIndexFromFunctionName(uniqueIdentifier);
	if ((RPCIndex)existingNodeIndex!=UNDEFINED_RPC_INDEX) 
	{
		
		
#ifdef _DEBUG

#endif
		return;
	}

	node = new RPCNode;
	node->uniqueIdentifier = *uniqueIdentifier;
	node->functionPointer=functionPointer;
	node->isPointerToMember=isPointerToMember;

	
	for (index=0; index < rpcSet.Size(); index++)
	{
		if (rpcSet[index]==0)
		{
			rpcSet.Replace(node, 0, index);
			return;
		}
	}

	rpcSet.Insert(node); 

}
void RPCMap::AddIdentifierAtIndex(RPCIndex insertionIndex)
{
#ifdef _DEBUG
	assert(uniqueIdentifier && uniqueIdentifier[0]);
#endif

	unsigned existingNodeIndex;
	RPCNode *node, *oldNode;

	existingNodeIndex=GetIndexFromFunctionName((int *)insertionIndex);

	if (existingNodeIndex==insertionIndex)
		return; 

	if ((RPCIndex)existingNodeIndex!=UNDEFINED_RPC_INDEX)
	{
		
		oldNode=rpcSet[existingNodeIndex];
		rpcSet[existingNodeIndex]=0;
		delete oldNode;
	}

	node = new RPCNode;
	node->uniqueIdentifier = insertionIndex;
	node->functionPointer=0;

	
	if (insertionIndex < rpcSet.Size())
	{
		
		oldNode=rpcSet[insertionIndex];
		if (oldNode)
		{
			delete oldNode;
		}
		rpcSet[insertionIndex]=node;
	}
	else
	{
		
		rpcSet.Replace(node, 0, insertionIndex);
	}
}

void RPCMap::RemoveNode(int *uniqueIdentifier)
{
	unsigned index;
	index=GetIndexFromFunctionName(uniqueIdentifier);
    #ifdef _DEBUG
	assert(index!=UNDEFINED_RPC_INDEX); 
	#endif
	RPCNode *node;
	node = rpcSet[index];
	delete node;
	rpcSet[index]=0;
}

