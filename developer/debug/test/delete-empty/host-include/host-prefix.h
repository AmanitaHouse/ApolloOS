#ifndef HOST_PREFIX_H
#define HOST_PREFIX_H

#define PROTO_DOS_H
#define PROTO_EXEC_H
#define DOS_DOS_H
#define DOS_DOSASL_H
#define EXEC_MEMORY_H

typedef unsigned long ULONG;
typedef long LONG;
typedef unsigned char UBYTE;
typedef char TEXT;
typedef TEXT *STRPTR;
typedef const TEXT *CONST_STRPTR;
typedef unsigned long IPTR;
typedef void *BPTR;
typedef int BOOL;

#define TRUE 1
#define FALSE 0
#define NULL ((void *)0)
#define BNULL NULL
#define RETURN_OK 0
#define RETURN_WARN 5
#define RETURN_ERROR 10
#define RETURN_FAIL 20
#define MEMF_ANY 0L
#define MEMF_CLEAR 65536L
#define ACCESS_READ 0
#define DOS_FIB 1
#define SIGBREAKF_CTRL_C (1L << 12)
#define ST_SOFTLINK 3
#define ST_LINKDIR 4
#define FIBF_DELETE 1
#define APF_DODIR 2
#define APF_DIDDIR 4
#define LDF_READ 1
#define LDF_ALL 14
#define ERROR_BREAK 304
#define ERROR_OBJECT_NOT_FOUND 205
#define ERROR_NO_MORE_ENTRIES 232
#define ERROR_DELETE_PROTECTED 222
#define ERROR_DISK_WRITE_PROTECTED 214

struct FileInfoBlock {
    LONG fib_DirEntryType;
    ULONG fib_Protection;
    char fib_FileName[108];
};

struct AnchorPath {
    struct FileInfoBlock ap_Info;
    LONG ap_Flags;
    LONG ap_Strlen;
    char ap_Buf[2048];
};

struct RDArgs { int unused; };
struct DosList { int unused; };

void *AllocVec(unsigned long size, unsigned long flags);
void FreeVec(void *block);
struct RDArgs *ReadArgs(const char *template, IPTR *args, void *rdargs);
void FreeArgs(struct RDArgs *args);
void PrintFault(LONG code, const char *header);
LONG MatchFirst(const char *pat, struct AnchorPath *anchor);
LONG MatchNext(struct AnchorPath *anchor);
void MatchEnd(struct AnchorPath *anchor);
BPTR Lock(const char *name, LONG mode);
void UnLock(BPTR lock);
LONG Examine(BPTR lock, struct FileInfoBlock *fib);
void *AllocDosObject(unsigned long type, void *tags);
void FreeDosObject(unsigned long type, void *object);
struct DosList *LockDosList(unsigned long flags);
struct DosList *FindDosEntry(struct DosList *list, const char *name, unsigned long flags);
void UnLockDosList(unsigned long flags);
LONG Printf(const char *fmt, ...);
unsigned long CheckSignal(unsigned long mask);
LONG DeleteFile(const char *name);
LONG SetProtection(const char *name, LONG mask);
LONG IoErr(void);
void PutStr(const char *text);

#endif
