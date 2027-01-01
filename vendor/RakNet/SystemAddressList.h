// by reqtv & larevisegod
#ifndef __SYSTEM_ID_LIST_H
#define __SYSTEM_ID_LIST_H

#include "NetworkTypes.h"
#include "DS_OrderedList.h"

class SystemAddressList
{
public:
	SystemAddressList();
	SystemAddressList(PlayerID system);
	void AddSystem(PlayerID system);
	void RandomizeOrder(void);
	void Serialize(RakNet::BitStream *out);
	bool Deserialize(RakNet::BitStream *in);
	bool Save(const char *filename);
	bool Load(const char *filename);
	void RemoveSystem(PlayerID system);
	unsigned Size(void) const;
	PlayerID& operator[] ( const unsigned int position ) const;
	void Clear(void);

	DataStructures::List<PlayerID> * GetList(void);

protected:
	DataStructures::List<PlayerID> systemList;
};

#endif
