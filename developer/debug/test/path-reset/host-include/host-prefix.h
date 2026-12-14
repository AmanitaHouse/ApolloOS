#ifndef HOST_PREFIX_H
#define HOST_PREFIX_H

#include <stddef.h>
#include <string.h>

typedef unsigned char UBYTE;
typedef unsigned long ULONG;
typedef long LONG;
typedef unsigned long IPTR;
typedef void *APTR;
typedef void *BPTR;
typedef int BOOL;
typedef char *STRPTR;
typedef const char *CONST_STRPTR;

#define TRUE 1
#define FALSE 0
#define NULL ((void *)0)
#define BNULL NULL
#define BADDR(x) ((void *)(x))
#define MKBADDR(x) (x)
#define RETURN_OK 0
#define RETURN_ERROR 10
#define RETURN_FAIL 20
#define MEMF_ANY 0
#define SHARED_LOCK (-2)
#define ACCESS_READ (-2)
#define LOCK_SAME 0
#define ST_ROOT 1
#define ST_SOFTLINK 3
#define ST_LINKDIR 4
#define ERROR_OBJECT_WRONG_TYPE 212
#define DOS_FIB 1
#define ERROR_SCRIPT_ONLY 10001
#define D(x)

struct CommandLineInterface { BPTR cli_CommandDir; };
struct FileInfoBlock { LONG fib_EntryType; };
struct ExecBase { int unused; };
struct DosLibrary { int unused; };

#define AROS_SHA(type, abbr, name, modf, def) name
#define AROS_SHCOMMAND_INIT
#define AROS_SHCOMMAND_EXIT
extern IPTR *host_shargs;
#define SHArg(name) (*(SHA_##name##_type *)&host_shargs[SHA_##name])
#define AROS_SH7(c, v, a1, a2, a3, a4, a5, a6, a7) \
    AROS_SH7_EXP(c, v, a1, a2, a3, a4, a5, a6, a7)
#define AROS_SH7_EXP(c, v, a1, a2, a3, a4, a5, a6, a7) \
    enum { SHA_##a1 = 0, SHA_##a2, SHA_##a3, SHA_##a4, SHA_##a5, SHA_##a6, SHA_##a7 }; \
    typedef STRPTR *SHA_##a1##_type; \
    typedef IPTR SHA_##a2##_type; \
    typedef IPTR SHA_##a3##_type; \
    typedef IPTR SHA_##a4##_type; \
    typedef IPTR SHA_##a5##_type; \
    typedef IPTR SHA_##a6##_type; \
    typedef IPTR SHA_##a7##_type; \
    int c##_main(void)

extern struct ExecBase *SysBase;
extern struct DosLibrary *DOSBase;

struct CommandLineInterface *Cli(void);
void *AllocVec(unsigned long size, unsigned long flags);
void FreeVec(void *block);
BPTR Lock(const char *name, LONG mode);
void UnLock(BPTR lock);
LONG SameLock(BPTR a, BPTR b);
LONG NameFromLock(BPTR lock, char *buf, LONG len);
void PutStr(const char *s);
void PrintFault(LONG code, const char *header);
LONG IoErr(void);
void *AllocDosObject(LONG type, const void *tags);
void FreeDosObject(LONG type, void *obj);
LONG Examine(BPTR lock, struct FileInfoBlock *fib);
BPTR DupLock(BPTR lock);
BPTR OpenFromLock(BPTR lock);
void Close(BPTR fh);

#endif
