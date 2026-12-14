#ifndef HOST_PREFIX_H
#define HOST_PREFIX_H

#define CLIB_MACROS_H
#define EXEC_MEMORY_H
#define EXEC_TYPES_H
#define DOS_DOS_H
#define DOS_EXALL_H
#define PROTO_DOS_H
#define PROTO_EXEC_H
#define PROTO_UTILITY_H
#define PROTO_LOCALE_H
#define LIBRARIES_LOCALE_H
#define UTILITY_TAGITEM_H
#define AROS_DEBUG_H

typedef unsigned long ULONG;
typedef long LONG;
typedef unsigned char UBYTE;
typedef char TEXT;
typedef TEXT *STRPTR;
typedef unsigned long IPTR;
typedef void *BPTR;
typedef int BOOL;

#define TRUE 1
#define FALSE 0
#define NULL ((void *)0)
#define BNULL NULL
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define RETURN_OK 0
#define RETURN_FAIL 20
#define ACCESS_READ 0
#define MODE_NEWFILE 1006
#define DOS_FIB 1
#define MEMF_ANY 0
#define MEMF_CLEAR 1
#define SC_COLLATE2 2

struct Locale {
    int unused;
};

struct FileInfoBlock {
    LONG fib_Size;
};

struct RDArgs {
    int unused;
};

void *AllocMem(unsigned long size, unsigned long flags);
void FreeMem(void *block, unsigned long size);
void *AllocVec(unsigned long size, unsigned long flags);
void FreeVec(void *block);
void *AllocDosObject(unsigned long type, void *tags);
void FreeDosObject(unsigned long type, void *object);
struct Locale *OpenLocale(const char *name);
struct RDArgs *ReadArgs(const char *template, IPTR *args, void *rdargs);
void FreeArgs(struct RDArgs *args);
BPTR Lock(const char *name, LONG mode);
void UnLock(BPTR lock);
BPTR Open(const char *name, LONG mode);
BPTR OpenFromLock(BPTR lock);
void Close(BPTR file);
LONG Read(BPTR file, void *buffer, LONG length);
LONG Write(BPTR file, const void *buffer, LONG length);
LONG Examine(BPTR lock, struct FileInfoBlock *fib);
LONG IoErr(void);
void PrintFault(LONG code, const char *header);
void PutStr(const char *text);
LONG StrnCmp(struct Locale *locale, const UBYTE *left, const UBYTE *right,
             LONG length, ULONG type);
BOOL IsUpper(struct Locale *locale, ULONG character);

#endif
