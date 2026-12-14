#ifndef HOST_PREFIX_H
#define HOST_PREFIX_H

#include <stdarg.h>
#include <stddef.h>

typedef unsigned long ULONG;
typedef long LONG;
typedef unsigned char UBYTE;
typedef unsigned long long UQUAD;
typedef unsigned long IPTR;
typedef long SIPTR;
typedef char TEXT;
typedef char *STRPTR;
typedef const char *CONST_STRPTR;
typedef void *APTR;
typedef long BPTR;
typedef int BOOL;

#define TRUE 1
#define FALSE 0
#define BNULL 0
#define DOSTRUE (-1)
#define MEMF_ANY 0
#define SHARED_LOCK (-2)
#define RETURN_OK 0
#define RETURN_WARN 5
#define RETURN_ERROR 10
#define RETURN_FAIL 20
#define ERROR_NO_FREE_STORE 103
#define ERROR_REQUIRED_ARG_MISSING 116
#define ERROR_ACTION_NOT_KNOWN 209
#define ERROR_BREAK 304
#define MAX_MULTIARGS 128
#define TAG_END 0
#define OC_Version 1
#define LDF_READ 1
#define LDF_DEVICES 2
#define LDF_VOLUMES 4
#define LDF_ASSIGNS 8
#define DLT_DEVICE 0
#define DLT_DIRECTORY 1
#define DLT_VOLUME 2
#define ACTION_DISK_INFO 25
#define DTF_SUBST 1
#define FORMAT_DOS 0
#define LEN_DATSTRING 16
#define ID_WRITE_PROTECTED 80
#define ID_VALIDATING 81
#define ID_VALIDATED 82
#define ID_NO_DISK_PRESENT (-1L)

#ifndef AROS_MAKE_ID
#define AROS_MAKE_ID(a,b,c,d) \
    ((unsigned long)(((unsigned long)(unsigned char)(a) << 24) | \
                     ((unsigned long)(unsigned char)(b) << 16) | \
                     ((unsigned long)(unsigned char)(c) << 8) | \
                     (unsigned long)(unsigned char)(d)))
#endif

#include <dos/filesystemids.h>

#define ID_UNREADABLE_DISK AROS_MAKE_ID('B','A','D',0)
#define ID_DOS_DISK        AROS_MAKE_ID('D','O','S',0)
#define ID_FFS_DISK        AROS_MAKE_ID('D','O','S',1)
#define ID_INTER_DOS_DISK  AROS_MAKE_ID('D','O','S',2)
#define ID_INTER_FFS_DISK  AROS_MAKE_ID('D','O','S',3)
#define ID_FASTDIR_DOS_DISK AROS_MAKE_ID('D','O','S',4)
#define ID_FASTDIR_FFS_DISK AROS_MAKE_ID('D','O','S',5)
#define ID_NOT_REALLY_DOS  AROS_MAKE_ID('N','D','O','S')
#define ID_MSDOS_DISK      AROS_MAKE_ID('M','S','D',0)

#define AROS_LONG2BE(x) ((ULONG)(x))
#define BADDR(x) ((void *)(unsigned long)(x))
#define MKBADDR(x) ((SIPTR)(unsigned long)(x))
#define UMult32(a,b) ((ULONG)(a) * (ULONG)(b))
#define UDivMod32(a,b) ((ULONG)(a) / (ULONG)(b))

#if !DEBUG
#define D(x)
#else
#define D(x) x
#endif

#define AROS_SLOWSTACKFORMAT_PRE_USING(lastarg, fmt) \
    va_list _asf; va_start(_asf, lastarg);
#define AROS_SLOWSTACKFORMAT_ARG(lastarg) (_asf)
#define AROS_SLOWSTACKFORMAT_POST(lastarg) va_end(_asf);

typedef void *HOOKFUNC;

