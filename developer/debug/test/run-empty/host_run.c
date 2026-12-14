/* Host execution of workbench/c/shellcommands/Run.c. Not an ApolloOS runtime. */

#include "host-prefix.h"

#include <stdio.h>

int Run_main(void);

IPTR *host_shargs;

static IPTR args[2];
static int close_count;
static int system_result;
static struct FileHandle input_fh;

struct Process *FindTask(const char *name) { (void)name; return NULL; }
struct CommandLineInterface *Cli(void) { return NULL; }
BPTR Input(void) { return &input_fh; }
BPTR Output(void) { return (BPTR)1; }
BPTR Open(const char *name, LONG mode)
{
    (void)name; (void)mode;
    return (BPTR)2;
}
BPTR OpenFromLock(BPTR lock) { (void)lock; return (BPTR)3; }
BPTR DupLockFromFH(BPTR fh) { (void)fh; return (BPTR)4; }
void Close(BPTR fh)
{
    if (fh)
        close_count++;
}
void *AllocMem(unsigned long size, unsigned long flags) { (void)size; (void)flags; return NULL; }
void FreeMem(void *block, unsigned long size) { (void)block; (void)size; }
void CopyMem(const void *src, void *dst, unsigned long len) { (void)src; (void)dst; (void)len; }
LONG SystemTagList(const char *cmd, struct TagItem *tags)
{
    (void)cmd; (void)tags;
    return system_result;
}
void PrintFault(LONG code, const char *header)
{
    printf("fault %ld %s\n", code, header ? header : "");
}
LONG IoErr(void) { return 0; }

int main(void)
{
    int failed = 0;
    int rc;

    printf("validation=host-source\n");
    printf("native-apolloos-runtime=not-executed\n");

    args[0] = 1;
    args[1] = (IPTR)"";
    host_shargs = args;
    close_count = 0;
    system_result = 0;
    printf("run empty-command\n");
    fflush(stdout);
    rc = Run_main();
    if (rc != RETURN_OK || close_count != 3) {
        printf("FAIL empty-command rc=%d closes=%d\n", rc, close_count);
        failed++;
    } else {
        printf("PASS empty-command rc=%d closes=%d\n", rc, close_count);
    }
    fflush(stdout);

    args[1] = (IPTR)"List";
    close_count = 0;
    printf("run command-ok\n");
    fflush(stdout);
    rc = Run_main();
    if (rc != RETURN_OK || close_count != 0) {
        printf("FAIL command-ok rc=%d closes=%d\n", rc, close_count);
        failed++;
    } else {
        printf("PASS command-ok rc=%d closes=%d\n", rc, close_count);
    }
    fflush(stdout);

    printf("failed=%d\n", failed);
    return failed ? 1 : 0;
}
