// by reqtv & larevisegod
#ifndef __HUFFMAN_ENCODING_TREE
#define __HUFFMAN_ENCODING_TREE

#include "DS_HuffmanEncodingTreeNode.h"
#include "BitStream.h"
#include "Export.h"
#include "DS_LinkedList.h" 


class RAK_DLL_EXPORT HuffmanEncodingTree
{

public:
	HuffmanEncodingTree();
	~HuffmanEncodingTree();
	
	
	
	
	
	void EncodeArray( unsigned char *input, unsigned sizeInBytes, RakNet::BitStream * output );
	
	
	unsigned DecodeArray( RakNet::BitStream * input, unsigned sizeInBits, unsigned maxCharsToWrite, unsigned char *output );
	void DecodeArray( unsigned char *input, unsigned sizeInBits, RakNet::BitStream * output );
	
	
	void GenerateFromFrequencyTable( unsigned int frequencyTable[ 256 ] );
	
	
	void FreeMemory( void );
	
private:
	
 
	
	HuffmanEncodingTreeNode *root;
	
 
	
	
	struct CharacterEncoding
	{
		unsigned char* encoding;
		unsigned short bitLength;
	};
	
	CharacterEncoding encodingTable[ 256 ];
	
	void InsertNodeIntoSortedList( HuffmanEncodingTreeNode * node, DataStructures::LinkedList<HuffmanEncodingTreeNode *> *huffmanEncodingTreeNodeList ) const;
};

#endif
