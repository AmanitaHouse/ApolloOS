#ifndef HOST_PREFIX_H
#define HOST_PREFIX_H

#define AROS_DEBUG_H
#define PROTO_EXEC_H
#define PROTO_DOS_H
#define EXEC_MEMORY_H
#define DOS_DOSEXTENS_H
#define UTILITY_TAGITEM_H

typedef unsigned long ULONG;
typedef long LONG;
typedef unsigned char UBYTE;
typedef char TEXT;
typedef TEXT *STRPTR;
typedef unsigned long IPTR;
typedef void *BPTR;
typedef void *APTR;
typedef int BOOL;

#define NULL ((void *)0)
#define BNULL NULL
#define TRUE 1
#define FALSE 0
#define DOSTRUE 1
#define RETURN_OK 0
#define RETURN_WARN 5
#define RETURN_ERROR 10
#define RETURN_FAIL 20
#define SHARED_LOCK -2
#define MEMF_ANY 0
#define FIBF_EXECUTE 2
#define CMD_INTERNAL -1
#define CMD_DISABLED -2
#define ERROR_NO_FREE_STORE 103
#define DOS_FIB 1
#define DVPF_ASSIGN 1
#define D(x)
#define BADDR(x) ((void *)(x))

struct FileInfoBlock {
    LONG fib_DirEntryType;
    ULONG fib_Protection;
};

struct Segment {
    LONG seg_UC;
};

struct CommandLineInterface {
    BPTR cli_CommandDir;
};

struct DevProc {
    BPTR dvp_Lock;
    ULONG dvp_Flags;
};

struct RDArgs { int unused; };

struct RDArgs *ReadArgs(const char *template, IPTR *args, void *rdargs);
void FreeArgs(struct RDArgs *args);
void *AllocDosObject(unsigned long type, void *tags);
void FreeDosObject(unsigned long type, void *object);
void PrintFault(LONG code, const char *header);
LONG IoErr(void);
void SetIoErr(LONG code);
LONG Printf(const char *fmt, ...);
char *FilePart(const char *path);
BPTR CurrentDir(BPTR lock);
struct DevProc *GetDeviceProc(const char *name, struct DevProc *last);
void FreeDeviceProc(struct DevProc *proc);
struct CommandLineInterface *Cli(void);
BPTR Lock(const char *name, LONG mode);
void UnLock(BPTR lock);
LONG Examine(BPTR lock, struct FileInfoBlock *fib);
void *AllocVec(unsigned long size, unsigned long flags);
void FreeVec(void *block);
LONG NameFromLock(BPTR lock, char *buf, LONG len);
struct Segment *FindSegment(const char *name, struct Segment *start, LONG system);
char *strchr(const char *s, int c);

#endif
