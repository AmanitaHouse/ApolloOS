#ifndef HOST_PREFIX_H
#define HOST_PREFIX_H

#include <stddef.h>

typedef unsigned long ULONG;
typedef long LONG;
typedef unsigned long IPTR;
typedef long BPTR;
typedef int BOOL;
typedef char TEXT;
typedef char *STRPTR;

#define TRUE 1
#define FALSE 0
#define BNULL 0
#define RETURN_OK 0
#define RETURN_WARN 5
#define RETURN_FAIL 20
#define ERROR_NO_FREE_STORE 103
#define ERROR_NO_MORE_ENTRIES 232
#define ERROR_BREAK 304
#define MEMF_ANY 0
#define MEMF_CLEAR 0
#define DTF_FUTURE 1
#define FORMAT_DOS 0
#define APF_DODIR 1
#define APF_DOWILD 2
#define APF_DIDDIR 4
#define SIGBREAKF_CTRL_C 1

struct DateStamp { ULONG ds_Days; ULONG ds_Minute; ULONG ds_Tick; };
struct DateTime {
    struct DateStamp dat_Stamp;
    unsigned char dat_Format;
    unsigned char dat_Flags;
    TEXT *dat_StrDate;
    TEXT *dat_StrTime;
};
struct AChain { BPTR an_Lock; };
struct FileInfoBlock {
    LONG fib_DirEntryType;
    char fib_FileName[32];
};
struct AnchorPath {
    struct AChain *ap_Current;
    struct FileInfoBlock ap_Info;
    ULONG ap_Flags;
    ULONG ap_BreakBits;
    LONG ap_Strlen;
};
struct RDArgs { int unused; };

struct RDArgs *ReadArgs(const char *templ, IPTR *args, struct RDArgs *rdargs);
void FreeArgs(struct RDArgs *rdargs);
void PrintFault(LONG code, const char *header);
void PutStr(const char *s);
void DateStamp(struct DateStamp *ds);
LONG StrToDate(struct DateTime *dt);
void *AllocVec(unsigned long size, unsigned long flags);
void FreeVec(void *block);
BPTR CurrentDir(BPTR lock);
LONG MatchFirst(const char *pat, struct AnchorPath *ap);
LONG MatchNext(struct AnchorPath *ap);
void MatchEnd(struct AnchorPath *ap);
LONG SetFileDate(const char *name, struct DateStamp *ds);
LONG IoErr(void);

#endif
