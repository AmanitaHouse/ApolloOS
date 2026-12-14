/* Host execution of workbench/c/Copy.c. This is not an ApolloOS runtime. */

#include "host-prefix.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

int Copy_main(void);

struct ExecBase SysBaseStorage;
struct ExecBase *SysBase = &SysBaseStorage;

struct trial {
    const char *name;
    int delete_mode;
    int direct;
    int delete_ok;
    int expect_rc;
    int expect_deletes;
};

static struct trial current;
static struct Process proc;
static char deleted[128];
static int delete_count;
static const char *two[] = {"one", "two", NULL};

static void note(const char *text)
{
    size_t used = strlen(deleted);
    size_t add = strlen(text);
    if (used && used + 1 < sizeof deleted)
        deleted[used++] = ' ';
    if (used + add >= sizeof deleted)
        add = sizeof deleted - used - 1;
    memcpy(deleted + used, text, add);
    deleted[used + add] = 0;
}

struct Process *FindTask(const char *name)
{
    (void)name;
    proc.pr_CLI = (BPTR)1;
    return &proc;
}

void WaitPort(struct MsgPort *port) { (void)port; }
void Forbid(void) {}
void ReplyMsg(struct Message *msg) { (void)msg; }
struct Message *GetMsg(struct MsgPort *port) { (void)port; return NULL; }

struct Library *OpenLibrary(const char *name, unsigned long version)
{
    (void)name;
    (void)version;
    return (struct Library *)1;
}

void CloseLibrary(struct Library *lib) { (void)lib; }

void *AllocMem(unsigned long size, unsigned long flags)
{
    (void)flags;
    return calloc(1, size ? size : 1);
}

void FreeMem(void *block, unsigned long size)
{
    (void)size;
    free(block);
}

void *AllocVec(unsigned long size, unsigned long flags)
{
    return AllocMem(size, flags);
}

void FreeVec(void *block)
{
    free(block);
}

void *AllocDosObject(unsigned long type, void *tags)
{
    (void)type;
    (void)tags;
    return calloc(1, 64);
}

void FreeDosObject(unsigned long type, void *object)
{
    (void)type;
    free(object);
}

struct RDArgs *ReadArgs(const char *template, IPTR *args, struct RDArgs *rdargs)
{
    /* Field order matches struct IptrArgs with USE_ALWAYSVERBOSE set,
       so VERBOSE is not an argument. */
    enum {
        A_FROM = 0, A_TO, A_PATTERN, A_BUFFER, A_ALL, A_DIRECT, A_CLONE,
        A_DATES, A_NOPRO, A_COMMENT, A_QUIET, A_NOREQ, A_ERRWARN, A_MAKEDIR,
        A_MOVE, A_DELETE
    };
    (void)template;
    memset(args, 0, 24 * sizeof(IPTR));
    args[A_FROM] = (IPTR)two;
    args[A_DIRECT] = (IPTR)current.direct;
    args[A_DELETE] = (IPTR)current.delete_mode;
    return rdargs;
}

void FreeArgs(struct RDArgs *args) { (void)args; }
BPTR Open(const char *name, LONG mode) { (void)name; (void)mode; return NULL; }
void Close(BPTR file) { (void)file; }
LONG Read(BPTR file, void *buf, LONG len) { (void)file; (void)buf; (void)len; return 0; }
LONG Write(BPTR file, const void *buf, LONG len) { (void)file; (void)buf; return len; }
BPTR Lock(const char *name, LONG mode) { (void)name; (void)mode; return NULL; }
void UnLock(BPTR lock) { (void)lock; }

LONG DeleteFile(const char *name)
{
    note(name);
    delete_count++;
    return current.delete_ok;
}

