/* Host execution of workbench/c/Delete.c. This is not an ApolloOS runtime. */

#include "host-prefix.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

int Delete_main(void);

struct trial {
    const char *name;
    const char *files[4];
    int device;
    int present;
    int expect_rc;
    const char *expect_text;
    const char *expect_matches;
    const char *expect_deletes;
};

static struct trial current;
static char captured[4096];
static size_t captured_len;
static long ioerr;
static struct RDArgs rdargs;
static int matched;
static char matches[256];
static char deletes[256];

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
    (void)template;
    (void)rdargs_in;
    memset(args, 0, 5 * sizeof(IPTR));
    args[0] = (IPTR)current.files;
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

static void note(char *dest, const char *text)
{
    size_t used = strlen(dest);
    size_t add = strlen(text);
    if (used && used + 1 < sizeof matches)
        dest[used++] = ' ';
    if (used + add >= sizeof matches)
        add = sizeof matches - used - 1;
    memcpy(dest + used, text, add);
    dest[used + add] = 0;
}

LONG MatchFirst(const char *pat, struct AnchorPath *anchor)
{
    note(matches, pat[0] != '\0' ? pat : "<empty>");
    matched = 0;
    /* An empty pattern is not a named file. A match here stands in for the
       current directory, which is what the call is able to select. */
    if (pat[0] == '\0' || current.present) {
        snprintf(anchor->ap_Buf, sizeof anchor->ap_Buf, "%s",
                 pat[0] == '\0' ? "CURRENT" : pat);
        anchor->ap_Info.fib_DirEntryType = -1;
        anchor->ap_Info.fib_Protection = 0;
        anchor->ap_Flags = 0;
        matched = 1;
        return 0;
    }
    ioerr = ERROR_OBJECT_NOT_FOUND;
    return ERROR_OBJECT_NOT_FOUND;
}

LONG MatchNext(struct AnchorPath *anchor)
{
    (void)anchor;
    matched = 0;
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
    note(deletes, name);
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
    {"empty-name", {"", NULL}, 0, 0, RETURN_WARN, "No file to delete", "", ""},
    {"device-name", {"RAM:", NULL}, 1, 0, RETURN_FAIL, "cannot be deleted", "", ""},
    {"plain-name", {"notes", NULL}, 0, 0, RETURN_WARN, "No file to delete", "notes", ""},
    {"two-files", {"keep", "also", NULL}, 0, 1, RETURN_OK, "Deleted", "keep also", "keep also"},
    {"empty-between", {"keep", "", "also", NULL}, 0, 1, RETURN_OK, "Deleted", "keep also", "keep also"},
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
        matches[0] = 0;
        deletes[0] = 0;
        matched = 0;
        ioerr = 0;
        printf("run %s\n", tests[i].name);
        fflush(stdout);
        rc = Delete_main();
        if (rc != tests[i].expect_rc
            || strstr(captured, tests[i].expect_text) == NULL
            || strcmp(matches, tests[i].expect_matches) != 0
            || strcmp(deletes, tests[i].expect_deletes) != 0) {
            printf("FAIL %s rc=%d expect=%d matches=[%s] deletes=[%s] output=%s\n",
                   tests[i].name, rc, tests[i].expect_rc, matches, deletes, captured);
            failed++;
        } else {
            printf("PASS %s rc=%d\n", tests[i].name, rc);
        }
    }
    printf("failed=%d\n", failed);
    return failed ? 1 : 0;
}
