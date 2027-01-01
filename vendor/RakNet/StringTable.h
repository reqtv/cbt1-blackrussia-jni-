// by reqtv & larevisegod
#ifndef __STRING_TABLE_H
#define __STRING_TABLE_H

#include "DS_OrderedList.h"
#include "Export.h"


namespace RakNet
{
	class BitStream;
};


typedef unsigned char StringTableType;


struct StrAndBool
{
	char *str;
	bool b;
};
int RAK_DLL_EXPORT StrAndBoolComp( char *const &key, const StrAndBool &data );







class RAK_DLL_EXPORT StringTable
{
public:

	
	~StringTable();

	
	
	
	static StringTable* Instance(void);

	
	
	
	void AddString(const char *str, bool copyString);

	
	
	
	
	
	void EncodeString( const char *input, int maxCharsToWrite, RakNet::BitStream *output );

	
	
	
	
	
	bool DecodeString( char *output, int maxCharsToWrite, RakNet::BitStream *input );

	
	static void AddReference(void);

	
	static void RemoveReference(void);

protected:
	
	
	void LogStringNotFound(const char *strName);

	
	StringTable();

	
	static StringTable *instance;
	static int referenceCount;

	DataStructures::OrderedList<char *, StrAndBool, StrAndBoolComp> orderedStringList;
};



#define stringTable StringTable::Instance()

#endif