LONG SetProtection(const char *name, LONG mask) { (void)name; (void)mask; return 1; }
LONG Examine(BPTR lock, struct FileInfoBlock *fib) { (void)lock; (void)fib; return 0; }
LONG ExamineFH(BPTR file, struct FileInfoBlock *fib) { (void)file; (void)fib; return 0; }
BPTR ParentDir(BPTR lock) { (void)lock; return NULL; }
BPTR CreateDir(const char *name) { (void)name; return NULL; }
LONG NameFromLock(BPTR lock, char *buf, LONG len) { (void)lock; (void)buf; (void)len; return 0; }
LONG AddPart(char *dirname, const char *filename, unsigned long size)
{
    (void)dirname; (void)filename; (void)size; return 0;
}
LONG SameLock(BPTR l1, BPTR l2) { (void)l1; (void)l2; return 0; }
LONG SameDevice(BPTR l1, BPTR l2) { (void)l1; (void)l2; return 0; }
BPTR CurrentDir(BPTR lock) { (void)lock; return NULL; }
LONG ParsePattern(const char *src, char *dest, LONG len) { (void)src; (void)dest; (void)len; return 0; }
LONG ParsePatternNoCase(const char *src, char *dest, LONG len) { (void)src; (void)dest; (void)len; return 0; }
LONG MatchPatternNoCase(const char *pat, const char *str) { (void)pat; (void)str; return 0; }
LONG IsFileSystem(const char *name) { (void)name; return 1; }
void SetIoErr(LONG code) { (void)code; }
LONG IoErr(void) { return 205; }
void PrintFault(LONG code, const char *header) { (void)code; (void)header; }
LONG Printf(const char *fmt, ...) { (void)fmt; return 0; }
void PutStr(const char *text) { (void)text; }
void Flush(BPTR file) { (void)file; }
BPTR Output(void) { return (BPTR)1; }
LONG SetFileDate(const char *name, struct DateStamp *date) { (void)name; (void)date; return 0; }
LONG SetComment(const char *name, const char *comment) { (void)name; (void)comment; return 0; }
LONG MakeLink(const char *name, SIPTR dest, LONG soft) { (void)name; (void)dest; (void)soft; return 0; }
LONG ReadLink(struct MsgPort *port, BPTR lock, const char *name, char *buf, unsigned long size)
{
    (void)port; (void)lock; (void)name; (void)buf; (void)size; return 0;
}
struct DevProc *GetDeviceProc(const char *name, struct DevProc *last) { (void)name; (void)last; return NULL; }
void FreeDeviceProc(struct DevProc *proc) { (void)proc; }
char *FilePart(const char *path) { return (char *)path; }
char *PathPart(const char *path) { return (char *)path; }
void CopyMem(const void *src, void *dst, unsigned long size) { memcpy(dst, src, size); }
unsigned long SetSignal(unsigned long newsigs, unsigned long mask) { (void)newsigs; (void)mask; return 0; }
LONG MatchFirst(const char *pat, struct AnchorPath *anchor) { (void)pat; (void)anchor; return 205; }
LONG MatchNext(struct AnchorPath *anchor) { (void)anchor; return 232; }
void MatchEnd(struct AnchorPath *anchor) { (void)anchor; }
LONG Rename(const char *from, const char *to) { (void)from; (void)to; return 0; }
void VPrintf(const char *fmt, void *args) { (void)fmt; (void)args; }
LONG StrToLong(char *string, LONG *value) { (void)string; (void)value; return -1; }

static const struct trial tests[] = {
    {"direct-delete-fails", 1, 1, 0, RETURN_WARN, 2},
    {"direct-delete-ok", 1, 1, 1, RETURN_OK, 2},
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
        deleted[0] = 0;
        delete_count = 0;
        printf("run %s\n", tests[i].name);
        fflush(stdout);
        rc = Copy_main();
        if (rc != tests[i].expect_rc || delete_count != tests[i].expect_deletes
            || strcmp(deleted, "one two") != 0) {
            printf("FAIL %s rc=%d expect=%d deletes=%d [%s]\n",
                   tests[i].name, rc, tests[i].expect_rc, delete_count, deleted);
            failed++;
        } else {
            printf("PASS %s rc=%d\n", tests[i].name, rc);
        }
    }
    printf("failed=%d\n", failed);
    return failed ? 1 : 0;
}
