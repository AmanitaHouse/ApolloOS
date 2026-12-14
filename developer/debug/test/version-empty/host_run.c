/* Host execution of workbench/c/Version.c. This is not an ApolloOS runtime. */

#include "host-prefix.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

int Version_main(void);

struct ExecBase execbase;
struct ExecBase *SysBase = &execbase;

struct trial {
    const char *name;
    const char *filename;
    int heap_empty;
    int expect_rc;
};

static struct trial current;
static char *heap_empty;
static char *names[2];

static void empty_list(struct List *list)
{
    list->lh_Head = (struct Node *)&list->lh_Tail;
    list->lh_Tail = NULL;
    list->lh_TailPred = (struct Node *)&list->lh_Head;
}

struct Library *OpenLibrary(const char *name, unsigned long version)
{
    (void)name; (void)version;
    return NULL;
}
void CloseLibrary(struct Library *lib) { (void)lib; }
void Forbid(void) {}
void Permit(void) {}

void *AllocVec(unsigned long size, unsigned long flags)
{
    (void)flags;
    return calloc(1, size ? size : 1);
}
void FreeVec(void *block) { free(block); }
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
void CopyMem(const void *src, void *dst, unsigned long len) { memcpy(dst, src, len); }
void SetMem(void *dst, unsigned long value, unsigned long len)
{
    memset(dst, (int)value, len);
}

struct RDArgs *ReadArgs(const char *templ, IPTR *array, struct RDArgs *rdargs)
{
    (void)templ;
    (void)rdargs;
    memset(array, 0, 8 * sizeof(IPTR));
    names[0] = current.heap_empty ? heap_empty : (char *)current.filename;
    names[1] = NULL;
    array[0] = (IPTR)names;
    return (struct RDArgs *)1;
}
void FreeArgs(struct RDArgs *rdargs) { (void)rdargs; }
void PrintFault(LONG code, const char *header)
{
    printf("fault %ld %s\n", code, header ? header : "");
}
void Printf(const char *fmt, ...) { (void)fmt; }
void PutStr(const char *s) { (void)s; }
LONG IoErr(void) { return ERROR_OBJECT_NOT_FOUND; }
void SetIoErr(LONG code) { (void)code; }
BPTR Open(const char *name, LONG mode) { (void)name; (void)mode; return BNULL; }
void Close(BPTR file) { (void)file; }
LONG Read(BPTR file, void *buf, LONG len) { (void)file; (void)buf; (void)len; return 0; }
LONG Seek(BPTR file, LONG pos, LONG mode) { (void)file; (void)pos; (void)mode; return -1; }
BPTR LoadSeg(const char *name) { (void)name; return BNULL; }
void UnLoadSeg(BPTR seg) { (void)seg; }
struct Segment *FindSegment(char *name, struct Segment *prev, LONG system)
{
    (void)name; (void)prev; (void)system;
    return NULL;
}
int Stricmp(const char *a, const char *b) { return strcasecmp(a, b); }
LONG StrToLong(const char *s, LONG *value) { (void)s; (void)value; return 0; }
char *FilePart(const char *path) { return (char *)path; }
void RawDoFmt(const char *fmt, RAWARG data, void *putch, char *target)
{
    IPTR *args = (IPTR *)data;
    (void)putch;
    if (strcmp(fmt, "%s%s") == 0)
        sprintf(target, "%s%s", (char *)args[0], (char *)args[1]);
    else
        target[0] = 0;
}
struct DevProc *GetDeviceProc(char *name, struct DevProc *prev)
{
    (void)name; (void)prev;
    return NULL;
}
void FreeDeviceProc(struct DevProc *proc) { (void)proc; }
LONG SetVar(char *name, char *buf, LONG size, LONG flags)
{
    (void)name; (void)buf; (void)size; (void)flags;
    return 0;
}
LONG StrToDate(struct DateTime *dt) { (void)dt; return 0; }
LONG DateToStr(struct DateTime *dt) { (void)dt; return 0; }

static const struct trial tests[] = {
    {"empty", "", 1, RETURN_FAIL},
    {"volume", "RAM:", 0, RETURN_FAIL},
    {"plain", "nofile", 0, RETURN_FAIL},
};

int main(void)
{
    static APTR no_modules[1];
    int failed = 0;
    size_t i;

    no_modules[0] = NULL;
    memset(&execbase, 0, sizeof execbase);
    empty_list(&execbase.LibList);
    empty_list(&execbase.DeviceList);
    execbase.ResModules = no_modules;
    heap_empty = calloc(1, 1);

    printf("validation=host-source\n");
    printf("native-apolloos-runtime=not-executed\n");
    for (i = 0; i < sizeof tests / sizeof tests[0]; i++) {
        int rc;
        current = tests[i];
        printf("run %s\n", tests[i].name);
        fflush(stdout);
        rc = Version_main();
        if (rc != tests[i].expect_rc) {
            printf("FAIL %s rc=%d expect=%d\n", tests[i].name, rc, tests[i].expect_rc);
            failed++;
        } else {
            printf("PASS %s rc=%d\n", tests[i].name, rc);
        }
        fflush(stdout);
    }
    printf("failed=%d\n", failed);
    free(heap_empty);
    return failed ? 1 : 0;
}
