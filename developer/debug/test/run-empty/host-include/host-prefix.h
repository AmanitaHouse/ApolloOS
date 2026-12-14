#ifndef HOST_PREFIX_H
#define HOST_PREFIX_H

#include <stddef.h>
#include <string.h>

typedef unsigned long ULONG;
typedef long LONG;
typedef unsigned long IPTR;
typedef void *APTR;
typedef struct FileHandle *BPTR;
typedef int BOOL;
typedef char *STRPTR;
typedef const char *CONST_STRPTR;

#define TRUE 1
#define FALSE 0
#define NULL ((void *)0)
#define BNULL NULL
#define BADDR(x) ((void *)(x))
#define RETURN_OK 0
#define RETURN_FAIL 20
#define MEMF_ANY 0
#define MODE_OLDFILE 1005
#define SYS_ScriptInput 1
#define SYS_Input 2
#define SYS_Output 3
#define SYS_Error 4
#define SYS_CliType 5
#define CLI_RUN 2
#define TAG_DONE 0
#define D(x)

struct FileHandle { LONG fh_Pos; LONG fh_End; BPTR fh_Buf; };
struct Process { BPTR pr_CES; };
struct CommandLineInterface { BPTR cli_StandardError; };
struct TagItem { ULONG ti_Tag; IPTR ti_Data; };

#define AROS_SHA(type, abbr, name, modf, def) name
#define AROS_SHAH(type, abbr, name, modf, def, help) name
#define AROS_SHCOMMAND_INIT
#define AROS_SHCOMMAND_EXIT
extern IPTR *host_shargs;
#define SHArg(name) ((SHA_##name##_type)host_shargs[SHA_##name])
#define AROS_SH2(cmd, ver, a1, a2) AROS_SH2_EXP(cmd, ver, a1, a2)
#define AROS_SH2_EXP(cmd, ver, a1, a2) \
    enum { SHA_##a1 = 0, SHA_##a2 = 1 }; \
    typedef IPTR SHA_##a1##_type; \
    typedef char *SHA_##a2##_type; \
    int cmd##_main(void)
#define AROS_SH2H(cmd, ver, help, a1, a2) AROS_SH2(cmd, ver, a1, a2)

struct Process *FindTask(const char *name);
struct CommandLineInterface *Cli(void);
BPTR Input(void);
BPTR Output(void);
BPTR Open(const char *name, LONG mode);
BPTR OpenFromLock(BPTR lock);
BPTR DupLockFromFH(BPTR fh);
void Close(BPTR fh);
void *AllocMem(unsigned long size, unsigned long flags);
void FreeMem(void *block, unsigned long size);
void CopyMem(const void *src, void *dst, unsigned long len);
LONG SystemTagList(const char *command, struct TagItem *tags);
void PrintFault(LONG code, const char *header);
LONG IoErr(void);

#endif
