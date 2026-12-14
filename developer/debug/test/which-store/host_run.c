/* Host execution of workbench/c/Which.c. This is not an ApolloOS runtime. */

#include "host-prefix.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

int Which_main(void);

struct trial {
    const char *name;
    int store;
    int expect_rc;
    int expect_fault;
};

static struct trial current;
static struct RDArgs rdargs;
static char captured[256];
static long ioerr;

void *AllocDosObject(unsigned long type, void *tags)
{
    (void)type;
    (void)tags;
    if (!current.store)
        return NULL;
    return calloc(1, sizeof(struct FileInfoBlock));
}

void FreeDosObject(unsigned long type, void *object)
{
    (void)type;
    free(object);
}

struct RDArgs *ReadArgs(const char *template, IPTR *args, void *rdargs_in)
{
    (void)template;
    (void)rdargs_in;
    memset(args, 0, 4 * sizeof(IPTR));
    args[0] = (IPTR)"List";
    return &rdargs;
}

void FreeArgs(struct RDArgs *args)
{
    (void)args;
}

void PrintFault(LONG code, const char *header)
{
    snprintf(captured, sizeof captured, "fault %ld %s", code, header ? header : "");
}

LONG IoErr(void)
{
    return ioerr;
}

void SetIoErr(LONG code)
{
    ioerr = code;
}

LONG Printf(const char *fmt, ...)
{
    (void)fmt;
    return 0;
}

char *FilePart(const char *path)
{
    return (char *)path;
}

BPTR CurrentDir(BPTR lock)
{
    (void)lock;
    return NULL;
}

struct DevProc *GetDeviceProc(const char *name, struct DevProc *last)
{
    (void)name;
    (void)last;
    return NULL;
}

void FreeDeviceProc(struct DevProc *proc)
{
    (void)proc;
}

struct CommandLineInterface *Cli(void)
{
    return NULL;
}

BPTR Lock(const char *name, LONG mode)
{
    (void)name;
    (void)mode;
    return NULL;
}

void UnLock(BPTR lock)
{
    (void)lock;
}

LONG Examine(BPTR lock, struct FileInfoBlock *fib)
{
    (void)lock;
    (void)fib;
    return 0;
}

void *AllocVec(unsigned long size, unsigned long flags)
{
    (void)flags;
    return calloc(1, size ? size : 1);
}

void FreeVec(void *block)
{
    free(block);
}

LONG NameFromLock(BPTR lock, char *buf, LONG len)
{
    (void)lock;
    (void)buf;
    (void)len;
    return 0;
}

struct Segment *FindSegment(const char *name, struct Segment *start, LONG system)
{
    (void)name;
    (void)start;
    (void)system;
    return NULL;
}

static const struct trial tests[] = {
    {"out-of-store", 0, RETURN_FAIL, 1},
    {"not-found", 1, RETURN_WARN, 0},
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
        captured[0] = 0;
        ioerr = 0;
        printf("run %s\n", tests[i].name);
        fflush(stdout);
        rc = Which_main();
        if (rc != tests[i].expect_rc
            || (tests[i].expect_fault && strstr(captured, "fault") == NULL)
            || (!tests[i].expect_fault && captured[0] != 0)) {
            printf("FAIL %s rc=%d expect=%d output=%s\n",
                   tests[i].name, rc, tests[i].expect_rc, captured);
            failed++;
        } else {
            printf("PASS %s rc=%d\n", tests[i].name, rc);
        }
    }
    printf("failed=%d\n", failed);
    return failed ? 1 : 0;
}
