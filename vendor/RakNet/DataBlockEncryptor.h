// by reqtv & larevisegod
#ifndef __DATA_BLOCK_ENCRYPTOR_H
#define __DATA_BLOCK_ENCRYPTOR_H

#include "rijndael.h"


class DataBlockEncryptor
{

public:
	
	
	DataBlockEncryptor();
	
	
	~DataBlockEncryptor();
	
	
	bool IsKeySet( void ) const;
	
	
	
	void SetKey( const unsigned char key[ 16 ] );
	
	
	void UnsetKey( void );
	
	
	
	
	
	
	
	void Encrypt( unsigned char *input, int inputLength, unsigned char *output, int *outputLength );
	
	
	
	
	
	
	
	
	bool Decrypt( unsigned char *input, int inputLength, unsigned char *output, int *outputLength );
	
protected:
	
 	keyInstance keyEncrypt;
	keyInstance keyDecrypt;
	cipherInstance cipherInst;
	bool keySet;
};

#endif
