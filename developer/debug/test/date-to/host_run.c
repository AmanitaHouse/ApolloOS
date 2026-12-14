/* Host execution of workbench/c/Date.c. This is not an ApolloOS runtime. */

#include "host-prefix.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int Date_main(void);

struct trial {
    const char *name;
    const char *time;
    const char *to;
    int fail_write;
    int expect_rc;
};

static struct trial current;
static struct RDArgs rdargs;
static char captured[1024];
static size_t captured_len;

struct MsgPort *CreateMsgPort(void)
{
    return (struct MsgPort *)1;
}

void DeleteMsgPort(struct MsgPort *port)
{
    (void)port;
}

void *CreateIORequest(struct MsgPort *port, unsigned long size)
{
    (void)port;
    return calloc(1, size ? size : 1);
}

void DeleteIORequest(struct IORequest *request)
{
    free(request);
}

BYTE OpenDevice(const char *name, unsigned long unit, struct IORequest *request, unsigned long flags)
{
    (void)name;
    (void)unit;
    (void)request;
    (void)flags;
    return 0;
}

void CloseDevice(struct IORequest *request)
{
    (void)request;
}

void DoIO(struct IORequest *request)
{
    (void)request;
}

struct DateStamp *DateStamp(struct DateStamp *stamp)
{
    stamp->ds_Days = 1;
    stamp->ds_Minute = 2;
    stamp->ds_Tick = 3;
    return stamp;
}

LONG StrToDate(struct DateTime *datetime)
{
    (void)datetime;
    return 1;
}

void DateToStr(struct DateTime *datetime)
{
    strcpy(datetime->dat_StrDay, "Mon");
    strcpy(datetime->dat_StrDate, "01-Jan-26");
    strcpy(datetime->dat_StrTime, "12:00:00");
}

void PutStr(const char *text)
{
    fputs(text, stdout);
}

void PrintFault(LONG code, const char *header)
{
    char buf[80];
    snprintf(buf, sizeof buf, "fault %ld %s\n", code, header ? header : "");
    if (captured_len + strlen(buf) < sizeof captured) {
        memcpy(captured + captured_len, buf, strlen(buf) + 1);
        captured_len += strlen(buf);
    }
}

struct RDArgs *ReadArgs(const char *template, IPTR *args, void *rdargs_in)
{
    (void)template;
    (void)rdargs_in;
    memset(args, 0, 4 * sizeof(IPTR));
    args[2] = (IPTR)current.time;
    args[3] = (IPTR)current.to;
    return &rdargs;
}

void FreeArgs(struct RDArgs *args)
{
    (void)args;
}

BPTR Open(const char *name, LONG mode)
{
    (void)name;
    (void)mode;
    return (BPTR)1;
}

void Close(BPTR file)
{
    (void)file;
}

LONG Write(BPTR file, const void *buffer, LONG length)
{
    (void)file;
    (void)buffer;
    return current.fail_write ? 0 : length;
}

BPTR Output(void)
{
    return (BPTR)2;
}

void CopyMem(const void *src, void *dst, unsigned long size)
{
    memcpy(dst, src, size);
}

LONG IoErr(void)
{
    return 1;
}

static const struct trial tests[] = {
    {"set-and-write-fails", "12:00:00", "RAM:now", 1, RETURN_FAIL},
    {"set-and-write-ok", "12:00:00", "RAM:now", 0, RETURN_OK},
    {"print-write-fails", NULL, "RAM:now", 1, RETURN_FAIL},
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
        printf("run %s\n", tests[i].name);
        fflush(stdout);
        rc = Date_main();
        if (rc != tests[i].expect_rc) {
            printf("FAIL %s rc=%d expect=%d output=%s\n",
                   tests[i].name, rc, tests[i].expect_rc, captured);
            failed++;
        } else {
            printf("PASS %s rc=%d\n", tests[i].name, rc);
        }
    }
    printf("failed=%d\n", failed);
    return failed ? 1 : 0;
}
