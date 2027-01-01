// by reqtv & larevisegod
 
#ifndef __HUFFMAN_ENCODING_TREE_FACTORY
#define __HUFFMAN_ENCODING_TREE_FACTORY

class HuffmanEncodingTree;




class HuffmanEncodingTreeFactory
{
public:
	
	HuffmanEncodingTreeFactory();
	
	
	void Reset( void );
	
	
	
	
	void AddToFrequencyTable( unsigned char *array, int size );
	
	
	
	
	void GetFrequencyTable( unsigned int _frequency[ 256 ] );
	
	
	
	unsigned int * GetFrequencyTable( void );
	
	
	
	
	HuffmanEncodingTree * GenerateTree( void );
	
private:

	
	unsigned int frequency[ 256 ];
};

#endif
