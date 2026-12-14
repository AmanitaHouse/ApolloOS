#ifndef HOST_PREFIX_H
#define HOST_PREFIX_H

#include <stddef.h>

typedef unsigned long ULONG;
typedef long LONG;
typedef unsigned long IPTR;
typedef long SIPTR;
typedef void *APTR;
typedef long BPTR;
typedef int BOOL;
typedef char *STRPTR;
typedef const char *CONST_STRPTR;
typedef char TEXT;

#define TRUE 1
#define FALSE 0
#define DOSTRUE (-1)
#define DOSFALSE 0
#define RETURN_OK 0
#define RETURN_FAIL 20
#define ERROR_NO_FREE_STORE 103
#define ERROR_OBJECT_WRONG_TYPE 212
#define ERROR_DISK_WRITE_PROTECTED 222
#define ERROR_INVALID_COMPONENT_NAME 210
#define ERROR_TOO_MANY_ARGS 118
#define DLT_DEVICE 0
#define DLT_VOLUME 2
#define DOS_RDARGS 1
#define ACTION_WRITE_PROTECT 1023
#define DEBUG 0
#define D(x)

struct MsgPort { int unused; };
struct DosList { LONG dol_Type; };
struct DevProc {
    struct MsgPort *dvp_Port;
    struct DosList *dvp_DevNode;
};
struct RDArgs { STRPTR RDA_ExtHelp; };

struct RDArgs *AllocDosObject(unsigned long type, void *tags);
void FreeDosObject(unsigned long type, void *object);
struct RDArgs *ReadArgs(const char *templ, IPTR *args, struct RDArgs *rdargs);
void FreeArgs(struct RDArgs *rdargs);
struct DevProc *GetDeviceProc(char *name, struct DevProc *prev);
void FreeDeviceProc(struct DevProc *proc);
LONG DoPkt(struct MsgPort *port, LONG action, LONG arg1, LONG arg2, LONG arg3, LONG arg4, LONG arg5);
void PrintFault(LONG code, const char *header);
void SetIoErr(LONG code);
LONG IoErr(void);

#endif
