/* Host execution of workbench/c/MakeLink.c. Not an ApolloOS runtime. */

#include "host-prefix.h"

#include <stdio.h>

int MakeLink_main(void);

static struct RDArgs rdargs;
static int hard;
static int link_ok;
static int give_fib;
static LONG doserr;
static LONG saved_ioerr;
static int faults;

struct RDArgs *ReadArgs(const char *templ, IPTR *args, struct RDArgs *rd)
{
    (void)templ; (void)rd;
    args[0] = (IPTR)"link";
    args[1] = (IPTR)"target";
    args[2] = hard ? TRUE : FALSE;
    args[3] = FALSE;
    return &rdargs;
}
void FreeArgs(struct RDArgs *rd) { (void)rd; }
BPTR Lock(const char *name, LONG mode) { (void)name; (void)mode; return (BPTR)1; }
void UnLock(BPTR lock) { (void)lock; }
void *AllocDosObject(LONG type, const void *tags)
{
    (void)type; (void)tags;
    return give_fib ? (void *)1 : NULL;
}
void FreeDosObject(LONG type, void *obj) { (void)type; (void)obj; }
LONG Examine(BPTR lock, struct FileInfoBlock *fib)
{
    (void)lock;
    fib->fib_DirEntryType = -1;
    return 1;
}
LONG MakeLink(const char *from, SIPTR to, LONG soft)
{
    (void)from; (void)to; (void)soft;
    if (!link_ok)
        doserr = ERROR_OBJECT_NOT_FOUND;
    return link_ok;
}
LONG IoErr(void) { return doserr; }
void SetIoErr(LONG code) { saved_ioerr = code; }
void PrintFault(LONG code, const char *header)
{
    faults++;
    printf("fault %ld %s\n", code, header ? header : "");
}
void PutStr(const char *s) { (void)s; }

static int run_case(const char *name, int use_hard, int ok, int fib,
                     int expect_rc, int expect_faults, LONG expect_ioerr)
{
    int rc;
    hard = use_hard;
    link_ok = ok;
    give_fib = fib;
    doserr = 0;
    saved_ioerr = -1;
    faults = 0;
    printf("run %s\n", name);
    fflush(stdout);
    rc = MakeLink_main();
    if (rc != expect_rc || faults != expect_faults || saved_ioerr != expect_ioerr) {
        printf("FAIL %s rc=%d faults=%d ioerr=%ld\n", name, rc, faults, saved_ioerr);
        return 1;
    }
    printf("PASS %s rc=%d faults=%d ioerr=%ld\n", name, rc, faults, saved_ioerr);
    fflush(stdout);
    return 0;
}

int main(void)
{
    int failed = 0;
    printf("validation=host-source\n");
    printf("native-apolloos-runtime=not-executed\n");
    failed += run_case("soft-fails", 0, 0, 1, RETURN_FAIL, 1, ERROR_OBJECT_NOT_FOUND);
    failed += run_case("soft-ok", 0, 1, 1, RETURN_OK, 0, 0);
    failed += run_case("no-fib", 1, 0, 0, RETURN_FAIL, 1, ERROR_NO_FREE_STORE);
    printf("failed=%d\n", failed);
    return failed ? 1 : 0;
}
