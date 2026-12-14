/* Host execution of workbench/c/Install.c. Not an ApolloOS runtime. */

#include "host-prefix.h"

#include <stdio.h>
#include <stdlib.h>

int Install_main(void);

static struct RDArgs rdargs;
static int have_args;
static int have_list;
static int open_result;
static int io_result;
static int close_device;
static int delete_io;
static int faults;
static int dos_disk;
static int file_open;
static int dos_error;
static char drive_name[64];
static struct DosEnvec envec;
static struct FileSysStartupMsg fssm;
static struct DeviceNode node;
static char devname[] = "\020trackdisk.device";

struct DosList *LockDosList(ULONG flags)
{
    (void)flags;
    return have_list ? (struct DosList *)1 : NULL;
}
void UnLockDosList(ULONG flags) { (void)flags; }
struct DosList *FindDosEntry(struct DosList *dl, const char *name, ULONG flags)
{
    (void)dl; (void)name; (void)flags;
    return (struct DosList *)&node;
}
LONG IsFileSystem(const char *name) { (void)name; return 1; }
void CopyMem(const void *src, void *dst, unsigned long len) { memcpy(dst, src, len); }
void *AllocVec(unsigned long size, unsigned long flags)
{
    (void)flags;
    return calloc(1, size ? size : 1);
}
void FreeVec(void *block) { free(block); }
struct MsgPort *CreateMsgPort(void) { return (struct MsgPort *)1; }
void DeleteMsgPort(struct MsgPort *port) { (void)port; }
void *CreateIORequest(struct MsgPort *port, unsigned long size)
{
    (void)port;
    return calloc(1, size);
}
void DeleteIORequest(void *req)
{
    delete_io++;
    free(req);
}
LONG OpenDevice(const char *name, LONG unit, struct IORequest *req, ULONG flags)
{
    (void)name; (void)unit; (void)req; (void)flags;
    return open_result;
}
void CloseDevice(struct IORequest *req)
{
    (void)req;
    close_device++;
}
LONG DoIO(struct IORequest *req)
{
    if (dos_disk && req->io_Data)
        ((ULONG *)req->io_Data)[0] = 0x444F5301UL;
    return io_result;
}
void Printf(const char *fmt, ...) { (void)fmt; }
void PrintFault(LONG code, const char *header)
{
    faults++;
    printf("fault %ld %s\n", code, header ? header : "");
}
struct RDArgs *ReadArgs(const char *templ, IPTR *args, struct RDArgs *rd)
{
    (void)templ; (void)rd;
    if (!have_args)
        return NULL;
    args[0] = (IPTR)drive_name;
    args[1] = 0;
    args[2] = 0;
    args[3] = 0;
    args[4] = 0;
    return &rdargs;
}
void FreeArgs(struct RDArgs *rd) { (void)rd; }
LONG IoErr(void) { return dos_error; }
BPTR Open(const char *name, LONG mode)
{
    (void)name; (void)mode;
    return file_open ? (BPTR)1 : BNULL;
}
void Close(BPTR fh) { (void)fh; }
LONG ExamineFH(BPTR fh, struct FileInfoBlock *fib) { (void)fh; (void)fib; return 0; }
LONG Read(BPTR fh, void *buf, LONG len) { (void)fh; (void)buf; (void)len; return 0; }
LONG Write(BPTR fh, const void *buf, LONG len) { (void)fh; (void)buf; (void)len; return 0; }
LONG Seek(BPTR fh, LONG pos, LONG mode) { (void)fh; (void)pos; (void)mode; return 0; }

static void prepare_device(void)
{
    memset(&envec, 0, sizeof envec);
    memset(&fssm, 0, sizeof fssm);
    memset(&node, 0, sizeof node);
    envec.de_SizeBlock = 128;
    envec.de_Surfaces = 1;
    envec.de_BlocksPerTrack = 1;
    fssm.fssm_Device = devname;
    fssm.fssm_Environ = &envec;
    node.dn_Startup = &fssm;
}

static int run_case(const char *name, const char *drive, int args_ok, int list_ok,
                     int open_rc, int io_rc, int disk, int file,
                     int ioerr, int expect_rc, int expect_close, int expect_delete)
{
    int rc;
    have_args = args_ok;
    have_list = list_ok;
    open_result = open_rc;
    io_result = io_rc;
    dos_disk = disk;
    file_open = file;
    dos_error = ioerr;
    close_device = 0;
    delete_io = 0;
    faults = 0;
    snprintf(drive_name, sizeof drive_name, "%s", drive);
    if (list_ok)
        prepare_device();
    printf("run %s\n", name);
    fflush(stdout);
    rc = Install_main();
    if (rc != expect_rc || close_device != expect_close || delete_io != expect_delete) {
        printf("FAIL %s rc=%d close=%d deleteio=%d\n",
               name, rc, close_device, delete_io);
        return 1;
    }
    printf("PASS %s rc=%d close=%d deleteio=%d\n",
           name, rc, close_device, delete_io);
    fflush(stdout);
    return 0;
}

int main(void)
{
    int failed = 0;
    printf("validation=host-source\n");
    printf("native-apolloos-runtime=not-executed\n");
    failed += run_case("no-args", "df0:", 0, 0, 0, 0, 0, 0, 116, RETURN_FAIL, 0, 0);
    failed += run_case("no-list", "df0:", 1, 0, 0, 0, 0, 0, 116, RETURN_FAIL, 0, 0);
    failed += run_case("open-fails", "df0:", 1, 1, 1, 0, 0, 0, 116, RETURN_FAIL, 0, 1);
    failed += run_case("read-fails", "df0:", 1, 1, 0, 1, 0, 0, 116, RETURN_FAIL, 1, 1);
    failed += run_case("stage-missing", "df0:", 1, 1, 0, 0, 1, 0, 205,
                       RETURN_FAIL, 1, 1);
    failed += run_case("long-name",
                       "abcdefghijabcdefghijabcdefghijab:",
                       1, 0, 0, 0, 0, 0, 210, RETURN_FAIL, 0, 0);
    printf("failed=%d\n", failed);
    return failed ? 1 : 0;
}
