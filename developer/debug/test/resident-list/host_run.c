/* Host execution of workbench/c/shellcommands/Resident.c. Not an ApolloOS runtime. */

#include "host-prefix.h"

#include <stdio.h>
#include <stdlib.h>

int Resident_main(void);

IPTR *host_shargs;
struct DosLibrary *DOSBase;
struct ExecBase *SysBase;

static IPTR args[7];
static int alloc_count;
static int free_count;
static int fail_alloc;
static struct Segment first_seg;
static struct Segment second_seg;
static struct DosInfo info;
static struct RootNode root;
static struct DosLibrary dos;

void *AllocVec(unsigned long size, unsigned long flags)
{
    (void)flags;
    alloc_count++;
    if (alloc_count == fail_alloc)
        return NULL;
    return calloc(1, size ? size : 1);
}
void FreeVec(void *block)
{
    if (block)
        free_count++;
    free(block);
}
void CopyMem(const void *src, void *dst, unsigned long len) { memcpy(dst, src, len); }
void AddTail(struct List *list, struct Node *node)
{
    node->ln_Succ = (struct Node *)&list->lh_Tail;
    node->ln_Pred = list->lh_TailPred;
    list->lh_TailPred->ln_Succ = node;
    list->lh_TailPred = node;
}
struct Node *RemHead(struct List *list)
{
    struct Node *node = list->lh_Head;
    if (node->ln_Succ == NULL)
        return NULL;
    list->lh_Head = node->ln_Succ;
    node->ln_Succ->ln_Pred = (struct Node *)list;
    return node;
}
void Forbid(void) {}
void Permit(void) {}
static LONG ioerr;
void SetIoErr(LONG code) { ioerr = code; }
LONG IoErr(void) { return ioerr; }
void PrintFault(LONG code, const char *header)
{
    printf("fault %ld %s\n", code, header ? header : "");
}
void PutStr(const char *s) { (void)s; }
void Printf(const char *fmt, ...) { (void)fmt; }
ULONG SetSignal(ULONG newsig, ULONG mask) { (void)newsig; (void)mask; return 0; }
char *FilePart(const char *path) { return (char *)path; }
struct Segment *FindSegment(const char *name, struct Segment *start, LONG system)
{
    (void)name; (void)start; (void)system;
    return NULL;
}
LONG RemSegment(struct Segment *seg) { (void)seg; return 0; }
void *AllocDosObject(LONG type, const void *tags) { (void)type; (void)tags; return NULL; }
BPTR Lock(const char *name, LONG mode) { (void)name; (void)mode; return BNULL; }
void UnLock(BPTR lock) { (void)lock; }
LONG Examine(BPTR lock, struct FileInfoBlock *fib) { (void)lock; (void)fib; return 0; }
void FreeDosObject(LONG type, void *obj) { (void)type; (void)obj; }
BPTR LoadSeg(const char *name) { (void)name; return BNULL; }
int stricmp(const char *a, const char *b) { (void)a; (void)b; return 0; }
LONG UnLoadSeg(BPTR seg) { (void)seg; return 0; }
LONG AddSegment(const char *name, BPTR seg, LONG type)
{
    (void)name; (void)seg; (void)type;
    return 0;
}

int main(void)
{
    int failed = 0;
    int rc;

    printf("validation=host-source\n");
    printf("native-apolloos-runtime=not-executed\n");
    memset(&first_seg, 0, sizeof first_seg);
    memset(&second_seg, 0, sizeof second_seg);
    memcpy(first_seg.seg_Name, "Copy", 5);
    memcpy(second_seg.seg_Name, "Dir", 4);
    first_seg.seg_Next = &second_seg;
    info.di_ResList = &first_seg;
    root.rn_Info = &info;
    dos.dl_Root = &root;
    DOSBase = &dos;
    SysBase = NULL;
    memset(args, 0, sizeof args);
    host_shargs = args;

    alloc_count = 0;
    free_count = 0;
    fail_alloc = 3;
    ioerr = 0;
    printf("run list-oom\n");
    fflush(stdout);
    rc = Resident_main();
    if (rc != RETURN_FAIL || free_count != 2) {
        printf("FAIL list-oom rc=%d frees=%d\n", rc, free_count);
        failed++;
    } else {
        printf("PASS list-oom rc=%d frees=%d\n", rc, free_count);
    }
    fflush(stdout);

    alloc_count = 0;
    free_count = 0;
    fail_alloc = 0;
    info.di_ResList = BNULL;
    ioerr = 0;
    printf("run list-empty\n");
    fflush(stdout);
    rc = Resident_main();
    if (rc != RETURN_OK || free_count != 0) {
        printf("FAIL list-empty rc=%d frees=%d\n", rc, free_count);
        failed++;
    } else {
        printf("PASS list-empty rc=%d frees=%d\n", rc, free_count);
    }
    fflush(stdout);

    printf("failed=%d\n", failed);
    return failed ? 1 : 0;
}
