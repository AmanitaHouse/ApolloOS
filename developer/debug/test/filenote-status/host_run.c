/* Host execution of workbench/c/Filenote.c. This is not an ApolloOS runtime. */

#include "host-prefix.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

int Filenote_main(void);

struct trial {
    const char *name;
    const char *comment;
    int fail_first;
    int expect_rc;
};

static struct trial current;
static struct RDArgs rdargs;
static int step;
static char captured[1024];
static size_t captured_len;
static char long_note[81];

static void capture(const char *text)
{
    size_t n = strlen(text);
    if (captured_len + n < sizeof captured) {
        memcpy(captured + captured_len, text, n + 1);
        captured_len += n;
    }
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

struct RDArgs *ReadArgs(const char *template, IPTR *args, void *rdargs_in)
{
    (void)template;
    (void)rdargs_in;
    memset(args, 0, 4 * sizeof(IPTR));
    args[0] = (IPTR)"#?";
    args[1] = (IPTR)current.comment;
    return &rdargs;
}

void FreeArgs(struct RDArgs *args)
{
    (void)args;
}

static void fill(struct AnchorPath *anchor, const char *name)
{
    snprintf(anchor->ap_Buf, sizeof anchor->ap_Buf, "%s", name);
    anchor->ap_Info.fib_DirEntryType = -1;
}

LONG MatchFirst(const char *pat, struct AnchorPath *anchor)
{
    (void)pat;
    step = 0;
    fill(anchor, "a");
    return 0;
}

LONG MatchNext(struct AnchorPath *anchor)
{
    if (step == 0) {
        step = 1;
        fill(anchor, "b");
        return 0;
    }
    return 232;
}

void MatchEnd(struct AnchorPath *anchor)
{
    (void)anchor;
}

LONG SetComment(const char *name, const char *comment)
{
    (void)comment;
    if (current.fail_first && strcmp(name, "a") == 0)
        return 0;
    return 1;
}

void PrintFault(LONG code, const char *header)
{
    char buf[80];
    snprintf(buf, sizeof buf, "fault %ld %s\n", code, header ? header : "");
    capture(buf);
}

LONG IoErr(void)
{
    return 223;
}

LONG Printf(const char *fmt, ...)
{
    char buf[160];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    capture(buf);
    return (LONG)strlen(buf);
}

void VPrintf(const char *fmt, void *args)
{
    (void)args;
    capture(fmt);
}

char *FilePart(const char *path)
{
    return (char *)path;
}

static const struct trial tests[] = {
    {"both-ok", "hi", 0, RETURN_OK},
    {"fail-then-ok", "hi", 1, RETURN_ERROR},
    {"fail-then-warn", long_note, 1, RETURN_ERROR},
};

int main(void)
{
    int failed = 0;
    size_t i;

    memset(long_note, 'n', 80);
    long_note[80] = 0;
    printf("validation=host-source\n");
    printf("native-apolloos-runtime=not-executed\n");
    for (i = 0; i < sizeof tests / sizeof tests[0]; i++) {
        int rc;

        current = tests[i];
        if (tests[i].comment == long_note)
            current.comment = long_note;
        captured_len = 0;
        captured[0] = 0;
        printf("run %s\n", tests[i].name);
        fflush(stdout);
        rc = Filenote_main();
        if (rc != tests[i].expect_rc) {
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
