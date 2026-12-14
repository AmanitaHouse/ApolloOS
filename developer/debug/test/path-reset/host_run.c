/* Host execution of workbench/c/shellcommands/Path.c. Not an ApolloOS runtime. */

#include "host-prefix.h"

#include <stdio.h>
#include <stdlib.h>

int Path_main(void);

struct PathNode {
    BPTR next;
    BPTR lock;
};

IPTR *host_shargs;
struct ExecBase sysbase;
struct DosLibrary dosbase;
struct ExecBase *SysBase = &sysbase;
struct DosLibrary *DOSBase = &dosbase;

static struct CommandLineInterface cli;
static IPTR args[7];
static int frees;
static int freedos;
static int unlocks;
static int examine_ok;
static int faults;
static char *names[2];

struct CommandLineInterface *Cli(void) { return &cli; }
void *AllocVec(unsigned long size, unsigned long flags)
{
    (void)flags;
    return calloc(1, size ? size : 1);
}
void FreeVec(void *block)
{
    if (block)
        frees++;
    free(block);
}
BPTR Lock(const char *name, LONG mode)
{
    (void)name; (void)mode;
    return (BPTR)1;
}
void UnLock(BPTR lock)
{
    (void)lock;
    unlocks++;
}
LONG SameLock(BPTR a, BPTR b) { (void)a; (void)b; return 1; }
LONG NameFromLock(BPTR lock, char *buf, LONG len)
{
    (void)lock; (void)buf; (void)len;
    return 0;
}
void PutStr(const char *s) { (void)s; }
LONG IoErr(void) { return 205; }
void PrintFault(LONG code, const char *header)
{
    faults++;
    printf("fault %ld %s\n", code, header ? header : "");
}
void *AllocDosObject(LONG type, const void *tags)
{
    (void)type; (void)tags;
    return calloc(1, sizeof(struct FileInfoBlock));
}
void FreeDosObject(LONG type, void *obj)
{
    (void)type;
    if (obj)
        freedos++;
    free(obj);
}
LONG Examine(BPTR lock, struct FileInfoBlock *fib)
{
    (void)lock; (void)fib;
    return examine_ok;
}
BPTR DupLock(BPTR lock) { (void)lock; return BNULL; }
BPTR OpenFromLock(BPTR lock) { (void)lock; return BNULL; }
void Close(BPTR fh) { (void)fh; }

static int run_case(const char *name, int reset, int expect_rc, int expect_frees,
                    int expect_freedos)
{
    int rc;
    struct PathNode *first;
    struct PathNode *second;
    frees = 0;
    freedos = 0;
    unlocks = 0;
    faults = 0;
    memset(args, 0, sizeof args);
    host_shargs = args;
    cli.cli_CommandDir = BNULL;
    names[0] = NULL;
    names[1] = NULL;
    if (reset) {
        first = calloc(1, sizeof *first);
        second = calloc(1, sizeof *second);
        first->next = MKBADDR(second);
        first->lock = (BPTR)1;
        second->next = BNULL;
        second->lock = (BPTR)2;
        cli.cli_CommandDir = MKBADDR(first);
        args[3] = 1;
    } else {
        names[0] = "work";
        args[0] = (IPTR)names;
        examine_ok = 0;
    }
    printf("run %s\n", name);
    fflush(stdout);
    rc = Path_main();
    if (rc != expect_rc || frees != expect_frees || freedos != expect_freedos) {
        printf("FAIL %s rc=%d frees=%d freedos=%d unlocks=%d\n",
               name, rc, frees, freedos, unlocks);
        fflush(stdout);
        return 1;
    }
    printf("PASS %s rc=%d frees=%d freedos=%d\n", name, rc, frees, freedos);
    fflush(stdout);
    return 0;
}

int main(void)
{
    int failed = 0;
    printf("validation=host-source\n");
    printf("native-apolloos-runtime=not-executed\n");
    failed += run_case("examine-fails", 0, RETURN_ERROR, 1, 1);
    failed += run_case("reset-two", 1, RETURN_OK, 2, 0);
    printf("failed=%d\n", failed);
    return failed ? 1 : 0;
}
