/* Host execution of workbench/c/RequestChoice.c. This is not an ApolloOS runtime. */

#include "host-prefix.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

int RequestChoice_main(void);

struct trial {
    const char *name;
    int fail_alloc;
    int have_screen;
    int choice;
    int expect_rc;
    int expect_frees;
};

static struct trial current;
static int alloc_count;
static int free_count;
static struct RDArgs rdargs;
static struct Screen screen;
static struct Window window;

struct RDArgs *ReadArgs(const char *templ, IPTR *args, struct RDArgs *rd)
{
    static const char *gadgets[] = {"OK", NULL};
    (void)templ; (void)rd;
    memset(args, 0, 4 * sizeof(IPTR));
    args[0] = (IPTR)"Title";
    args[1] = (IPTR)"Hello";
    args[2] = (IPTR)gadgets;
    return &rdargs;
}
void FreeArgs(struct RDArgs *rd) { (void)rd; }
void *AllocVec(unsigned long size, unsigned long flags)
{
    (void)flags;
    alloc_count++;
    if (current.fail_alloc && alloc_count == current.fail_alloc)
        return NULL;
    return calloc(1, size ? size : 1);
}
void FreeVec(void *block)
{
    if (block)
        free_count++;
    free(block);
}
void PrintFault(LONG code, const char *header)
{
    printf("fault %ld %s\n", code, header ? header : "");
}
void Printf(const char *fmt, ...) { (void)fmt; }
LONG IoErr(void) { return 0; }
struct Screen *LockPubScreen(UBYTE *name)
{
    (void)name;
    if (!current.have_screen)
        return NULL;
    screen.FirstWindow = &window;
    return &screen;
}
void UnlockPubScreen(UBYTE *name, struct Screen *scr) { (void)name; (void)scr; }
LONG EasyRequestArgs(struct Window *win, struct EasyStruct *es, void *id, void *args)
{
    (void)win; (void)es; (void)id; (void)args;
    return current.choice;
}

static const struct trial tests[] = {
    {"body-oom", 2, 1, 1, RETURN_FAIL, 1},
    {"no-screen", 0, 0, 1, RETURN_FAIL, 2},
    {"choice-ok", 0, 1, 1, RETURN_OK, 2},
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
        alloc_count = 0;
        free_count = 0;
        printf("run %s\n", tests[i].name);
        fflush(stdout);
        rc = RequestChoice_main();
        if (rc != tests[i].expect_rc || free_count != tests[i].expect_frees) {
            printf("FAIL %s rc=%d expect=%d frees=%d\n",
                   tests[i].name, rc, tests[i].expect_rc, free_count);
            failed++;
        } else {
            printf("PASS %s rc=%d frees=%d\n", tests[i].name, rc, free_count);
        }
        fflush(stdout);
    }
    printf("failed=%d\n", failed);
    return failed ? 1 : 0;
}
