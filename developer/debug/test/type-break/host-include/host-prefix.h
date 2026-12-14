#ifndef HOST_PREFIX_H
#define HOST_PREFIX_H

#define EXEC_MEMORY_H
#define EXEC_EXECBASE_H
#define PROTO_EXEC_H
#define PROTO_DOS_H
#define DOS_DOS_H

typedef unsigned long ULONG;
typedef long LONG;
typedef unsigned char UBYTE;
typedef char TEXT;
typedef TEXT *STRPTR;
typedef const TEXT *CONST_STRPTR;
typedef unsigned long IPTR;
typedef void *BPTR;
typedef int BOOL;

#define NULL ((void *)0)
#define TRUE 1
#define FALSE 0
#define RETURN_OK 0
#define RETURN_WARN 5
#define RETURN_ERROR 10
#define RETURN_FAIL 20
#define MEMF_ANY 0
#define MODE_OLDFILE 1005
#define MODE_NEWFILE 1006
#define SIGBREAKF_CTRL_C (1L << 12)
#define ERROR_BREAK 304
#define ERROR_OBJECT_NOT_FOUND 205
#define ERROR_NO_MORE_ENTRIES 232
#define ERROR_NO_FREE_STORE 103

struct AnchorPath {
    LONG ap_Flags;
    LONG ap_Strlen;
    LONG ap_BreakBits;
    LONG ap_FoundBreak;
    char ap_Buf[512];
};

struct RDArgs { int unused; };

void *AllocMem(unsigned long size, unsigned long flags);
void FreeMem(void *block, unsigned long size);
struct RDArgs *ReadArgs(const char *template, IPTR *args, void *rdargs);
void FreeArgs(struct RDArgs *args);
BPTR Open(const char *name, LONG mode);
void Close(BPTR file);
LONG Read(BPTR file, void *buffer, LONG length);
LONG Write(BPTR file, const void *buffer, LONG length);
BPTR Output(void);
void PrintFault(LONG code, const char *header);
LONG Printf(const char *fmt, ...);
LONG IoErr(void);
void SetIoErr(LONG code);
unsigned long CheckSignal(unsigned long mask);
LONG IsInteractive(BPTR file);
LONG MatchFirst(const char *pat, struct AnchorPath *anchor);
LONG MatchNext(struct AnchorPath *anchor);
void MatchEnd(struct AnchorPath *anchor);

#endif
