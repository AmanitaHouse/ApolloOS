#ifndef HOST_PREFIX_H
#define HOST_PREFIX_H

#define PROTO_DOS_H
#define PROTO_EXEC_H
#define DOS_DOS_H
#define DOS_DOSASL_H
#define DOS_DOSEXTENS_H
#define DOS_RDARGS_H
#define EXEC_MEMORY_H
#define UTILITY_UTILITY_H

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
#define RETURN_WARN 5
#define RETURN_ERROR 10
#define RETURN_FAIL 20
#define MEMF_ANY 0
#define MEMF_CLEAR 0
#define APF_DOWILD 1
#define APF_FollowHLinks 2
#define APF_DODIR 4
#define APF_DIDDIR 8
#define ERROR_OBJECT_WRONG_TYPE 212

struct FileInfoBlock {
    LONG fib_DirEntryType;
    char fib_FileName[108];
};

struct AnchorPath {
    LONG ap_Flags;
    LONG ap_Strlen;
    LONG ap_BreakBits;
    LONG ap_FoundBreak;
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
LONG SetComment(const char *name, const char *comment);
void PrintFault(LONG code, const char *header);
LONG IoErr(void);
LONG Printf(const char *fmt, ...);
void VPrintf(const char *fmt, void *args);
char *FilePart(const char *path);

#endif
