#ifndef HOST_PREFIX_H
#define HOST_PREFIX_H

typedef unsigned long ULONG;
typedef long LONG;
typedef unsigned char UBYTE;
typedef char BYTE;
typedef char TEXT;
typedef TEXT *STRPTR;
typedef const TEXT *CONST_STRPTR;
typedef unsigned long IPTR;
typedef long SIPTR;
typedef void *APTR;
typedef void *BPTR;
typedef int BOOL;

#define NULL ((void *)0)
#define TRUE 1
#define FALSE 0
#define RETURN_OK 0
#define RETURN_WARN 5
#define RETURN_ERROR 10
#define RETURN_FAIL 20
#define MEMF_PUBLIC 0
#define MEMF_ANY 0
#define MEMF_CLEAR 0
#define SHARED_LOCK 1
#define ACCESS_READ 0
#define MODE_OLDFILE 1005
#define MODE_NEWFILE 1006
#define SIGBREAKF_CTRL_C (1L << 12)
#define DOS_RDARGS 1
#define DOS_FIB 2
#define LINK_SOFT 1
#define LINK_HARD 0
#define ST_SOFTLINK 3
#define APF_DODIR 1
#define APF_DIDDIR 2
#define APF_DOWILD 4
#define APF_ITSWILD 8
#define FIBF_ARCHIVE 16
#define ERROR_TOO_MANY_ARGS 120
#define ERROR_BAD_TEMPLATE 114
#define ERROR_BREAK 304
#define ERROR_NO_FREE_STORE 103
#define ERROR_OBJECT_EXISTS 203
#define ERROR_OBJECT_WRONG_TYPE 212
#define ERROR_INVALID_LOCK 211
#define ERROR_OBJECT_NOT_FOUND 205
#define ERROR_NO_MORE_ENTRIES 232

struct DateStamp {
    ULONG ds_Days;
    ULONG ds_Minute;
    ULONG ds_Tick;
};

struct FileInfoBlock {
    LONG fib_DirEntryType;
    ULONG fib_Protection;
    ULONG fib_Size;
    struct DateStamp fib_Date;
    char fib_FileName[108];
    char fib_Comment[80];
};

struct AChain {
    BPTR an_Lock;
};

struct AnchorPath {
    struct AChain *ap_Current;
    struct FileInfoBlock ap_Info;
    LONG ap_Flags;
    LONG ap_Strlen;
    LONG ap_BreakBits;
    LONG ap_FoundBreak;
    char ap_Buf[2048];
};

struct MsgPort { int unused; };
struct Message { struct MsgPort *mn_ReplyPort; };
struct Process {
    BPTR pr_CLI;
    struct MsgPort pr_MsgPort;
    APTR pr_WindowPtr;
};
struct ExecBase { int unused; };
struct Library { int unused; };
struct DosLibrary { int unused; };
struct RDArgs { STRPTR RDA_ExtHelp; };
struct DevProc { struct MsgPort *dvp_Port; };

extern struct ExecBase *SysBase;

struct Process *FindTask(const char *name);
void *AllocVec(unsigned long size, unsigned long flags);
void FreeVec(void *block);
LONG StrToLong(char *string, LONG *value);
void WaitPort(struct MsgPort *port);
void Forbid(void);
void ReplyMsg(struct Message *msg);
struct Message *GetMsg(struct MsgPort *port);
struct Library *OpenLibrary(const char *name, unsigned long version);
void CloseLibrary(struct Library *lib);
void *AllocMem(unsigned long size, unsigned long flags);
void FreeMem(void *block, unsigned long size);
void *AllocDosObject(unsigned long type, void *tags);
void FreeDosObject(unsigned long type, void *object);
struct RDArgs *ReadArgs(const char *template, IPTR *args, struct RDArgs *rdargs);
void FreeArgs(struct RDArgs *args);
BPTR Open(const char *name, LONG mode);
void Close(BPTR file);
LONG Read(BPTR file, void *buf, LONG len);
LONG Write(BPTR file, const void *buf, LONG len);
BPTR Lock(const char *name, LONG mode);
void UnLock(BPTR lock);
LONG DeleteFile(const char *name);
LONG SetProtection(const char *name, LONG mask);
LONG Examine(BPTR lock, struct FileInfoBlock *fib);
LONG ExamineFH(BPTR file, struct FileInfoBlock *fib);
BPTR ParentDir(BPTR lock);
BPTR CreateDir(const char *name);
LONG NameFromLock(BPTR lock, char *buf, LONG len);
LONG AddPart(char *dirname, const char *filename, unsigned long size);
LONG SameLock(BPTR l1, BPTR l2);
LONG SameDevice(BPTR l1, BPTR l2);
BPTR CurrentDir(BPTR lock);
LONG ParsePattern(const char *src, char *dest, LONG len);
LONG ParsePatternNoCase(const char *src, char *dest, LONG len);
LONG MatchPatternNoCase(const char *pat, const char *str);
LONG IsFileSystem(const char *name);
void SetIoErr(LONG code);
LONG IoErr(void);
void PrintFault(LONG code, const char *header);
LONG Printf(const char *fmt, ...);
void PutStr(const char *text);
void Flush(BPTR file);
BPTR Output(void);
LONG SetFileDate(const char *name, struct DateStamp *date);
LONG SetComment(const char *name, const char *comment);
LONG MakeLink(const char *name, SIPTR dest, LONG soft);
LONG ReadLink(struct MsgPort *port, BPTR lock, const char *name, char *buf, unsigned long size);
struct DevProc *GetDeviceProc(const char *name, struct DevProc *last);
void FreeDeviceProc(struct DevProc *proc);
char *FilePart(const char *path);
char *PathPart(const char *path);
void CopyMem(const void *src, void *dst, unsigned long size);
unsigned long SetSignal(unsigned long newsigs, unsigned long mask);
LONG MatchFirst(const char *pat, struct AnchorPath *anchor);
LONG MatchNext(struct AnchorPath *anchor);
void MatchEnd(struct AnchorPath *anchor);
LONG Rename(const char *from, const char *to);
void VPrintf(const char *fmt, void *args);

#endif
