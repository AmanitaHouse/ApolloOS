/* Host execution of workbench/c/shellcommands/Execute.c. Not an ApolloOS runtime. */

#include "host-prefix.h"

#include <stdio.h>
#include <stdlib.h>

int Execute_main(void);

IPTR *host_shargs;

static IPTR args[2];
static int free_count;
static int setvbuf_result;
static int provide_extra;
static struct CommandLineInterface cli;
static struct Process process;
static struct FileHandle input_fh;
static struct FileHandle standard_in;
static char command_name[32];
static char extra_buf[16];
static char inject_buf[64];

struct Process *FindTask(const char *name)
{
    (void)name;
    return &process;
}
struct CommandLineInterface *Cli(void) { return &cli; }
BPTR Input(void) { return provide_extra ? &input_fh : BNULL; }
void *AllocVec(unsigned long size, unsigned long flags)
{
    (void)flags;
    return calloc(1, size ? size : 1);
}
void FreeVec(void *block)
{
    if (block)
        free_count++;
    free(block);
}
void CopyMem(const void *src, void *dst, unsigned long len) { memcpy(dst, src, len); }
BPTR Open(const char *name, LONG mode)
{
    (void)name; (void)mode;
    return (BPTR)1;
}
void Close(BPTR fh) { (void)fh; }
LONG IoErr(void) { return 0; }
void PrintFault(LONG code, const char *header)
{
    printf("fault %ld %s\n", code, header ? header : "");
}
void FPrintf(BPTR fh, const char *fmt, ...) { (void)fh; (void)fmt; }
void VFPrintf(BPTR fh, const char *fmt, void *vargs)
{
    (void)fh; (void)fmt; (void)vargs;
    printf("inject-failed\n");
}
LONG FPuts(BPTR fh, const char *s) { (void)fh; (void)s; return 0; }
LONG FGetC(BPTR fh) { (void)fh; return -1; }
LONG FPutC(BPTR fh, LONG c) { (void)fh; (void)c; return c; }
void Flush(BPTR fh) { (void)fh; }
LONG SetVBuf(BPTR fh, char *buf, LONG type, LONG size)
{
    (void)fh; (void)buf; (void)type; (void)size;
    return setvbuf_result;
}
void SelectInput(BPTR fh) { (void)fh; }
BPTR Lock(const char *name, LONG mode) { (void)name; (void)mode; return BNULL; }
void UnLock(BPTR lock) { (void)lock; }
void DateStamp(struct DateStamp *ds) { memset(ds, 0, sizeof *ds); }
LONG DeleteFile(const char *name) { (void)name; return 1; }
LONG Seek(BPTR fh, LONG pos, LONG mode) { (void)fh; (void)pos; (void)mode; return 0; }
int __sprintf(char *buf, const char *fmt, ...)
{
    (void)fmt;
    if (buf)
        buf[0] = '\0';
    return 0;
}

static void prepare(void)
{
    memset(&cli, 0, sizeof cli);
    memset(&process, 0, sizeof process);
    memset(&input_fh, 0, sizeof input_fh);
    memset(&standard_in, 0, sizeof standard_in);
    memset(command_name, 0, sizeof command_name);
    memcpy(extra_buf, "xabc", 4);
    process.pr_CES = (BPTR)1;
    cli.cli_CommandName = command_name;
    cli.cli_StandardInput = &standard_in;
    cli.cli_CurrentInput = &standard_in;
    standard_in.fh_Buf = (BPTR)inject_buf;
    input_fh.fh_Pos = 1;
    input_fh.fh_End = 4;
    input_fh.fh_Buf = (BPTR)extra_buf;
    args[0] = (IPTR)"script";
    args[1] = (IPTR)"";
    host_shargs = args;
    free_count = 0;
}

int main(void)
{
    int failed = 0;
    int rc;

    printf("validation=host-source\n");
    printf("native-apolloos-runtime=not-executed\n");

    prepare();
    provide_extra = 1;
    setvbuf_result = 1;
    printf("run inject-fails\n");
    fflush(stdout);
    rc = Execute_main();
    if (rc != RETURN_FAIL || free_count != 1) {
        printf("FAIL inject-fails rc=%d frees=%d\n", rc, free_count);
        failed++;
    } else {
        printf("PASS inject-fails rc=%d frees=%d\n", rc, free_count);
    }
    fflush(stdout);

    prepare();
    provide_extra = 1;
    setvbuf_result = 0;
    printf("run inject-ok\n");
    fflush(stdout);
    rc = Execute_main();
    if (rc != RETURN_OK || free_count != 1) {
        printf("FAIL inject-ok rc=%d frees=%d\n", rc, free_count);
        failed++;
    } else {
        printf("PASS inject-ok rc=%d frees=%d\n", rc, free_count);
    }
    fflush(stdout);

    prepare();
    provide_extra = 0;
    printf("run no-extra\n");
    fflush(stdout);
    rc = Execute_main();
    if (rc != RETURN_OK || free_count != 0) {
        printf("FAIL no-extra rc=%d frees=%d\n", rc, free_count);
        failed++;
    } else {
        printf("PASS no-extra rc=%d frees=%d\n", rc, free_count);
    }
    fflush(stdout);

    printf("failed=%d\n", failed);
    return failed ? 1 : 0;
}
