// by reqtv & larevisegod
#ifndef __AUTOPATCHER_REPOSITORY_INTERFACE_H
#define __AUTOPATCHER_REPOSITORY_INTERFACE_H

class FileList;
namespace RakNet
{
	class BitStream;
}


class AutopatcherRepositoryInterface
{
public:
	
	
	
	
	
	
	
	virtual bool GetChangelistSinceDate(const char *applicationName, FileList *addedFiles, FileList *deletedFiles, const char *sinceDate, char currentDate[64])=0;

	
	
	
	
	
	virtual bool GetPatches(const char *applicationName, FileList *input, FileList *patchList)=0;

	
	virtual char *GetLastError(void) const=0;
};

#endif
