/* Host execution of workbench/c/Break.c. Not an ApolloOS runtime. */

#include "host-prefix.h"

#include <stdio.h>

int Break_main(void);

static struct RDArgs rdargs;
static struct Process found;
static struct Process self;
static int have_args;
static int have_proc;
static int signals;
static int notes;

void *AllocDosObject(LONG type, const void *tags)
{
    (void)type; (void)tags;
    return &rdargs;
}
void FreeDosObject(LONG type, void *obj) { (void)type; (void)obj; }
struct RDArgs *ReadArgs(const char *templ, IPTR *args, struct RDArgs *rd)
{
    static LONG number = 4;
    (void)templ; (void)rd;
    if (!have_args)
        return NULL;
    args[0] = (IPTR)&number;
    return &rdargs;
}
void FreeArgs(struct RDArgs *rd) { (void)rd; }
void Forbid(void) {}
void Permit(void) {}
struct Process *FindCliProc(LONG num)
{
    (void)num;
    return have_proc ? &found : NULL;
}
struct MsgPort *FindPort(const char *name) { (void)name; return NULL; }
struct Task *FindTask(const char *name)
{
    if (name == NULL) {
        self.pr_CES = (BPTR)1;
        return (struct Task *)&self;
    }
    return NULL;
}
void Signal(struct Task *task, ULONG mask)
{
    (void)task; (void)mask;
    signals++;
}
BPTR Output(void) { return (BPTR)1; }
void VFPrintf(BPTR fh, const char *fmt, void *args)
{
    (void)fh; (void)fmt; (void)args;
    notes++;
    printf("note\n");
}
void FPrintf(BPTR fh, const char *fmt, LONG arg) { (void)fh; (void)fmt; (void)arg; }
void FPuts(BPTR fh, const char *s) { (void)fh; (void)s; }
void PrintFault(LONG code, const char *header)
{
    printf("fault %ld %s\n", code, header ? header : "");
}
void SetIoErr(LONG code) { (void)code; }
LONG IoErr(void) { return 116; }

static int run_case(const char *name, int args_ok, int proc, int expect_rc, int expect_signals)
{
    int rc;
    have_args = args_ok;
    have_proc = proc;
    signals = 0;
    notes = 0;
    printf("run %s\n", name);
    fflush(stdout);
    rc = Break_main();
    if (rc != expect_rc || signals != expect_signals) {
        printf("FAIL %s rc=%d signals=%d notes=%d\n", name, rc, signals, notes);
        fflush(stdout);
        return 1;
    }
    printf("PASS %s rc=%d signals=%d notes=%d\n", name, rc, signals, notes);
    fflush(stdout);
    return 0;
}

int main(void)
{
    int failed = 0;
    printf("validation=host-source\n");
    printf("native-apolloos-runtime=not-executed\n");
    failed += run_case("missing", 1, 0, RETURN_WARN, 0);
    failed += run_case("signalled", 1, 1, RETURN_OK, 1);
    printf("failed=%d\n", failed);
    return failed ? 1 : 0;
}
