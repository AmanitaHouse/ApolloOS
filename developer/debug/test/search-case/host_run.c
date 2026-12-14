/* Host execution of workbench/c/Search.c. This is not an ApolloOS runtime. */

#include <proto/dos.h>
#include <proto/exec.h>
#include <proto/locale.h>
#include <exec/memory.h>

enum {
    ARG_FROM,
    ARG_SEARCH,
    ARG_ALL,
    ARG_NONUM,
    ARG_QUIET,
    ARG_QUICK,
    ARG_FILE,
    ARG_PATTERN,
    ARG_CASE,
    ARG_LINES,
    ARG_COUNT
};

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

int Search_main(void);

struct trial {
    const char *name;
    const char *hay;
    const char *needle;
    int sensitive;
    int expect_match;
    int file_mode;
    const char *filename;
};

static struct trial current;
static char captured[65536];
static size_t captured_len;
static long ioerr;
static long file_pos;
extern int pattern_called;
static struct Locale host_locale;
static struct RDArgs host_rdargs;

static const char *from_list[2];

void *AllocMem(unsigned long size, unsigned long flags)
{
    void *block = malloc(size ? size : 1);
    if (block && (flags & MEMF_CLEAR))
        memset(block, 0, size);
    return block;
}

void FreeMem(void *block, unsigned long size)
{
    (void)size;
    free(block);
}

void CopyMem(const void *src, void *dst, unsigned long size)
{
    memcpy(dst, src, size);
}

unsigned long SetSignal(unsigned long newsigs, unsigned long mask)
{
    (void)newsigs;
    (void)mask;
    return 0;
}

struct Locale *OpenLocale(const char *name)
{
    (void)name;
    return &host_locale;
}

void CloseLocale(struct Locale *locale)
{
    (void)locale;
}

TEXT ConvToUpper(struct Locale *locale, TEXT ch)
{
    unsigned char c = (unsigned char)ch;
    (void)locale;
    if (c >= 'a' && c <= 'z')
        return (TEXT)(c - 'a' + 'A');
    return (TEXT)c;
}

LONG IsPrint(struct Locale *locale, ULONG ch)
{
    (void)locale;
    return ch >= 32 && ch < 127;
}

struct RDArgs *ReadArgs(const STRPTR template, IPTR *args, void *rdargs)
{
    (void)template;
    (void)rdargs;
    memset(args, 0, ARG_COUNT * sizeof(IPTR));
    from_list[0] = "hay.txt";
    from_list[1] = NULL;
    args[ARG_FROM] = (IPTR)from_list;
    args[ARG_SEARCH] = (IPTR)current.needle;
    args[ARG_CASE] = current.sensitive ? 1 : 0;
    args[ARG_FILE] = current.file_mode ? 1 : 0;
    return &host_rdargs;
}

void FreeArgs(struct RDArgs *args)
{
    (void)args;
}

