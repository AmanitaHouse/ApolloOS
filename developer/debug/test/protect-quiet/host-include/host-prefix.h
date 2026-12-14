#ifndef HOST_PREFIX_H
#define HOST_PREFIX_H

#define AROS_DEBUG_H
#define DOS_DOS_H
#define DOS_DOSASL_H
#define DOS_DOSEXTENS_H
#define DOS_EXALL_H
#define DOS_RDARGS_H
#define EXEC_MEMORY_H
#define EXEC_TYPES_H
#define UTILITY_UTILITY_H
#define PROTO_AROSSUPPORT_H
#define PROTO_DOS_H
#define PROTO_EXEC_H
#define PROTO_UTILITY_H

typedef unsigned long ULONG;
typedef long LONG;
typedef unsigned long IPTR;
typedef unsigned char UBYTE;
typedef char TEXT;
typedef TEXT *STRPTR;
typedef int BOOL;

#define NULL ((void *)0)
#define TRUE 1
#define FALSE 0
#define RETURN_OK 0
#define RETURN_ERROR 10
#define RETURN_FAIL 20
#define ERROR_NO_MORE_ENTRIES 232
#define ERROR_OBJECT_WRONG_TYPE 212
#define ERROR_WRITE_PROTECTED 223
#define SIGBREAKF_CTRL_C (1L << 12)
#define MEMF_ANY 0
#define MEMF_CLEAR 0
#define FIBF_DELETE 1
#define FIBF_EXECUTE 2
#define FIBF_WRITE 4
#define FIBF_READ 8
#define FIBF_ARCHIVE 16
#define FIBF_PURE 32
#define FIBF_SCRIPT 64
#define LDF_VOLUMES 1
#define LDF_DEVICES 2
#define APF_DODIR 1
#define APF_DIDDIR 2
#define D(x)

struct FileInfoBlock {
    LONG fib_Protection;
    LONG fib_DirEntryType;
    char fib_FileName[108];
};

struct AnchorPath {
    LONG ap_Flags;
    LONG ap_Strlen;
    struct FileInfoBlock ap_Info;
    char ap_Buf[512];
};

struct RDArgs { int unused; };

void *AllocVec(unsigned long size, unsigned long flags);
void FreeVec(void *block);
struct RDArgs *ReadArgs(const char *template, IPTR *args, void *rdargs);
void FreeArgs(struct RDArgs *args);
LONG MatchFirst(const char *pat, struct AnchorPath *anchor);
LONG MatchNext(struct AnchorPath *anchor);
void MatchEnd(struct AnchorPath *anchor);
BOOL SetProtection(const char *name, LONG mask);
LONG IoErr(void);
void SetIoErr(LONG code);
void PrintFault(LONG code, const char *header);
void PutStr(const char *text);
void Printf(const char *fmt, ...);
unsigned long SetSignal(unsigned long new, unsigned long mask);
int ToUpper(int c);
int IsDosEntryA(const char *name, unsigned long flags);

#endif
