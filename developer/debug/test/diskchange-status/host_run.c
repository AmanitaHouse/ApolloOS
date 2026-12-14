/* Host execution of workbench/c/DiskChange.c. Not an ApolloOS runtime. */

#include "host-prefix.h"

#include <stdio.h>

int DiskChange_main(void);

static struct RDArgs rdargs;
static int have_args;
static int inhibit_ok;
static int dos_error;
static int faults;
static int last_fault;

struct RDArgs *ReadArgs(const char *templ, IPTR *args, struct RDArgs *rd)
{
    (void)templ; (void)rd;
    if (!have_args) {
        dos_error = 116;
        return NULL;
    }
    args[0] = (IPTR)"df0:";
    dos_error = 0;
    return &rdargs;
}
void FreeArgs(struct RDArgs *rd) { (void)rd; }
LONG Inhibit(const char *name, LONG on)
{
    (void)name; (void)on;
    if (!inhibit_ok) {
        dos_error = 205;
        return 0;
    }
    dos_error = 0;
    return DOSTRUE;
}
LONG IoErr(void) { return dos_error; }
void PrintFault(LONG code, const char *header)
{
    faults++;
    last_fault = code;
    printf("fault %ld %s\n", code, header ? header : "");
    fflush(stdout);
}

static int run_case(const char *name, int args_ok, int inhibit, int expect_rc,
                    int expect_faults, int expect_code)
{
    int rc;
    have_args = args_ok;
    inhibit_ok = inhibit;
    faults = 0;
    last_fault = -1;
    printf("run %s\n", name);
    fflush(stdout);
    rc = DiskChange_main();
    if (rc != expect_rc || faults != expect_faults ||
        (expect_faults && last_fault != expect_code)) {
        printf("FAIL %s rc=%d faults=%d code=%d\n", name, rc, faults, last_fault);
        fflush(stdout);
        return 1;
    }
    printf("PASS %s rc=%d faults=%d code=%d\n", name, rc, faults, last_fault);
    fflush(stdout);
    return 0;
}

int main(void)
{
    int failed = 0;
    printf("validation=host-source\n");
    printf("native-apolloos-runtime=not-executed\n");
    failed += run_case("no-args", 0, 1, RETURN_FAIL, 1, 116);
    failed += run_case("change-ok", 1, 1, RETURN_OK, 0, 0);
    failed += run_case("inhibit-fails", 1, 0, RETURN_FAIL, 1, 205);
    printf("failed=%d\n", failed);
    return failed ? 1 : 0;
}
