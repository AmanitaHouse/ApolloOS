/* Host execution of workbench/c/Touch.c. This is not an ApolloOS runtime. */

#include "host-prefix.h"

#include <stdio.h>
#include <string.h>

int Touch_main(void);

struct trial {
    const char *name;
    int date_ok;
    long ioerr;
    int open_ok;
    int expect_rc;
    int expect_opens;
};

static struct trial current;
static struct RDArgs rdargs;
static int opens;
static long open_mode;
static char captured[256];

struct RDArgs *ReadArgs(const char *template, IPTR *args, void *rdargs_in)
{
    (void)template;
    (void)rdargs_in;
    args[0] = (IPTR)"notes";
    return &rdargs;
}

void FreeArgs(struct RDArgs *args)
{
    (void)args;
}

struct DateStamp *DateStamp(struct DateStamp *stamp)
{
    stamp->ds_Days = 1;
    stamp->ds_Minute = 2;
    stamp->ds_Tick = 3;
    return stamp;
}

LONG SetFileDate(CONST_STRPTR name, struct DateStamp *date)
{
    (void)name;
    (void)date;
    return current.date_ok;
}

BPTR Open(STRPTR name, LONG mode)
{
    (void)name;
    opens++;
    open_mode = mode;
    return current.open_ok ? (BPTR)1 : NULL;
}

void Close(BPTR file)
{
    (void)file;
}

void PrintFault(LONG code, const char *header)
{
    (void)header;
    snprintf(captured, sizeof captured, "fault %ld", code);
}

LONG IoErr(void)
{
    return current.ioerr;
}

static const struct trial tests[] = {
    {"date-ok", 1, 0, 0, RETURN_OK, 0},
    {"missing", 0, ERROR_OBJECT_NOT_FOUND, 1, RETURN_OK, 1},
    {"protected", 0, ERROR_WRITE_PROTECTED, 1, RETURN_FAIL, 0},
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
        opens = 0;
        open_mode = 0;
        captured[0] = 0;
        printf("run %s\n", tests[i].name);
        fflush(stdout);
        rc = Touch_main();
        if (rc != tests[i].expect_rc || opens != tests[i].expect_opens
            || (opens && open_mode != MODE_NEWFILE)) {
            printf("FAIL %s rc=%d expect=%d opens=%d mode=%ld output=%s\n",
                   tests[i].name, rc, tests[i].expect_rc, opens, open_mode, captured);
            failed++;
        } else {
            printf("PASS %s rc=%d\n", tests[i].name, rc);
        }
    }
    printf("failed=%d\n", failed);
    return failed ? 1 : 0;
}
