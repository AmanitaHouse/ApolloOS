/* Host execution of workbench/c/Lock.c. This is not an ApolloOS runtime. */

#include "host-prefix.h"

#include <stdio.h>
#include <string.h>

int Lock_main(void);

struct trial {
    const char *name;
    int off;
    int pkt;
    long ioerr;
    int expect_rc;
    int expect_fault;
};

static struct trial current;
static int fault_count;
static long fault_code;
static struct DevProc proc;
static struct DosList node;
static struct RDArgs rdargs;

struct RDArgs *AllocDosObject(unsigned long type, void *tags)
{
    (void)type; (void)tags;
    return &rdargs;
}
void FreeDosObject(unsigned long type, void *object) { (void)type; (void)object; }

struct RDArgs *ReadArgs(const char *templ, IPTR *args, struct RDArgs *rdargs_in)
{
    (void)templ; (void)rdargs_in;
    memset(args, 0, 4 * sizeof(IPTR));
    args[0] = (IPTR)"RAM:";
    args[2] = current.off ? TRUE : FALSE;
    return &rdargs;
}
void FreeArgs(struct RDArgs *rd) { (void)rd; }

struct DevProc *GetDeviceProc(char *name, struct DevProc *prev)
{
    (void)name; (void)prev;
    node.dol_Type = DLT_VOLUME;
    proc.dvp_DevNode = &node;
    proc.dvp_Port = (struct MsgPort *)1;
    return &proc;
}
void FreeDeviceProc(struct DevProc *dp) { (void)dp; }

LONG DoPkt(struct MsgPort *port, LONG action, LONG arg1, LONG arg2, LONG arg3, LONG arg4, LONG arg5)
{
    (void)port; (void)action; (void)arg1; (void)arg2; (void)arg3; (void)arg4; (void)arg5;
    return current.pkt;
}
void PrintFault(LONG code, const char *header)
{
    (void)header;
    fault_count++;
    fault_code = code;
    printf("fault %ld\n", code);
}
void SetIoErr(LONG code) { (void)code; }
LONG IoErr(void) { return current.ioerr; }

static const struct trial tests[] = {
    {"protect-fails", 0, DOSFALSE, ERROR_DISK_WRITE_PROTECTED, RETURN_FAIL, 1},
    {"protect-ok", 0, DOSTRUE, 0, RETURN_OK, 0},
    {"unprotect-fails", 1, DOSFALSE, ERROR_INVALID_COMPONENT_NAME, RETURN_FAIL, 1},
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
        fault_count = 0;
        fault_code = 0;
        printf("run %s\n", tests[i].name);
        fflush(stdout);
        rc = Lock_main();
        if (rc != tests[i].expect_rc || fault_count != tests[i].expect_fault
            || (tests[i].expect_fault && fault_code != tests[i].ioerr)) {
            printf("FAIL %s rc=%d expect=%d faults=%d code=%ld\n",
                   tests[i].name, rc, tests[i].expect_rc, fault_count, fault_code);
            failed++;
        } else {
            printf("PASS %s rc=%d faults=%d\n", tests[i].name, rc, fault_count);
        }
        fflush(stdout);
    }
    printf("failed=%d\n", failed);
    return failed ? 1 : 0;
}
