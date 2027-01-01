// by reqtv & larevisegod
#ifndef __STRING_COMPRESSOR_H
#define __STRING_COMPRESSOR_H

#include "Export.h"
#include "DS_Map.h"


namespace RakNet
{
	class BitStream;
};

class HuffmanEncodingTree;





class RAK_DLL_EXPORT StringCompressor
{
public:
	
	
	~StringCompressor();
	
	
	
	
	static StringCompressor* Instance(void);

	
	
	
	
	
	void GenerateTreeFromStrings( unsigned char *input, unsigned inputLength, int languageID );
	
 	
	
	
	
	
	void EncodeString( const char *input, int maxCharsToWrite, RakNet::BitStream *output, int languageID=0 );
	
	
	
	
	
	
	bool DecodeString( char *output, int maxCharsToWrite, RakNet::BitStream *input, int languageID=0 );

	
	static void AddReference(void);
	
	
	static void RemoveReference(void);
	
private:
	
	
	StringCompressor();
	
	
	static StringCompressor *instance;
	
	
	DataStructures::Map<int, HuffmanEncodingTree *> huffmanEncodingTrees;
	
	static int referenceCount;
};



#define stringCompressor StringCompressor::Instance()

#endif
