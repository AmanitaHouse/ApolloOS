/* Host execution of workbench/c/Type.c. This is not an ApolloOS runtime. */

#include "host-prefix.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

int Type_main(void);

struct trial {
    const char *name;
    const char *filename;
    int open_ok;
    int signal;
    int pattern;
    int expect_rc;
    int expect_matches;
};

static struct trial current;
static struct RDArgs rdargs;
static const char *body = "a\n";
static size_t body_pos;
static int matches;
static int signals;
static char captured[512];
static size_t captured_len;

static void capture(const char *text)
{
    size_t n = strlen(text);
    if (captured_len + n < sizeof captured) {
        memcpy(captured + captured_len, text, n + 1);
        captured_len += n;
    }
}

void *AllocMem(unsigned long size, unsigned long flags)
{
    (void)flags;
    return calloc(1, size ? size : 1);
}

void FreeMem(void *block, unsigned long size)
{
    (void)size;
    free(block);
}

struct RDArgs *ReadArgs(const char *template, IPTR *args, void *rdargs_in)
{
    static const char *names[2];
    (void)template;
    (void)rdargs_in;
    memset(args, 0, 5 * sizeof(IPTR));
    names[0] = current.filename;
    names[1] = NULL;
    args[0] = (IPTR)names;
    return &rdargs;
}

void FreeArgs(struct RDArgs *args)
{
    (void)args;
}

BPTR Open(const char *name, LONG mode)
{
    (void)mode;
    if (!current.open_ok && strcmp(name, current.filename) == 0)
        return NULL;
    body_pos = 0;
    return (BPTR)1;
}

void Close(BPTR file)
{
    (void)file;
}

LONG Read(BPTR file, void *buffer, LONG length)
{
    size_t left = strlen(body) - body_pos;
    size_t n;
    (void)file;
    if (left == 0)
        return 0;
    n = (size_t)length < left ? (size_t)length : left;
    memcpy(buffer, body + body_pos, n);
    body_pos += n;
    return (LONG)n;
}

LONG Write(BPTR file, const void *buffer, LONG length)
{
    (void)file;
    (void)buffer;
    return length;
}

BPTR Output(void)
{
    return (BPTR)2;
}

void PrintFault(LONG code, const char *header)
{
    char buf[64];
    snprintf(buf, sizeof buf, "fault %ld %s\n", code, header ? header : "");
    capture(buf);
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

LONG IoErr(void)
{
    return ERROR_OBJECT_NOT_FOUND;
}

void SetIoErr(LONG code)
{
    (void)code;
}

LONG IsInteractive(BPTR file)
{
    (void)file;
    return 0;
}

unsigned long CheckSignal(unsigned long mask)
{
    (void)mask;
    signals++;
    if (current.signal && signals == 1)
        return SIGBREAKF_CTRL_C;
    return 0;
}

LONG MatchFirst(const char *pat, struct AnchorPath *anchor)
{
    (void)pat;
    matches++;
    /* A name that opened, or a pattern, can be matched again. That second
       match is how an interrupted file is typed once more. */
    if (!current.pattern && !current.open_ok)
        return ERROR_OBJECT_NOT_FOUND;
    snprintf(anchor->ap_Buf, sizeof anchor->ap_Buf, "found");
    return 0;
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

static const struct trial tests[] = {
    {"plain", "notes", 1, 0, 0, RETURN_OK, 0},
    {"break-on-newline", "notes", 1, 1, 0, RETURN_ERROR, 0},
    {"pattern", "#?", 0, 0, 1, RETURN_OK, 1},
    {"missing", "gone", 0, 0, 0, RETURN_ERROR, 1},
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
        matches = 0;
        signals = 0;
        body_pos = 0;
        captured_len = 0;
        captured[0] = 0;
        printf("run %s\n", tests[i].name);
        fflush(stdout);
        rc = Type_main();
        if (rc != tests[i].expect_rc || matches != tests[i].expect_matches) {
            printf("FAIL %s rc=%d expect=%d matches=%d output=%s\n",
                   tests[i].name, rc, tests[i].expect_rc, matches, captured);
            failed++;
        } else {
            printf("PASS %s rc=%d\n", tests[i].name, rc);
        }
    }
    printf("failed=%d\n", failed);
    return failed ? 1 : 0;
}
