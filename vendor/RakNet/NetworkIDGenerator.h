// by reqtv & larevisegod
#if !defined(__NETWORK_ID_GENERATOR)
#define      __NETWORK_ID_GENERATOR

#include "DS_BinarySearchTree.h"
#include "NetworkTypes.h"
#include "Export.h"

class NetworkIDGenerator;



struct RAK_DLL_EXPORT NetworkIDNode
{
	NetworkID networkID;
	NetworkIDGenerator *object;
	 NetworkIDNode();
	NetworkIDNode( NetworkID _networkID, NetworkIDGenerator *_object );
	bool operator==( const NetworkIDNode& right ) const;
	bool operator > ( const NetworkIDNode& right ) const;
	bool operator < ( const NetworkIDNode& right ) const;
};








class RAK_DLL_EXPORT NetworkIDGenerator
{
public:
	
	
	NetworkIDGenerator();

	
	virtual ~NetworkIDGenerator();
	
	
	
	
	virtual NetworkID GetNetworkID( void );
	
	
	
	virtual void SetNetworkID( NetworkID id );
	
	
	
	
	virtual void SetParent( void *_parent );
	
	
	
	virtual void* GetParent( void ) const;
	
	
	static DataStructures::AVLBalancedBinarySearchTree<NetworkIDNode> IDTree;
	
	
	
	
	
	
	static unsigned short GetStaticNetworkID( void );
	
	
	
	
	
	static void SetStaticNetworkID( unsigned short i );
	
	
	
	
	
	virtual bool IsNetworkIDAuthority(void) const=0;

	
	
	
	
	static void SetExternalPlayerID(PlayerID playerId);
	static PlayerID GetExternalPlayerID(void);

	
	
	
	virtual bool RequiresSetParent(void) const;
	
	
	static void* GET_BASE_OBJECT_FROM_ID( NetworkID x );
	
	
	static void* GET_OBJECT_FROM_ID( NetworkID x );

protected:
	
	
	NetworkID networkID;

	
	void *parent;
	
	
	void GenerateID(void);
	
	
	bool callGenerationCode; 
	
private:
	static PlayerID externalPlayerId;
	static unsigned short staticItemID;
};

#endif
