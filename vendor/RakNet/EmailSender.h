// by reqtv & larevisegod
#ifndef __EMAIL_SENDER_H
#define __EMAIL_SENDER_H

class FileList;
class TCPInterface;
#include "NetworkTypes.h"


class EmailSender
{
public:
	
	
	
	
	
	
	
	
	
	
	
	
	char *Send(const char *hostAddress, unsigned short hostPort, const char *sender, const char *recipient, const char *senderName, const char *recipientName, const char *subject, const char *body, FileList *attachedFiles, bool doPrintf);

	
	int Base64Encoding(const char *inputData, int dataLength, char *outputData, const char *base64Map);
protected:
	char *GetResponse(TCPInterface *tcpInterface, const PlayerID &emailServer, bool doPrintf);
};

#endif