struct Node { char *ln_Name; };
struct Task { struct Node tc_Node; };
struct MsgPort { struct Task *mp_SigTask; };
struct DateStamp { ULONG ds_Days; ULONG ds_Minute; ULONG ds_Tick; };
struct AssignList { BPTR al_Lock; struct AssignList *al_Next; };
struct FileLock { struct MsgPort *fl_Task; };
struct FileSysStartupMsg { BPTR fssm_Environ; };
struct DosEnvec { ULONG de_TableSize; ULONG de_DosType; };
struct DeviceList { LONG dl_Type; struct DateStamp dl_VolumeDate; };
struct DosList {
    LONG dol_Type;
    struct MsgPort *dol_Task;
    char *dol_Name;
    BPTR dol_Lock;
    union {
        struct { struct AssignList *dol_List; } dol_assign;
        struct { BPTR dol_Startup; } dol_handler;
    } dol_misc;
};
struct InfoData {
    LONG id_NumSoftErrors;
    LONG id_DiskType;
    LONG id_DiskState;
    ULONG id_NumBlocks;
    ULONG id_NumBlocksUsed;
    ULONG id_BytesPerBlock;
    BPTR id_VolumeNode;
};
struct RDArgs { int unused; };
struct Window { int unused; };
struct Process { APTR pr_WindowPtr; };
struct Locale { int unused; };
struct Catalog { int unused; };
struct TagItem { ULONG ti_Tag; IPTR ti_Data; };
struct Hook { HOOKFUNC h_SubEntry; APTR h_Data; };
struct DateTime {
    struct DateStamp dat_Stamp;
    UBYTE dat_Format;
    UBYTE dat_Flags;
    STRPTR dat_StrDay;
    STRPTR dat_StrDate;
    STRPTR dat_StrTime;
};

struct Catalog *OpenCatalogA(struct Locale *loc, const char *name, struct TagItem *tags);
struct Locale *OpenLocale(const char *name);
void CloseLocale(struct Locale *loc);
void CloseCatalog(struct Catalog *cat);
const char *GetCatalogStr(struct Catalog *cat, unsigned long id, const char *def);
void *AllocVec(unsigned long size, unsigned long flags);
void FreeVec(void *block);
void *CreatePool(unsigned long flags, unsigned long puddle, unsigned long thresh);
void DeletePool(void *pool);
void *AllocPooled(void *pool, unsigned long size);
void PrintFault(LONG code, const char *header);
struct RDArgs *ReadArgs(const char *templ, IPTR *args, struct RDArgs *rdargs);
void FreeArgs(struct RDArgs *rdargs);
LONG ParsePatternNoCase(const char *src, char *dest, LONG len);
LONG MatchPatternNoCase(const char *pat, const char *str);
struct Process *FindTask(const char *name);
struct DosList *LockDosList(unsigned long flags);
struct DosList *NextDosEntry(struct DosList *dl, unsigned long flags);
void UnLockDosList(unsigned long flags);
int __sprintf(char *buf, const char *fmt, ...);
void PutStr(const char *s);
void Printf(const char *fmt, ...);
void VPrintf(const char *fmt, va_list args);
LONG IoErr(void);
void SetIoErr(LONG code);
LONG IsFileSystem(const char *name);
BPTR Lock(const char *name, LONG mode);
void UnLock(BPTR lock);
LONG Info(BPTR lock, struct InfoData *id);
LONG NameFromLock(BPTR lock, char *buf, LONG len);
LONG GetVar(const char *name, char *buf, LONG size, LONG flags);
LONG DateToStr(struct DateTime *dt);
int Stricmp(const char *a, const char *b);
int Strnicmp(const char *a, const char *b, long n);
void FormatDate(struct Locale *loc, const char *fmt, struct DateStamp *ds, struct Hook *hook);
LONG DoPkt(struct MsgPort *port, LONG action, SIPTR a, SIPTR b, SIPTR c, SIPTR d, SIPTR e);
void CopyMem(const void *src, void *dst, unsigned long len);

#endif
