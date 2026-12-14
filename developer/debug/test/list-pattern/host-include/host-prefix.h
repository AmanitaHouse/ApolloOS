#ifndef HOST_PREFIX_H
#define HOST_PREFIX_H

#include <stddef.h>
#include <string.h>

typedef unsigned long ULONG;
typedef long LONG;
typedef unsigned long long UQUAD;
typedef unsigned long IPTR;
typedef long SIPTR;
typedef void *APTR;
typedef long BPTR;
typedef int BOOL;
typedef char TEXT;
typedef char *STRPTR;
typedef const char *CONST_STRPTR;
typedef unsigned char UBYTE;

#define TRUE 1
#define FALSE 0
#define BNULL 0
#define NULL ((void *)0)
#define DOSTRUE (-1)
#define DOSFALSE 0
#define RETURN_OK 0
#define RETURN_WARN 5
#define RETURN_FAIL 20
#define RETURN_ERROR 10
#define MEMF_ANY 0
#define MEMF_CLEAR 0
#define MODE_NEWFILE 1006
#define SHARED_LOCK (-2)
#define SIGBREAKF_CTRL_C (1L << 12)
#define ERROR_NO_FREE_STORE 103
#define ERROR_NO_MORE_ENTRIES 232
#define ERROR_BREAK 304
#define ERROR_LINE_TOO_LONG 120
#define ERROR_OBJECT_WRONG_TYPE 212
#define FORMAT_DEF 0
#define FORMAT_DOS 1
#define LEN_DATSTRING 16
#define ACCESS_READ (-2)
#define DTF_SUBST 1
#define APF_DODIR 1
#define APF_DOWILD 2
#define APF_DIDDIR 4
#define APF_ITSWILD 8
#define APF_DirChanged 16
#define FIBF_SCRIPT 64
#define FIBF_PURE 32
#define FIBF_ARCHIVE 16
#define FIBF_READ 8
#define FIBF_WRITE 4
#define FIBF_EXECUTE 2
#define FIBF_DELETE 1
#define ACTION_GET_FILE_SIZE64 0x1234
#define DEBUG 0
#define D(x)
#define MIN(x,y) ((x)<(y)?(x):(y))
#define MAX(x,y) ((x)>(y)?(x):(y))
#define ABS(x) (((x)<0)?(-(x)):(x))

struct Node {
    struct Node *ln_Succ;
    struct Node *ln_Pred;
    char *ln_Name;
};
struct MinNode {
    struct MinNode *mln_Succ;
    struct MinNode *mln_Pred;
};
struct List {
    struct Node *lh_Head;
    struct Node *lh_Tail;
    struct Node *lh_TailPred;
};
struct DateStamp { ULONG ds_Days; ULONG ds_Minute; ULONG ds_Tick; };
struct DateTime {
    struct DateStamp dat_Stamp;
    UBYTE dat_Format;
    UBYTE dat_Flags;
    STRPTR dat_StrDay;
    STRPTR dat_StrDate;
    STRPTR dat_StrTime;
};
struct MsgPort { int unused; };
struct FileLock { struct MsgPort *fl_Task; };
struct AChain { BPTR an_Lock; };
struct FileInfoBlock {
    LONG fib_DiskKey;
    LONG fib_DirEntryType;
    LONG fib_Protection;
    LONG fib_Size;
    LONG fib_NumBlocks;
    struct DateStamp fib_Date;
    char fib_FileName[108];
    char fib_Comment[80];
};
struct AnchorPath {
    struct AChain *ap_Current;
    struct FileInfoBlock ap_Info;
    ULONG ap_Flags;
    ULONG ap_BreakBits;
    LONG ap_Strlen;
    char ap_Buf[8];
};
struct RDArgs { int unused; };

struct RDArgs *ReadArgs(const char *templ, IPTR *args, struct RDArgs *rdargs);
void FreeArgs(struct RDArgs *rdargs);
void *AllocVec(unsigned long size, unsigned long flags);
void FreeVec(void *block);
void *AllocMem(unsigned long size, unsigned long flags);
void FreeMem(void *block, unsigned long size);
char *StrDup(const char *s);
void PrintFault(LONG code, const char *header);
void Printf(const char *fmt, ...);
void FPrintf(BPTR file, const char *fmt, ...);
void PutStr(const char *s);
LONG IoErr(void);
void SetIoErr(LONG code);
LONG ParsePatternNoCase(const char *src, char *dest, LONG len);
LONG StrToDate(struct DateTime *dt);
void DateStamp(struct DateStamp *ds);
LONG DateToStr(struct DateTime *dt);
LONG IsFileSystem(const char *name);
LONG NameFromLock(BPTR lock, char *buf, LONG len);
char *FilePart(const char *path);
char *PathPart(const char *path);
LONG AddPart(char *dirname, const char *filename, unsigned long size);
BPTR Lock(const char *name, LONG mode);
void UnLock(BPTR lock);
BPTR CurrentDir(BPTR lock);
BPTR ParentDir(BPTR lock);
LONG Examine(BPTR lock, struct FileInfoBlock *fib);
LONG MatchFirst(const char *pat, struct AnchorPath *ap);
LONG MatchNext(struct AnchorPath *ap);
void MatchEnd(struct AnchorPath *ap);
void CopyMem(const void *src, void *dst, unsigned long len);
void *DoPkt(struct MsgPort *port, LONG action, IPTR a1, LONG a2, LONG a3, LONG a4, LONG a5);
BPTR Open(const char *name, LONG mode);
void Close(BPTR file);
BPTR SelectOutput(BPTR file);
void Insert(struct List *list, struct Node *node, struct Node *pred);
struct Node *RemHead(struct List *list);
void AddTail(struct List *list, struct Node *node);
void NewList(struct List *list);

#endif
