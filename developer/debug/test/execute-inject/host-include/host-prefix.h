#ifndef HOST_PREFIX_H
#define HOST_PREFIX_H

#include <stddef.h>
#include <string.h>
#include <stdarg.h>

typedef unsigned long ULONG;
typedef long LONG;
typedef unsigned long long UQUAD;
typedef unsigned long IPTR;
typedef long SIPTR;
typedef void *APTR;
typedef struct FileHandle *BPTR;
typedef int BOOL;
typedef char *STRPTR;
typedef const char *CONST_STRPTR;
typedef unsigned char UBYTE;
typedef unsigned char TEXT;
typedef char BYTE;

#define TRUE 1
#define FALSE 0
#define NULL ((void *)0)
#define BNULL NULL
#define BADDR(x) ((void *)(x))
#define RETURN_OK 0
#define RETURN_WARN 5
#define RETURN_ERROR 10
#define RETURN_FAIL 20
#define MEMF_ANY 0
#define MODE_OLDFILE 1005
#define MODE_NEWFILE 1006
#define SHARED_LOCK (-2)
#define OFFSET_BEGINNING (-1)
#define BUF_LINE 1
#define ERROR_OBJECT_IN_USE 202
#define D(x)
#define __unused

struct FileHandle {
    LONG fh_Pos;
    LONG fh_End;
    BPTR fh_Buf;
};
struct DateStamp { ULONG ds_Days; ULONG ds_Minute; ULONG ds_Tick; };
struct Window { int unused; };
struct MsgPort { int unused; };
struct Process {
    struct Window *pr_WindowPtr;
    BPTR pr_CES;
    BPTR pr_COS;
    ULONG pr_TaskNum;
};
struct CommandLineInterface {
    BPTR cli_StandardInput;
    BPTR cli_CurrentInput;
    char *cli_CommandName;
    char *cli_CommandFile;
};

#define AROS_BSTR_ADDR(s) ((char *)(s))
#define AROS_BSTR_strlen(s) ((s) ? (LONG)strlen((char *)(s)) : 0)
#define AROS_BSTR_setstrlen(s, n) ((void)(n))

#define AROS_SHA(type, abbr, name, modf, def) name
#define AROS_SHCOMMAND_INIT
#define AROS_SHCOMMAND_EXIT
extern IPTR *host_shargs;
#define SHArg(name) ((SHA_##name##_type)host_shargs[SHA_##name])
#define AROS_SH2(cmd, ver, a1, a2) AROS_SH2_EXP(cmd, ver, a1, a2)
#define AROS_SH2_EXP(cmd, ver, a1, a2) \
    enum { SHA_##a1 = 0, SHA_##a2 = 1 }; \
    typedef char *SHA_##a1##_type; \
    typedef char *SHA_##a2##_type; \
    int cmd##_main(void)

struct Process *FindTask(const char *name);
struct CommandLineInterface *Cli(void);
BPTR Input(void);
void *AllocVec(unsigned long size, unsigned long flags);
void FreeVec(void *block);
void CopyMem(const void *src, void *dst, unsigned long len);
BPTR Open(const char *name, LONG mode);
void Close(BPTR fh);
LONG IoErr(void);
void PrintFault(LONG code, const char *header);
void FPrintf(BPTR fh, const char *fmt, ...);
void VFPrintf(BPTR fh, const char *fmt, void *args);
LONG FPuts(BPTR fh, const char *s);
LONG FGetC(BPTR fh);
LONG FPutC(BPTR fh, LONG c);
void Flush(BPTR fh);
LONG SetVBuf(BPTR fh, char *buf, LONG type, LONG size);
void SelectInput(BPTR fh);
BPTR Lock(const char *name, LONG mode);
void UnLock(BPTR lock);
void DateStamp(struct DateStamp *ds);
LONG DeleteFile(const char *name);
LONG Seek(BPTR fh, LONG pos, LONG mode);
int __sprintf(char *buf, const char *fmt, ...);

#endif
