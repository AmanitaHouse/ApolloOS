/* Host execution of workbench/c/SetClock.c. This is not an ApolloOS runtime. */

#include "host-prefix.h"

#include <stdio.h>
#include <string.h>

int SetClock_main(int argc, char **argv);

struct trial {
    const char *name;
    int io_error;
    int expect_rc;
};

static struct trial current;
static struct RDArgs rdargs;
static struct timerequest req;
static struct MsgPort port;
static struct Library resource;
static struct Process proc;

struct RDArgs *AllocDosObject(unsigned long type, void *tags)
{
    (void)type; (void)tags;
    return &rdargs;
}
void FreeDosObject(unsigned long type, void *object) { (void)type; (void)object; }
struct RDArgs *ReadArgs(const char *templ, IPTR *args, struct RDArgs *rd)
{
    (void)templ; (void)rd;
    memset(args, 0, 3 * sizeof(IPTR));
    args[0] = 1;
    return &rdargs;
}
void FreeArgs(struct RDArgs *rd) { (void)rd; }
struct Library *OpenResource(const char *name) { (void)name; return &resource; }
struct MsgPort *CreateMsgPort(void) { return &port; }
void DeleteMsgPort(struct MsgPort *mp) { (void)mp; }
struct IORequest *CreateIORequest(struct MsgPort *mp, unsigned long size)
{
    (void)mp; (void)size;
    memset(&req, 0, sizeof req);
    return (struct IORequest *)&req;
}
void DeleteIORequest(struct IORequest *req_in) { (void)req_in; }
int OpenDevice(const char *name, unsigned long unit, struct IORequest *ioreq, unsigned long flags)
{
    (void)name; (void)unit; (void)flags;
    ioreq->io_Device = (struct Device *)&resource;
    return 0;
}
void CloseDevice(struct IORequest *ioreq) { (void)ioreq; }
struct Process *FindTask(const char *name) { (void)name; return &proc; }
struct Locale *OpenLocale(const char *name) { (void)name; return NULL; }
void CloseLocale(struct Locale *loc) { (void)loc; }
ULONG ReadBattClock(void) { return 100; }
void WriteBattClock(ULONG secs) { (void)secs; }
void ResetBattClock(void) {}
void DoIO(struct IORequest *ioreq) { ioreq->io_Error = (char)current.io_error; }
void GetSysTime(struct timeval *tv) { tv->tv_secs = 0; tv->tv_micro = 0; }
LONG FPuts(BPTR file, const char *s) { (void)file; printf("%s", s); return 0; }
BPTR Output(void) { return (BPTR)1; }
void PrintFault(LONG code, const char *header)
{
    printf("fault %ld %s\n", code, header ? header : "");
}
void SetIoErr(LONG code) { (void)code; }
LONG IoErr(void) { return 0; }

static const struct trial tests[] = {
    {"time-fails", 1, RETURN_FAIL},
    {"time-ok", 0, RETURN_OK},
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
        printf("run %s\n", tests[i].name);
        fflush(stdout);
        rc = SetClock_main(0, NULL);
        if (rc != tests[i].expect_rc) {
            printf("FAIL %s rc=%d expect=%d\n", tests[i].name, rc, tests[i].expect_rc);
            failed++;
        } else {
            printf("PASS %s rc=%d\n", tests[i].name, rc);
        }
        fflush(stdout);
    }
    printf("failed=%d\n", failed);
    return failed ? 1 : 0;
}
