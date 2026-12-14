/* Host execution of workbench/c/List.c. This is not an ApolloOS runtime. */

#include "host-prefix.h"

#include <stdio.h>
#include <stdlib.h>

int List_main(void);

struct trial {
    const char *name;
    int parse_ok;
    int expect_rc;
    int expect_frees;
};

static struct trial current;
static int free_count;
static struct RDArgs rdargs;

struct RDArgs *ReadArgs(const char *templ, IPTR *args, struct RDArgs *rd)
{
    (void)templ; (void)rd;
    memset(args, 0, 16 * sizeof(IPTR));
    args[1] = (IPTR)"#?";
    return &rdargs;
}
void FreeArgs(struct RDArgs *rd) { (void)rd; }
void *AllocVec(unsigned long size, unsigned long flags)
{
    (void)flags;
    return calloc(1, size ? size : 1);
}
void FreeVec(void *block)
{
    if (block)
        free_count++;
    free(block);
}
void *AllocMem(unsigned long size, unsigned long flags)
{
    (void)flags;
    return calloc(1, size ? size : 1);
}
void FreeMem(void *block, unsigned long size) { (void)size; free(block); }
char *StrDup(const char *s) { (void)s; return NULL; }
void PrintFault(LONG code, const char *header)
{
    printf("fault %ld %s\n", code, header ? header : "");
}
void Printf(const char *fmt, ...) { (void)fmt; }
void FPrintf(BPTR file, const char *fmt, ...) { (void)file; (void)fmt; }
void PutStr(const char *s) { (void)s; }
LONG IoErr(void) { return ERROR_LINE_TOO_LONG; }
void SetIoErr(LONG code) { (void)code; }
LONG ParsePatternNoCase(const char *src, char *dest, LONG len)
{
    (void)src; (void)dest; (void)len;
    return current.parse_ok ? 1 : -1;
}
LONG StrToDate(struct DateTime *dt) { (void)dt; return 0; }
void DateStamp(struct DateStamp *ds) { (void)ds; }
LONG DateToStr(struct DateTime *dt) { (void)dt; return 0; }
LONG IsFileSystem(const char *name) { (void)name; return 0; }
LONG NameFromLock(BPTR lock, char *buf, LONG len)
{
    (void)lock; (void)buf; (void)len;
    return 0;
}
char *FilePart(const char *path) { return (char *)path; }
char *PathPart(const char *path) { return (char *)path; }
LONG AddPart(char *dirname, const char *filename, unsigned long size)
{
    (void)dirname; (void)filename; (void)size;
    return 1;
}
BPTR Lock(const char *name, LONG mode) { (void)name; (void)mode; return BNULL; }
void UnLock(BPTR lock) { (void)lock; }
BPTR CurrentDir(BPTR lock) { (void)lock; return BNULL; }
BPTR ParentDir(BPTR lock) { (void)lock; return BNULL; }
LONG Examine(BPTR lock, struct FileInfoBlock *fib) { (void)lock; (void)fib; return 0; }
LONG MatchFirst(const char *pat, struct AnchorPath *ap) { (void)pat; (void)ap; return 232; }
LONG MatchNext(struct AnchorPath *ap) { (void)ap; return 232; }
void MatchEnd(struct AnchorPath *ap) { (void)ap; }
void CopyMem(const void *src, void *dst, unsigned long len) { memcpy(dst, src, len); }
void *DoPkt(struct MsgPort *port, LONG action, IPTR a1, LONG a2, LONG a3, LONG a4, LONG a5)
{
    (void)port; (void)action; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return NULL;
}
BPTR Open(const char *name, LONG mode) { (void)name; (void)mode; return BNULL; }
void Close(BPTR file) { (void)file; }
BPTR SelectOutput(BPTR file) { (void)file; return BNULL; }
void Insert(struct List *list, struct Node *node, struct Node *pred)
{
    (void)list; (void)node; (void)pred;
}
struct Node *RemHead(struct List *list) { (void)list; return NULL; }
void AddTail(struct List *list, struct Node *node) { (void)list; (void)node; }
void NewList(struct List *list) { (void)list; }
int ToUpper(int c) { return c; }
LONG CompareDates(struct DateStamp *a, struct DateStamp *b)
{
    (void)a; (void)b;
    return 0;
}
LONG MatchPatternNoCase(const char *pat, const char *str)
{
    (void)pat; (void)str;
    return 1;
}
int __sprintf(char *buf, const char *fmt, ...)
{
    (void)fmt;
    if (buf)
        buf[0] = '\0';
    return 0;
}

static const struct trial tests[] = {
    {"bad-pattern", 0, RETURN_FAIL, 1},
    {"pattern-parsed", 1, RETURN_FAIL, 1},
};

int main(void)
{
    int failed = 0;
    size_t i;

    printf("validation=host-source\n");
    printf("native-apolloos-runtime=not-executed\n");
    for (i = 0; i < sizeof tests / sizeof tests[0]; i++) {
        int rc;
        current = tests[i];
        free_count = 0;
        printf("run %s\n", tests[i].name);
        fflush(stdout);
        rc = List_main();
        if (rc != tests[i].expect_rc || free_count != tests[i].expect_frees) {
            printf("FAIL %s rc=%d expect=%d frees=%d\n",
                   tests[i].name, rc, tests[i].expect_rc, free_count);
            failed++;
        } else {
            printf("PASS %s rc=%d frees=%d\n", tests[i].name, rc, free_count);
        }
        fflush(stdout);
    }
    printf("failed=%d\n", failed);
    return failed ? 1 : 0;
}
