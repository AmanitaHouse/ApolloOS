#ifndef HOST_PREFIX_H
#define HOST_PREFIX_H

#include <stddef.h>
#include <string.h>

typedef unsigned long ULONG;
typedef long LONG;
typedef unsigned long IPTR;
typedef long SIPTR;
typedef void *APTR;
typedef void *BPTR;
typedef int BOOL;
typedef char *STRPTR;
typedef char TEXT;

#define TRUE 1
#define FALSE 0
#define NULL ((void *)0)
#define BNULL NULL
#define RETURN_OK 0
#define RETURN_FAIL 20
#define SHARED_LOCK (-2)
#define DOS_FIB 1
#define ERROR_NO_FREE_STORE 103
#define ERROR_OBJECT_NOT_FOUND 205
#define D(x)

struct RDArgs { int unused; };
struct FileInfoBlock { LONG fib_DirEntryType; };

struct RDArgs *ReadArgs(const char *templ, IPTR *args, struct RDArgs *rd);
void FreeArgs(struct RDArgs *rd);
BPTR Lock(const char *name, LONG mode);
void UnLock(BPTR lock);
void *AllocDosObject(LONG type, const void *tags);
void FreeDosObject(LONG type, void *obj);
LONG Examine(BPTR lock, struct FileInfoBlock *fib);
LONG MakeLink(const char *from, SIPTR to, LONG soft);
LONG IoErr(void);
void SetIoErr(LONG code);
void PrintFault(LONG code, const char *header);
void PutStr(const char *s);

#endif
