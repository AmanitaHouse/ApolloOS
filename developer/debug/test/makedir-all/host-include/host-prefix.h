#ifndef HOST_PREFIX_H
#define HOST_PREFIX_H

typedef unsigned long ULONG;
typedef long LONG;
typedef unsigned long IPTR;
typedef unsigned char UBYTE;
typedef void *APTR;
typedef void *BPTR;
typedef char *STRPTR;
typedef const char *CONST_STRPTR;
typedef char TEXT;
typedef int BOOL;

#define NULL ((void *)0)
#define BNULL NULL
#define TRUE 1
#define FALSE 0
#define RETURN_OK 0
#define RETURN_ERROR 10
#define RETURN_FAIL 20
#define MEMF_ANY 0
#define ACCESS_READ (-2)
#define CHANGE_LOCK 1
#define ERROR_REQUIRED_ARG_MISSING 116
#define ERROR_DEVICE_NOT_MOUNTED 212
#define ERROR_OBJECT_EXISTS 203
#define ERROR_OBJECT_WRONG_TYPE 212

struct RDArgs { int unused; };
struct FileInfoBlock { LONG fib_DirEntryType; };

struct RDArgs *ReadArgs(const char *templ, IPTR *args, struct RDArgs *rd);
void FreeArgs(struct RDArgs *rd);
BPTR CreateDir(const char *name);
BPTR Lock(const char *name, LONG mode);
void UnLock(BPTR lock);
BPTR CurrentDir(BPTR lock);
LONG ChangeMode(LONG type, BPTR object, LONG newmode);
LONG Examine(BPTR lock, struct FileInfoBlock *fib);
void SetIoErr(LONG code);
LONG IoErr(void);
void PutStr(const char *s);
void PrintFault(LONG code, const char *header);

#endif