LONG MatchFirst(const TEXT *pat, struct AnchorPath *anchor)
{
    (void)pat;
    memset(&anchor->ap_Info, 0, sizeof anchor->ap_Info);
    anchor->ap_Info.fib_DirEntryType = -3;
    anchor->ap_Info.fib_Size = (LONG)strlen(current.hay);
    snprintf(anchor->ap_Info.fib_FileName, sizeof anchor->ap_Info.fib_FileName,
             "%s", current.filename ? current.filename : "hay.txt");
    anchor->ap_Chain.an_Lock = (BPTR)1;
    anchor->ap_Current = &anchor->ap_Chain;
    anchor->ap_Flags = 0;
    file_pos = 0;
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

static void capture(const char *text, size_t length)
{
    if (captured_len + length >= sizeof captured)
        length = sizeof captured - captured_len - 1;
    memcpy(captured + captured_len, text, length);
    captured_len += length;
    captured[captured_len] = 0;
}

LONG Printf(const char *fmt, ...)
{
    char tmp[1024];
    va_list ap;
    int n;

    va_start(ap, fmt);
    n = vsnprintf(tmp, sizeof tmp, fmt, ap);
    va_end(ap);
    if (n < 0)
        return 0;
    capture(tmp, (size_t)n);
    return n;
}

void PutStr(const char *text)
{
    capture(text, strlen(text));
}

void WriteChars(const char *text, unsigned long length)
{
    capture(text, length);
}

BPTR CurrentDir(BPTR lock)
{
    (void)lock;
    return (BPTR)1;
}

BPTR Open(const char *name, LONG mode)
{
    (void)name;
    (void)mode;
    file_pos = 0;
    return (BPTR)1;
}

void Close(BPTR file)
{
    (void)file;
}

LONG Read(BPTR file, void *buf, LONG length)
{
    long size = (long)strlen(current.hay);
    long left;
    (void)file;
    if (file_pos >= size || length <= 0)
        return 0;
    left = size - file_pos;
    if (left > length)
        left = length;
    memcpy(buf, current.hay + file_pos, (size_t)left);
    file_pos += left;
    return left;
}

LONG Seek(BPTR file, LONG offset, LONG mode)
{
    long size = (long)strlen(current.hay);
    long old = file_pos;
    (void)file;
    if (mode == OFFSET_BEGINNING)
        file_pos = offset;
    else if (mode == OFFSET_CURRENT)
        file_pos += offset;
    else
        file_pos = size + offset;
    if (file_pos < 0)
        file_pos = 0;
    if (file_pos > size)
        file_pos = size;
    return old;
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
    fprintf(stderr, "PrintFault %ld %s\n", code, header ? header : "");
}

LONG NameFromLock(BPTR lock, TEXT *buffer, LONG length)
{
    (void)lock;
    if (length < 5)
        return 0;
    memcpy(buffer, "RAM:", 5);
    return 1;
}

LONG AddPart(TEXT *dirname, const TEXT *filename, unsigned long size)
{
    size_t used = strlen(dirname);
    size_t add = strlen(filename);
    (void)size;
    if (used + 1 + add + 1 > size)
        return 0;
    dirname[used] = '/';
    memcpy(dirname + used + 1, filename, add + 1);
    return 1;
}

static const struct trial tests[] = {
    {"case-same-lower", "needle\n", "needle", 1, 1, 0, NULL},
    {"case-upper-hay", "NEEDLE\n", "needle", 1, 0, 0, NULL},
    {"case-mixed-literal", "Needle\n", "Needle", 1, 1, 0, NULL},
    {"case-upper-both", "NEEDLE\n", "NEEDLE", 1, 1, 0, NULL},
    {"case-unterminated", "needle", "needle", 1, 1, 0, NULL},
    {"case-embedded", "xx needle yy\n", "needle", 1, 1, 0, NULL},
    {"case-kmp", "banana\n", "ana", 1, 1, 0, NULL},
    {"case-miss", "other\n", "needle", 1, 0, 0, NULL},
    {"nocase-mixed", "Needle\n", "needle", 0, 1, 0, NULL},
    {"nocase-upper", "NEEDLE\n", "needle", 0, 1, 0, NULL},
    {"nocase-lower", "needle\n", "needle", 0, 1, 0, NULL},
    {"nocase-miss", "other\n", "needle", 0, 0, 0, NULL},
    {"file-case-folded", "", "Needle", 1, 0, 1, "needle"},
    {"file-case-same", "", "Needle", 1, 1, 1, "Needle"},
    {"file-case-lower", "", "needle", 1, 1, 1, "needle"},
    {"file-nocase", "", "needle", 0, 1, 1, "Needle"},
    {"file-case-miss", "", "other", 1, 0, 1, "needle"},
    {"file-wild-question", "", "N????e", 1, 1, 1, "Needle"},
    {"file-wild-question-cross", "", "N????e", 1, 0, 1, "needle"},
    {"file-wild-question-nocase", "", "n????e", 0, 1, 1, "NEEDLE"},
    {"file-wild-hash", "", "#?e", 1, 1, 1, "Needle"},
    {"file-wild-hash-cross", "", "#?e", 1, 0, 1, "NEEDLE"},
    {"file-hash-prefix", "", "A#?", 1, 1, 1, "Apple"},
    {"file-hash-prefix-cross", "", "A#?", 1, 0, 1, "apple"},
    {"file-class", "", "[Nn]eedle", 1, 1, 1, "needle"},
    {"file-class-cross", "", "[Nn]eedle", 1, 0, 1, "NEEDLE"},
    {"file-star-literal", "", "*", 1, 0, 1, "star"},
    {"file-star-same", "", "*", 1, 1, 1, "*"},
};

int main(void)
{
    int failed = 0;
    size_t i;

    printf("validation=host-source\n");
    printf("pattern-matcher=rom/dos/patternmatching.c\n");
    printf("native-apolloos-runtime=not-executed\n");
    for (i = 0; i < sizeof tests / sizeof tests[0]; i++) {
        int rc;
        int matched;

        current = tests[i];
        captured_len = 0;
        captured[0] = 0;
        ioerr = 0;
        pattern_called = 0;
        rc = Search_main();
        matched = (rc == RETURN_OK);
        if ((!current.file_mode && pattern_called) ||
            (rc != RETURN_OK && rc != RETURN_WARN) ||
            matched != tests[i].expect_match) {
            printf("FAIL %s sensitive=%d file=%d expect=%d rc=%d matched=%d output=%s\n",
                   tests[i].name, tests[i].sensitive, tests[i].file_mode,
                   tests[i].expect_match, rc, matched, captured);
            failed++;
        } else {
            printf("PASS %s sensitive=%d matched=%d\n",
                   tests[i].name, tests[i].sensitive, matched);
        }
    }
    printf("failed=%d\n", failed);
    return failed ? 1 : 0;
}
