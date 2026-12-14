#ifndef HOST_PREFIX_H
#define HOST_PREFIX_H

#include <stddef.h>
#include <string.h>

typedef unsigned long ULONG;
typedef long LONG;
typedef unsigned short UWORD;
typedef short WORD;
typedef unsigned char UBYTE;
typedef unsigned long long UQUAD;
typedef unsigned long IPTR;
typedef void *APTR;
typedef void *BPTR;
typedef char *STRPTR;
typedef char TEXT;
typedef char BYTE;
typedef int BOOL;

#define TRUE 1
#define FALSE 0
#define NULL ((void *)0)
#define BNULL NULL
#define BADDR(x) ((APTR)(x))
#define RETURN_OK 0
#define RETURN_FAIL 20
#define MEMF_PUBLIC 0
#define MEMF_CLEAR 0
#define MODE_OLDFILE 1005
#define LDF_READ 1
#define LDF_DEVICES 2
#define ERROR_UNKNOWN 100
#define ERROR_OBJECT_WRONG_TYPE 212
#define ERROR_OBJECT_NOT_FOUND 205
#define ERROR_NO_FREE_STORE 103
#define ERROR_NOT_A_DOS_DISK 213
#define ERROR_INVALID_COMPONENT_NAME 210
#define CMD_READ 2
#define CMD_WRITE 3
#define TD_MOTOR 9
#define NSCMD_DEVICEQUERY 4000
#define NSCMD_TD_READ64 4001
#define NSCMD_TD_WRITE64 4002
#define NSDEVTYPE_TRACKDISK 5
#define IOERR_NOCMD 1
#define OFFSET_BEGINNING -1
#define OFFSET_CURRENT 0
#define OFFSET_END 1
#define AROS_BSTR_ADDR(s) (((char *)(s)) + 1)
#define AROS_BE2LONG(x) ((ULONG)(x))
#define D(x)

struct MsgPort { int unused; };
struct IORequest {
    UWORD io_Command;
    ULONG io_Length;
    APTR io_Data;
    ULONG io_Offset;
    ULONG io_Actual;
    BYTE io_Error;
};
struct IOExtTD { struct IORequest iotd_Req; };
struct NSDeviceQueryResult {
    ULONG SizeAvailable;
    UWORD DevQueryFormat;
    UWORD DeviceType;
    UWORD *SupportedCommands;
};
struct FileInfoBlock { LONG fib_Size; LONG fib_DiskKey; };
struct FileSysStartupMsg {
    BPTR fssm_Device;
    LONG fssm_Unit;
    ULONG fssm_Flags;
    BPTR fssm_Environ;
};
struct DosEnvec {
    ULONG de_SizeBlock;
    ULONG de_SecOrg;
    ULONG de_Surfaces;
    ULONG de_SectorsPerBlock;
    ULONG de_BlocksPerTrack;
    ULONG de_Reserved;
    ULONG de_LowCyl;
    ULONG de_HighCyl;
};
struct DeviceNode { BPTR dn_Startup; };
struct DosList { int unused; };
struct RDArgs { int unused; };

struct DosList *LockDosList(ULONG flags);
void UnLockDosList(ULONG flags);
struct DosList *FindDosEntry(struct DosList *dl, const char *name, ULONG flags);
LONG IsFileSystem(const char *name);
void *AllocVec(unsigned long size, unsigned long flags);
void CopyMem(const void *src, void *dst, unsigned long len);
void FreeVec(void *block);
struct MsgPort *CreateMsgPort(void);
void DeleteMsgPort(struct MsgPort *port);
void *CreateIORequest(struct MsgPort *port, unsigned long size);
void DeleteIORequest(void *req);
LONG OpenDevice(const char *name, LONG unit, struct IORequest *req, ULONG flags);
void CloseDevice(struct IORequest *req);
LONG DoIO(struct IORequest *req);
void Printf(const char *fmt, ...);
void PrintFault(LONG code, const char *header);
struct RDArgs *ReadArgs(const char *templ, IPTR *args, struct RDArgs *rd);
void FreeArgs(struct RDArgs *rd);
LONG IoErr(void);
BPTR Open(const char *name, LONG mode);
void Close(BPTR fh);
LONG ExamineFH(BPTR fh, struct FileInfoBlock *fib);
LONG Read(BPTR fh, void *buf, LONG len);
LONG Write(BPTR fh, const void *buf, LONG len);
LONG Seek(BPTR fh, LONG pos, LONG mode);

#endif
