// by reqtv & larevisegod
/**
 * Original file by the_viking, fixed by Rômulo Fernandes
 * Should emulate windows finddata structure
 */

#ifndef GCC_FINDFIRST_H
#define GCC_FINDFIRST_H

#if (defined(__GNUC__)  || defined(__GCCXML__)) && !defined(__WIN32)

#include <sys/types.h>
#include <dirent.h>
#include <string.h>
#include <stdio.h>
#include <fnmatch.h>

#define _A_NORMAL 		0x00 		
#define _A_RDONLY 		0x01 		
#define _A_HIDDEN 		0x02 		
#define _A_SYSTEM 		0x04 		
#define _A_VOLID 			0x08 		
#define _A_SUBDIR 		0x10 		
#define _A_ARCH 			0x20 		
#define FA_NORMAL 		0x00 		
#define FA_RDONLY 		0x01 		
#define FA_HIDDEN 		0x02 		
#define FA_SYSTEM 		0x04 		
#define FA_LABEL 			0x08 		
#define FA_DIREC 			0x10 		
#define FA_ARCH 			0x20 		

typedef struct _finddata_t
{
	char            name[260];
	int            attrib;
	unsigned long   size;
} _finddata;

/** Hold information about the current search
*/
typedef struct _findinfo_t
{
	DIR*	openedDir;
	char	filter[260];
} _findinfo;

long _findfirst(const char *name, _finddata_t *f);
int _findnext(long h, _finddata_t *f);
int _findclose(long h);

#endif
#endif
