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
    int appeared;
    int expect_rc;
    int expect_opens;
    int expect_replaced;
};

static struct trial current;
static struct RDArgs rdargs;
static int opens;
static long open_mode;
static int replaced;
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
    /* MODE_NEWFILE deletes an existing file. MODE_READWRITE keeps it
       and creates one only when it is absent. dos.library and the RAM
       and FAT handlers implement that split. */
    if (current.appeared && mode == MODE_NEWFILE)
        replaced = 1;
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
    {"date-ok", 1, 0, 0, 0, RETURN_OK, 0, 0},
    {"missing", 0, ERROR_OBJECT_NOT_FOUND, 1, 0, RETURN_OK, 1, 0},
    {"protected", 0, ERROR_WRITE_PROTECTED, 1, 0, RETURN_FAIL, 0, 0},
    {"appeared", 0, ERROR_OBJECT_NOT_FOUND, 1, 1, RETURN_OK, 1, 0},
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
        replaced = 0;
        captured[0] = 0;
        printf("run %s\n", tests[i].name);
        fflush(stdout);
        rc = Touch_main();
        if (rc != tests[i].expect_rc || opens != tests[i].expect_opens
            || replaced != tests[i].expect_replaced
            || (opens && open_mode != MODE_READWRITE)) {
            printf("FAIL %s rc=%d expect=%d opens=%d mode=%ld replaced=%d output=%s\n",
                   tests[i].name, rc, tests[i].expect_rc, opens, open_mode, replaced, captured);
            failed++;
        } else {
            printf("PASS %s rc=%d\n", tests[i].name, rc);
        }
    }
    printf("failed=%d\n", failed);
    return failed ? 1 : 0;
}
