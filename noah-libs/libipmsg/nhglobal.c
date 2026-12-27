/* nhglobal.c: constants and lists that all files use. */
#include "nhipmsg.h"

char *net_device[3] = { "spiwlan0", "rausb0", "eth0" };     /* the best one first */

const int NETNUM = 3;
const int g_headCount = 5;
const char g_msgHead[6] = "nhcom";

NH_U32 g_allHosts = 0;
NH_U32 g_PackNoID = 0;
char g_localcodeset[20] = { 0 };
int g_sendfilecount = 0;
int g_recvfilecount = 0;
MsgNode *g_pRecMsgList = NULL;
MsgNode *g_pSndMsgList = NULL;
MsgNode *g_pRecProcMsgList = NULL;
MsgNode *g_pSndProMsgList = NULL;
GsNode *g_pRecFileList = NULL;
GsNode *g_pSndFileList = NULL;
SubPacket *g_pSubPacketList = NULL;
UserInfoFunc g_pUserInfo_Fuc = NULL;
ReceiveMsgFunc g_pReceiveMsg_Fuc = NULL;
ReceiveFileFunc g_pReceiveFile_Fuc = NULL;
FileTransferFunc g_pFileTransfer_Fuc = NULL;
