#ifndef HOST_PREFIX_H
#define HOST_PREFIX_H

#include <stddef.h>

typedef unsigned long ULONG;
typedef long LONG;
typedef unsigned long IPTR;
typedef void *APTR;
typedef char *STRPTR;
typedef struct Library *BPTR;

#define ADATE "1.1.2011"
#define DEBUG 0
#define D(x)
#define RETURN_OK 0
#define RETURN_FAIL 20
#define DOS_RDARGS 1
#define ERROR_REQUIRED_ARG_MISSING 116
#define ERROR_INVALID_RESIDENT_LIBRARY 122
#define ERROR_NO_FREE_STORE 103
#define UNIT_VBLANK 1
#define TR_SETSYSTIME 11
#define IOF_QUICK 1
#define LOCF_GMT_CLOCK 1

struct Node { char *ln_Name; };
struct Library { struct Node lib_Node; };
struct Device { struct Library dev_Library; };
struct MsgPort { int unused; };
struct timeval { ULONG tv_secs; ULONG tv_micro; };
struct IORequest {
    struct Device *io_Device;
    unsigned char io_Command;
    unsigned char io_Flags;
    char io_Error;
};
struct timerequest {
    struct IORequest tr_node;
    struct timeval tr_time;
};
struct Locale { ULONG loc_Flags; LONG loc_GMTOffset; };
struct Process { APTR pr_WindowPtr; };
struct RDArgs { STRPTR RDA_ExtHelp; };

struct RDArgs *AllocDosObject(unsigned long type, void *tags);
void FreeDosObject(unsigned long type, void *object);
struct RDArgs *ReadArgs(const char *templ, IPTR *args, struct RDArgs *rdargs);
void FreeArgs(struct RDArgs *rdargs);
struct Library *OpenResource(const char *name);
struct MsgPort *CreateMsgPort(void);
void DeleteMsgPort(struct MsgPort *port);
struct IORequest *CreateIORequest(struct MsgPort *port, unsigned long size);
void DeleteIORequest(struct IORequest *req);
int OpenDevice(const char *name, unsigned long unit, struct IORequest *req, unsigned long flags);
void CloseDevice(struct IORequest *req);
struct Process *FindTask(const char *name);
struct Locale *OpenLocale(const char *name);
void CloseLocale(struct Locale *loc);
ULONG ReadBattClock(void);
void WriteBattClock(ULONG secs);
void ResetBattClock(void);
void DoIO(struct IORequest *req);
void GetSysTime(struct timeval *tv);
LONG FPuts(BPTR file, const char *s);
BPTR Output(void);
void PrintFault(LONG code, const char *header);
void SetIoErr(LONG code);
LONG IoErr(void);

#endif
