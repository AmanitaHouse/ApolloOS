/* Host execution of workbench/c/SetDate.c. This is not an ApolloOS runtime. */

#include "host-prefix.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int SetDate_main(void);

struct trial {
    const char *name;
    int date_ok;
    int store;
    int set_ok;
    int expect_rc;
    int expect_freeargs;
    int expect_faults;
};

static struct trial current;
static int freeargs_count;
static int fault_count;
static int matched;
static struct AChain chain;
static struct RDArgs rdargs;

struct RDArgs *ReadArgs(const char *templ, IPTR *args, struct RDArgs *rd)
{
    (void)templ; (void)rd;
    memset(args, 0, 5 * sizeof(IPTR));
    args[0] = (IPTR)"notes";
    args[2] = (IPTR)"01-Jan-80";
    return &rdargs;
}
void FreeArgs(struct RDArgs *rd) { (void)rd; freeargs_count++; }
void PrintFault(LONG code, const char *header)
{
    fault_count++;
    printf("fault %ld %s\n", code, header ? header : "");
}
void PutStr(const char *s) { printf("%s", s); }
void DateStamp(struct DateStamp *ds) { memset(ds, 0, sizeof *ds); }
LONG StrToDate(struct DateTime *dt) { (void)dt; return current.date_ok ? 1 : 0; }
void *AllocVec(unsigned long size, unsigned long flags)
{
    (void)flags;
    if (!current.store)
        return NULL;
    return calloc(1, size ? size : 1);
}
void FreeVec(void *block) { free(block); }
BPTR CurrentDir(BPTR lock) { (void)lock; return 1; }
LONG MatchFirst(const char *pat, struct AnchorPath *ap)
{
    (void)pat;
    matched = 1;
    ap->ap_Current = &chain;
    ap->ap_Info.fib_DirEntryType = -1;
    memcpy(ap->ap_Info.fib_FileName, "notes", 6);
    return 0;
}
LONG MatchNext(struct AnchorPath *ap)
{
    (void)ap;
    return ERROR_NO_MORE_ENTRIES;
}
void MatchEnd(struct AnchorPath *ap) { (void)ap; }
LONG SetFileDate(const char *name, struct DateStamp *ds)
{
    (void)name; (void)ds;
    return current.set_ok ? 1 : 0;
}
LONG IoErr(void) { return 222; }

static const struct trial tests[] = {
    {"bad-date", 0, 1, 1, RETURN_FAIL, 1, 0},
    {"no-store", 1, 0, 1, RETURN_FAIL, 1, 1},
    {"date-fails", 1, 1, 0, RETURN_WARN, 1, 1},
    {"date-ok", 1, 1, 1, RETURN_OK, 1, 0},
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
        freeargs_count = 0;
        fault_count = 0;
        matched = 0;
        printf("run %s\n", tests[i].name);
        fflush(stdout);
        rc = SetDate_main();
        if (rc != tests[i].expect_rc || freeargs_count != tests[i].expect_freeargs
            || fault_count != tests[i].expect_faults) {
            printf("FAIL %s rc=%d expect=%d freeargs=%d faults=%d\n",
                   tests[i].name, rc, tests[i].expect_rc, freeargs_count, fault_count);
            failed++;
        } else {
            printf("PASS %s rc=%d freeargs=%d faults=%d\n",
                   tests[i].name, rc, freeargs_count, fault_count);
        }
        fflush(stdout);
    }
    printf("failed=%d\n", failed);
    return failed ? 1 : 0;
}
