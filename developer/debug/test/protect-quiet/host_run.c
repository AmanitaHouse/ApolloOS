/* Host execution of workbench/c/Protect.c. This is not an ApolloOS runtime. */

#include "host-prefix.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

int Protect_main(void);

struct trial {
    const char *name;
    int quiet;
    int protect_ok;
    int expect_rc;
    int expect_silent;
};

static struct trial current;
static struct RDArgs rdargs;
static LONG ioerr;
static char captured[1024];
static size_t captured_len;
static int protect_calls;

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
    memset(args, 0, 6 * sizeof(IPTR));
    args[0] = (IPTR)"notes";
    args[5] = (IPTR)current.quiet;
    return &rdargs;
}

void FreeArgs(struct RDArgs *args)
{
    (void)args;
}

LONG MatchFirst(const char *pat, struct AnchorPath *anchor)
{
    (void)pat;
    anchor->ap_Info.fib_DirEntryType = -1;
    anchor->ap_Info.fib_Protection = FIBF_READ | FIBF_WRITE | FIBF_DELETE | FIBF_EXECUTE;
    strcpy(anchor->ap_Info.fib_FileName, "notes");
    strcpy(anchor->ap_Buf, "notes");
    ioerr = 0;
    return 0;
}

LONG MatchNext(struct AnchorPath *anchor)
{
    (void)anchor;
    ioerr = ERROR_NO_MORE_ENTRIES;
    return ERROR_NO_MORE_ENTRIES;
}

void MatchEnd(struct AnchorPath *anchor)
{
    (void)anchor;
}

BOOL SetProtection(const char *name, LONG mask)
{
    (void)name;
    (void)mask;
    protect_calls++;
    if (!current.protect_ok) {
        ioerr = ERROR_WRITE_PROTECTED;
        return FALSE;
    }
    return TRUE;
}

LONG IoErr(void)
{
    return ioerr;
}

void SetIoErr(LONG code)
{
    ioerr = code;
}

void PrintFault(LONG code, const char *header)
{
    char buf[80];
    snprintf(buf, sizeof buf, "fault %ld %s\n", code, header ? header : "");
    capture(buf);
}

void PutStr(const char *text)
{
    capture(text);
}

void Printf(const char *fmt, ...)
{
    char buf[160];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    capture(buf);
}

unsigned long SetSignal(unsigned long newsigs, unsigned long mask)
{
    (void)newsigs;
    (void)mask;
    return 0;
}

int ToUpper(int c)
{
    if (c >= 'a' && c <= 'z')
        return c - 'a' + 'A';
    return c;
}

int IsDosEntryA(const char *name, unsigned long flags)
{
    (void)name;
    (void)flags;
    return 0;
}

static const struct trial tests[] = {
    {"quiet-set-fails", 1, 0, RETURN_ERROR, 1},
    {"quiet-set-ok", 1, 1, RETURN_OK, 1},
    {"reported-set-fails", 0, 0, RETURN_ERROR, 0},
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
        captured_len = 0;
        captured[0] = 0;
        protect_calls = 0;
        ioerr = 0;
        printf("run %s\n", tests[i].name);
        fflush(stdout);
        rc = Protect_main();
        if (rc != tests[i].expect_rc || protect_calls != 1
            || (tests[i].expect_silent && captured_len != 0)
            || (!tests[i].expect_silent && strstr(captured, "notes") == NULL)) {
            printf("FAIL %s rc=%d expect=%d calls=%d output=%s\n",
                   tests[i].name, rc, tests[i].expect_rc, protect_calls, captured);
            failed++;
        } else {
            printf("PASS %s rc=%d\n", tests[i].name, rc);
        }
    }
    printf("failed=%d\n", failed);
    return failed ? 1 : 0;
}
