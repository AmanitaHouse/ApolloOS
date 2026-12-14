/* Host execution of workbench/c/Info.c. This is not an ApolloOS runtime. */

#include "host-prefix.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

int Info_main(void);

struct trial {
    const char *name;
    int alloc_ok;
    int pool_ok;
    int args_ok;
    int with_devs;
    int expect_rc;
    int expect_freevec;
    int expect_deletepool;
    int expect_faults;
};

static struct trial current;
static int freevec_count;
static int deletepool_count;
static int fault_count;
static struct Process proc;

struct Catalog *OpenCatalogA(struct Locale *loc, const char *name, struct TagItem *tags)
{
    (void)loc; (void)name; (void)tags;
    return NULL;
}
struct Locale *OpenLocale(const char *name) { (void)name; return NULL; }
void CloseLocale(struct Locale *loc) { (void)loc; }
void CloseCatalog(struct Catalog *cat) { (void)cat; }
const char *GetCatalogStr(struct Catalog *cat, unsigned long id, const char *def)
{
    (void)cat; (void)id;
    return def;
}

void *AllocVec(unsigned long size, unsigned long flags)
{
    (void)flags;
    if (!current.alloc_ok)
        return NULL;
    return calloc(1, size ? size : 1);
}

void FreeVec(void *block)
{
    freevec_count++;
    free(block);
}

void *CreatePool(unsigned long flags, unsigned long puddle, unsigned long thresh)
{
    (void)flags; (void)puddle; (void)thresh;
    return current.pool_ok ? (void *)1 : NULL;
}

void DeletePool(void *pool)
{
    (void)pool;
    deletepool_count++;
}

void *AllocPooled(void *pool, unsigned long size)
{
    (void)pool; (void)size;
    return NULL;
}

void PrintFault(LONG code, const char *header)
{
    (void)header;
    fault_count++;
    printf("fault %ld\n", code);
}

struct RDArgs *ReadArgs(const char *templ, IPTR *args, struct RDArgs *rdargs)
{
    (void)templ; (void)rdargs;
    if (args != NULL) {
        static const char *one[] = {"DH0:", NULL};
        args[0] = FALSE;
        args[1] = FALSE;
        args[2] = FALSE;
        args[3] = FALSE;
        args[4] = current.with_devs ? (IPTR)one : 0;
    }
    return current.args_ok ? (struct RDArgs *)1 : NULL;
}

void FreeArgs(struct RDArgs *rdargs) { (void)rdargs; }
LONG ParsePatternNoCase(const char *src, char *dest, LONG len)
{
    (void)src; (void)dest; (void)len;
    return 0;
}
LONG MatchPatternNoCase(const char *pat, const char *str)
{
    (void)pat; (void)str;
    return 0;
}
struct Process *FindTask(const char *name)
{
    (void)name;
    proc.pr_WindowPtr = NULL;
    return &proc;
}
struct DosList *LockDosList(unsigned long flags) { (void)flags; return NULL; }
struct DosList *NextDosEntry(struct DosList *dl, unsigned long flags)
{
    (void)dl; (void)flags;
    return NULL;
}
void UnLockDosList(unsigned long flags) { (void)flags; }
int __sprintf(char *buf, const char *fmt, ...)
{
    va_list ap;
    int n;
    va_start(ap, fmt);
    n = vsnprintf(buf, 64, fmt, ap);
    va_end(ap);
    return n;
}
void PutStr(const char *s) { (void)s; }
void Printf(const char *fmt, ...) { (void)fmt; }
void VPrintf(const char *fmt, va_list args) { (void)fmt; (void)args; }
LONG IoErr(void) { return ERROR_REQUIRED_ARG_MISSING; }
void SetIoErr(LONG code) { (void)code; }
LONG IsFileSystem(const char *name) { (void)name; return 0; }
BPTR Lock(const char *name, LONG mode) { (void)name; (void)mode; return BNULL; }
void UnLock(BPTR lock) { (void)lock; }
LONG Info(BPTR lock, struct InfoData *id) { (void)lock; (void)id; return 0; }
LONG NameFromLock(BPTR lock, char *buf, LONG len)
{
    (void)lock; (void)buf; (void)len;
    return 0;
}
LONG GetVar(const char *name, char *buf, LONG size, LONG flags)
{
    (void)name; (void)buf; (void)size; (void)flags;
    return 0;
}
LONG DateToStr(struct DateTime *dt) { (void)dt; return 0; }
int Stricmp(const char *a, const char *b) { return strcasecmp(a, b); }
int Strnicmp(const char *a, const char *b, long n) { return strncasecmp(a, b, (size_t)n); }
void FormatDate(struct Locale *loc, const char *fmt, struct DateStamp *ds, struct Hook *hook)
{
    (void)loc; (void)fmt; (void)ds; (void)hook;
}
LONG DoPkt(struct MsgPort *port, LONG action, SIPTR a, SIPTR b, SIPTR c, SIPTR d, SIPTR e)
{
    (void)port; (void)action; (void)a; (void)b; (void)c; (void)d; (void)e;
    return 0;
}
void CopyMem(const void *src, void *dst, unsigned long len) { memcpy(dst, src, len); }

static const struct trial tests[] = {
    {"no-store", 0, 1, 1, 0, RETURN_FAIL, 0, 0, 1},
    {"no-pool", 1, 0, 1, 0, RETURN_FAIL, 1, 0, 1},
    {"no-args", 1, 1, 0, 0, RETURN_FAIL, 1, 1, 1},
    {"empty-list", 1, 1, 1, 0, RETURN_OK, 1, 1, 0},
    {"scan-fails", 1, 1, 1, 1, RETURN_FAIL, 1, 1, 1},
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
        freevec_count = 0;
        deletepool_count = 0;
        fault_count = 0;
        printf("run %s\n", tests[i].name);
        fflush(stdout);
        rc = Info_main();
        if (rc != tests[i].expect_rc || freevec_count != tests[i].expect_freevec
            || deletepool_count != tests[i].expect_deletepool
            || fault_count != tests[i].expect_faults) {
            printf("FAIL %s rc=%d expect=%d freevec=%d deletepool=%d faults=%d\n",
                   tests[i].name, rc, tests[i].expect_rc,
                   freevec_count, deletepool_count, fault_count);
            failed++;
        } else {
            printf("PASS %s rc=%d freevec=%d deletepool=%d faults=%d\n",
                   tests[i].name, rc, freevec_count, deletepool_count, fault_count);
        }
        fflush(stdout);
    }
    printf("failed=%d\n", failed);
    return failed ? 1 : 0;
}
