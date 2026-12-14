/* Host execution of workbench/c/MakeDir.c. Not an ApolloOS runtime. */

#include "host-prefix.h"

#include <stdio.h>

int MakeDir_main(void);

static struct RDArgs rdargs;
static int have_args;
static int all_flag;
static int lock_ok;
static LONG dos_error;
static int faults;
static int last_fault;
static char volume_name[] = "DH0:foo";
static char plain_name[] = "newdir";
static char *names[2];

struct RDArgs *ReadArgs(const char *templ, IPTR *args, struct RDArgs *rd)
{
    (void)templ; (void)rd;
    if (!have_args)
        return NULL;
    names[0] = all_flag ? volume_name : plain_name;
    names[1] = NULL;
    args[0] = (IPTR)names;
    args[1] = all_flag;
    return &rdargs;
}
void FreeArgs(struct RDArgs *rd) { (void)rd; }
BPTR CreateDir(const char *name)
{
    (void)name;
    dos_error = 0;
    return (BPTR)1;
}
BPTR Lock(const char *name, LONG mode)
{
    (void)name; (void)mode;
    if (!lock_ok) {
        dos_error = 205;
        return BNULL;
    }
    dos_error = 0;
    return (BPTR)1;
}
void UnLock(BPTR lock) { (void)lock; }
BPTR CurrentDir(BPTR lock) { (void)lock; return BNULL; }
LONG ChangeMode(LONG type, BPTR object, LONG newmode)
{
    (void)type; (void)object; (void)newmode;
    return 1;
}
LONG Examine(BPTR lock, struct FileInfoBlock *fib)
{
    (void)lock; (void)fib;
    return 1;
}
void SetIoErr(LONG code) { dos_error = code; }
LONG IoErr(void) { return dos_error; }
void PutStr(const char *s) { (void)s; }
void PrintFault(LONG code, const char *header)
{
    faults++;
    last_fault = code;
    printf("fault %ld %s\n", code, header ? header : "");
    fflush(stdout);
}

static int run_case(const char *label, int args_ok, int all, int lock,
                    int expect_rc, int expect_code)
{
    int rc;
    have_args = args_ok;
    all_flag = all;
    lock_ok = lock;
    faults = 0;
    last_fault = -1;
    dos_error = 0;
    printf("run %s\n", label);
    fflush(stdout);
    rc = MakeDir_main();
    if (rc != expect_rc || (expect_code >= 0 && last_fault != expect_code)) {
        printf("FAIL %s rc=%d fault=%d faults=%d\n", label, rc, last_fault, faults);
        fflush(stdout);
        return 1;
    }
    printf("PASS %s rc=%d fault=%d\n", label, rc, last_fault);
    fflush(stdout);
    return 0;
}

int main(void)
{
    int failed = 0;
    printf("validation=host-source\n");
    printf("native-apolloos-runtime=not-executed\n");
    failed += run_case("volume-missing", 1, 1, 0, RETURN_ERROR, 205);
    failed += run_case("created", 1, 0, 1, RETURN_OK, -1);
    printf("failed=%d\n", failed);
    return failed ? 1 : 0;
}
