#ifndef HOST_PREFIX_H
#define HOST_PREFIX_H

#include <stddef.h>
#include <string.h>

typedef unsigned long ULONG;
typedef long LONG;
typedef unsigned long IPTR;
typedef void *APTR;
typedef void *BPTR;
typedef int BOOL;
typedef char *STRPTR;
typedef const char *CONST_STRPTR;

#define TRUE 1
#define FALSE 0
#define NULL ((void *)0)
#define BNULL NULL
#define BADDR(x) ((void *)(x))
#define MKBADDR(x) (x)
#define RETURN_OK 0
#define RETURN_WARN 5
#define RETURN_FAIL 20
#define MEMF_ANY 0
#define ERROR_NO_FREE_STORE 103
#define ERROR_BREAK 304
#define ERROR_OBJECT_NOT_FOUND 205
#define ERROR_OBJECT_IN_USE 202
#define ERROR_OBJECT_WRONG_TYPE 212
#define DOS_FIB 1
#define SHARED_LOCK (-2)
#define FIBF_PURE 32
#define SIGBREAKF_CTRL_C (1L << 12)
#define CMD_SYSTEM 1
#define CMD_INTERNAL 2
#define CMD_DISABLED 3
#define D(x)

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
struct MinList {
    struct MinNode *mlh_Head;
    struct MinNode *mlh_Tail;
    struct MinNode *mlh_TailPred;
};
struct FileInfoBlock { LONG fib_Protection; };
struct Segment {
    BPTR seg_Next;
    BPTR seg_Seg;
    LONG seg_UC;
    char seg_Name[8];
};
struct DosInfo { BPTR di_ResList; };
struct RootNode { struct DosInfo *rn_Info; };
struct DosLibrary { struct RootNode *dl_Root; };
struct ExecBase { int unused; };

#define NEWLIST(l) \
    do { \
        (l)->lh_Head = (struct Node *)&(l)->lh_Tail; \
        (l)->lh_Tail = NULL; \
        (l)->lh_TailPred = (struct Node *)(l); \
    } while (0)
#define AROS_BSTR_ADDR(s) ((char *)(s))

#define AROS_SHA(type, abbr, name, modf, def) name
#define AROS_SHCOMMAND_INIT
#define AROS_SHCOMMAND_EXIT
extern IPTR *host_shargs;
#define SHArg(name) (*(SHA_##name##_type *)&host_shargs[SHA_##name])
#define AROS_SH7(c, v, a1, a2, a3, a4, a5, a6, a7) \
    AROS_SH7_EXP(c, v, a1, a2, a3, a4, a5, a6, a7)
#define AROS_SH7_EXP(c, v, a1, a2, a3, a4, a5, a6, a7) \
    enum { SHA_##a1 = 0, SHA_##a2, SHA_##a3, SHA_##a4, SHA_##a5, SHA_##a6, SHA_##a7 }; \
    typedef char *SHA_##a1##_type; \
    typedef char *SHA_##a2##_type; \
    typedef IPTR SHA_##a3##_type; \
    typedef IPTR SHA_##a4##_type; \
    typedef IPTR SHA_##a5##_type; \
    typedef IPTR SHA_##a6##_type; \
    typedef IPTR SHA_##a7##_type; \
    int c##_main(void)

extern struct DosLibrary *DOSBase;
extern struct ExecBase *SysBase;

void *AllocVec(unsigned long size, unsigned long flags);
void FreeVec(void *block);
void CopyMem(const void *src, void *dst, unsigned long len);
void AddTail(struct List *list, struct Node *node);
struct Node *RemHead(struct List *list);
void Forbid(void);
void Permit(void);
void SetIoErr(LONG code);
LONG IoErr(void);
void PrintFault(LONG code, const char *header);
void PutStr(const char *s);
void Printf(const char *fmt, ...);
ULONG SetSignal(ULONG newsig, ULONG mask);
char *FilePart(const char *path);
struct Segment *FindSegment(const char *name, struct Segment *start, LONG system);
LONG RemSegment(struct Segment *seg);
void *AllocDosObject(LONG type, const void *tags);
BPTR Lock(const char *name, LONG mode);
void UnLock(BPTR lock);
LONG Examine(BPTR lock, struct FileInfoBlock *fib);
void FreeDosObject(LONG type, void *obj);
BPTR LoadSeg(const char *name);
int stricmp(const char *a, const char *b);
LONG UnLoadSeg(BPTR seg);
LONG AddSegment(const char *name, BPTR seg, LONG type);

#endif
