/* Host execution of workbench/c/Delete.c. This is not an ApolloOS runtime. */

#include "host-prefix.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

int Delete_main(void);

struct trial {
    const char *name;
    const char *filename;
    int device;
    int expect_rc;
    const char *expect_text;
};

static struct trial current;
static char captured[4096];
static size_t captured_len;
static long ioerr;
static struct RDArgs rdargs;
static char *name_block;

void *AllocVec(unsigned long size, unsigned long flags)
{
    void *block = calloc(1, size ? size : 1);
    (void)flags;
    return block;
}

void FreeVec(void *block)
{
    free(block);
}

struct RDArgs *ReadArgs(const char *template, IPTR *args, void *rdargs_in)
{
    static const char *list[2];
    (void)template;
    (void)rdargs_in;
    memset(args, 0, 5 * sizeof(IPTR));
    list[0] = name_block;
    list[1] = NULL;
    args[0] = (IPTR)list;
    return &rdargs;
}

void FreeArgs(struct RDArgs *args)
{
    (void)args;
}

static void capture(const char *text)
{
    size_t n = strlen(text);
    if (captured_len + n >= sizeof captured)
        n = sizeof captured - captured_len - 1;
    memcpy(captured + captured_len, text, n);
    captured_len += n;
    captured[captured_len] = 0;
}

void PrintFault(LONG code, const char *header)
{
    char buf[64];
    snprintf(buf, sizeof buf, "fault %ld %s\n", code, header ? header : "");
    capture(buf);
}

void PutStr(const char *text)
{
    capture(text);
}

LONG Printf(const char *fmt, ...)
{
    char buf[1024];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    capture(buf);
    return (LONG)strlen(buf);
}

LONG MatchFirst(const char *pat, struct AnchorPath *anchor)
{
    (void)pat;
    (void)anchor;
    ioerr = ERROR_OBJECT_NOT_FOUND;
    return ERROR_OBJECT_NOT_FOUND;
}

LONG MatchNext(struct AnchorPath *anchor)
{
    (void)anchor;
    return ERROR_NO_MORE_ENTRIES;
}

void MatchEnd(struct AnchorPath *anchor)
{
    (void)anchor;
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

void *AllocDosObject(unsigned long type, void *tags)
{
    (void)type;
    (void)tags;
    return calloc(1, sizeof(struct FileInfoBlock));
}

void FreeDosObject(unsigned long type, void *object)
{
    (void)type;
    free(object);
}

struct DosList *LockDosList(unsigned long flags)
{
    (void)flags;
    return (struct DosList *)1;
}

struct DosList *FindDosEntry(struct DosList *list, const char *name, unsigned long flags)
{
    (void)list;
    (void)name;
    (void)flags;
    return current.device ? (struct DosList *)1 : NULL;
}

void UnLockDosList(unsigned long flags)
{
    (void)flags;
}

unsigned long CheckSignal(unsigned long mask)
{
    (void)mask;
    return 0;
}

LONG DeleteFile(const char *name)
{
    (void)name;
    return 1;
}

LONG SetProtection(const char *name, LONG mask)
{
    (void)name;
    (void)mask;
    return 1;
}

LONG IoErr(void)
{
    return ioerr;
}

static const struct trial tests[] = {
    {"empty-name", "", 0, RETURN_WARN, "No file to delete"},
    {"device-name", "RAM:", 1, RETURN_FAIL, "cannot be deleted"},
    {"plain-name", "notes", 0, RETURN_WARN, "No file to delete"},
};

int main(void)
{
    int failed = 0;
    size_t i;

    printf("validation=host-source\n");
    printf("native-apolloos-runtime=not-executed\n");
    for (i = 0; i < sizeof tests / sizeof tests[0]; i++) {
        int rc;
        size_t n = strlen(tests[i].filename);

        current = tests[i];
        captured_len = 0;
        captured[0] = 0;
        ioerr = 0;
        name_block = calloc(1, n + 1);
        memcpy(name_block, tests[i].filename, n);
        printf("run %s\n", tests[i].name);
        fflush(stdout);
        rc = Delete_main();
        free(name_block);
        if (rc != tests[i].expect_rc || strstr(captured, tests[i].expect_text) == NULL) {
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
