/* Host execution of workbench/c/Sort.c. This is not an ApolloOS runtime.
   StrnCmp compares the bytes it is given. It is not locale.library. */

#include "host-prefix.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int Sort_main(void);

struct trial {
    const char *name;
    const char *input;
    int case_on;
    const char *colstart;
    const char *expect;
};

static struct trial current;
static char captured[4096];
static size_t captured_len;
static long ioerr;
static struct Locale host_locale;
static struct RDArgs host_rdargs;
static int read_done;

void *AllocMem(unsigned long size, unsigned long flags)
{
    void *block = calloc(1, size ? size : 1);
    (void)flags;
    return block;
}

void FreeMem(void *block, unsigned long size)
{
    (void)size;
    free(block);
}

void *AllocVec(unsigned long size, unsigned long flags)
{
    return AllocMem(size, flags);
}

void FreeVec(void *block)
{
    free(block);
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

struct Locale *OpenLocale(const char *name)
{
    (void)name;
    return &host_locale;
}

struct RDArgs *ReadArgs(const char *template, IPTR *args, void *rdargs)
{
    (void)template;
    (void)rdargs;
    memset(args, 0, 5 * sizeof(IPTR));
    args[0] = (IPTR)"in.txt";
    args[1] = (IPTR)"out.txt";
    args[2] = (IPTR)current.colstart;
    args[3] = current.case_on ? 1 : 0;
    return &host_rdargs;
}

void FreeArgs(struct RDArgs *args)
{
    (void)args;
}

BPTR Lock(const char *name, LONG mode)
{
    (void)name;
    (void)mode;
    return (BPTR)1;
}

void UnLock(BPTR lock)
{
    (void)lock;
}

BPTR Open(const char *name, LONG mode)
{
    (void)name;
    (void)mode;
    return (BPTR)2;
}

BPTR OpenFromLock(BPTR lock)
{
    (void)lock;
    read_done = 0;
    return (BPTR)3;
}

void Close(BPTR file)
{
    (void)file;
}

LONG Read(BPTR file, void *buffer, LONG length)
{
    size_t size = strlen(current.input);
    (void)file;
    if (read_done || length < (LONG)size)
        return 0;
    memcpy(buffer, current.input, size);
    read_done = 1;
    return (LONG)size;
}

LONG Write(BPTR file, const void *buffer, LONG length)
{
    (void)file;
    if (length < 0)
        return -1;
    if (captured_len + (size_t)length >= sizeof captured)
        length = (LONG)(sizeof captured - captured_len - 1);
    memcpy(captured + captured_len, buffer, (size_t)length);
    captured_len += (size_t)length;
    captured[captured_len] = 0;
    return length;
}

LONG Examine(BPTR lock, struct FileInfoBlock *fib)
{
    (void)lock;
    fib->fib_Size = (LONG)strlen(current.input);
    return 1;
}

LONG IoErr(void)
{
    return ioerr;
}

void PrintFault(LONG code, const char *header)
{
    fprintf(stderr, "PrintFault %ld %s\n", code, header ? header : "");
}

void PutStr(const char *text)
{
    fputs(text, stdout);
}

LONG StrnCmp(struct Locale *locale, const UBYTE *left, const UBYTE *right,
             LONG length, ULONG type)
{
    LONG i;
    (void)locale;
    (void)type;
    for (i = 0; i < length; i++) {
        if (left[i] != right[i])
            return (LONG)left[i] - (LONG)right[i];
    }
    return 0;
}

BOOL IsUpper(struct Locale *locale, ULONG character)
{
    (void)locale;
    return character >= 'A' && character <= 'Z';
}

static const struct trial tests[] = {
    {"case-prefix", "Apricot\nApple\n", 1, NULL, "Apple\nApricot\n"},
    {"case-column", "abY\nabX\n", 1, "2", "abX\nabY\n"},
    {"case-upper-first", "banana\nBanana\n", 1, NULL, "Banana\nbanana\n"},
    {"case-letter", "b\nB\n", 1, NULL, "B\nb\n"},
    {"nocase-order", "b\na\n", 0, NULL, "a\nb\n"},
    {"unterminated-final", "b\na", 0, NULL, "a\nb\n"},
    {"empty-leading", "\nb\na\n", 0, NULL, "\na\nb\n"},
    {"empty-middle", "b\n\na\n", 0, NULL, "\na\nb\n"},
    {"empty-only", "\n", 0, NULL, "\n"},
    {"column-tab", "xxab\t\nxxab\n", 0, "3", "xxab\nxxab\t\n"},
    {"column-past", "xxabcd\nxxab", 0, "3", "xxab\nxxabcd\n"},
    {"case-span", "xxabcd\nxxab\n", 1, "3", "xxab\nxxabcd\n"},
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
        ioerr = 0;
        printf("run %s\n", tests[i].name);
        fflush(stdout);
        rc = Sort_main();
        if (rc != 0 || strcmp(captured, tests[i].expect) != 0) {
            printf("FAIL %s case=%d col=%s rc=%d output=%s expect=%s\n",
                   tests[i].name, tests[i].case_on,
                   tests[i].colstart ? tests[i].colstart : "-",
                   rc, captured, tests[i].expect);
            failed++;
        } else {
            printf("PASS %s case=%d output=%s\n",
                   tests[i].name, tests[i].case_on, captured);
        }
    }
    printf("failed=%d\n", failed);
    return failed ? 1 : 0;
}
