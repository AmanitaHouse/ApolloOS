/* Host execution of workbench/c/shellcommands/Alias.c. Not an ApolloOS runtime. */

#include "host-prefix.h"

#include <stdio.h>
#include <string.h>

int Alias_main(void);

IPTR *host_shargs;
static IPTR args[2];
static int present;
static int prints;
static int faults;
static char name[] = "DF";

struct Task *FindTask(const char *n) { (void)n; return NULL; }
LONG GetVar(const char *n, char *buffer, LONG size, LONG flags)
{
    (void)n; (void)flags;
    if (!present || size < 5)
        return -1;
    memcpy(buffer, "echo", 5);
    return 4;
}
LONG SetVar(const char *n, const char *value, LONG size, LONG flags)
{
    (void)n; (void)value; (void)size; (void)flags;
    return 1;
}
LONG IoErr(void) { return 205; }
void PrintFault(LONG code, const char *header)
{
    faults++;
    printf("fault %ld %s\n", code, header ? header : "");
}
void Printf(const char *fmt, ...)
{
    (void)fmt;
    prints++;
}

static int run_case(const char *label, int exists, int expect_rc, int expect_prints,
                    int expect_faults)
{
    int rc;
    present = exists;
    prints = 0;
    faults = 0;
    args[0] = (IPTR)name;
    args[1] = 0;
    host_shargs = args;
    printf("run %s\n", label);
    fflush(stdout);
    rc = Alias_main();
    if (rc != expect_rc || prints != expect_prints || faults != expect_faults) {
        printf("FAIL %s rc=%d prints=%d faults=%d\n", label, rc, prints, faults);
        fflush(stdout);
        return 1;
    }
    printf("PASS %s rc=%d prints=%d faults=%d\n", label, rc, prints, faults);
    fflush(stdout);
    return 0;
}

int main(void)
{
    int failed = 0;
    printf("validation=host-source\n");
    printf("native-apolloos-runtime=not-executed\n");
    failed += run_case("missing", 0, RETURN_WARN, 0, 1);
    failed += run_case("present", 1, RETURN_OK, 1, 0);
    printf("failed=%d\n", failed);
    return failed ? 1 : 0;
}
