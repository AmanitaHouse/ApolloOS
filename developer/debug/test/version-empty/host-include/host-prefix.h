#ifndef HOST_PREFIX_H
#define HOST_PREFIX_H

#include <stddef.h>
#include <stdarg.h>

typedef unsigned long ULONG;
typedef long LONG;
typedef unsigned short UWORD;
typedef short WORD;
typedef unsigned char UBYTE;
typedef char BYTE;
typedef unsigned long long UQUAD;
typedef unsigned long IPTR;
typedef long SIPTR;
typedef char TEXT;
typedef char *STRPTR;
typedef const char *CONST_STRPTR;
typedef void *APTR;
typedef long BPTR;
typedef int BOOL;
typedef void *RAWARG;

#define TRUE 1
#define FALSE 0
#define BNULL 0
#define MEMF_ANY 0
#define MEMF_PUBLIC 0
#define MEMF_CLEAR 0
#define RETURN_OK 0
#define RETURN_WARN 5
#define RETURN_ERROR 10
#define RETURN_FAIL 20
#define ERROR_NO_FREE_STORE 103
#define ERROR_OBJECT_NOT_FOUND 205
#define ERROR_OBJECT_WRONG_TYPE 212
#define MODE_OLDFILE 1005
#define MODE_NEWFILE 1006
#define OFFSET_BEGINNING -1
#define CMD_INTERNAL 1
#define CMD_DISABLED 2
#define DLT_DEVICE 0
#define GVF_LOCAL_ONLY 1
#define LV_VAR 2
#define EM_ARM 40
#define EM_68K 4
#define EM_386 3
#define EM_PPC 20
#define EM_X86_64 62
#define ELF_CPU_ARMv7EM 13
#define NT_LIBRARY 9
#define NT_DEVICE 3
#define RTC_MATCHWORD 0x4AFC
#define EI_DATA 5
#define ELFDATA2LSB 1
#define ELFDATA2MSB 2
#define ATTR_VERSION_CURRENT 0x41
#define Tag_File 1
#define Tag_CPU_raw_name 4
#define Tag_CPU_name 5
#define Tag_compatibility 32
#define Tag_also_compatible_with 65
#define Tag_conformance 67
#define Tag_CPU_arch 6
#define Tag_FP_arch 10
#define SHT_ARM_ATTRIBUTES 0x70000003
#define FORMAT_DOS 0
#define FORMAT_CDN 1
#define FORMAT_DEF 2
#define LEN_DATSTRING 16
#define BADDR(x) ((void *)(unsigned long)(x))
#define AROS_LE2WORD(x) ((UWORD)(x))
#define AROS_BE2WORD(x) ((UWORD)(x))
#define AROS_LE2LONG(x) ((ULONG)(x))
#define AROS_BE2LONG(x) ((ULONG)(x))

#define ForeachNode(list, node) \
    for ((node) = (void *)((list)->lh_Head); \
         ((struct Node *)(node))->ln_Succ; \
         (node) = (void *)((struct Node *)(node))->ln_Succ)

#define D(x)
#define RT_Exit()
#define bug(...)

struct Node {
    struct Node *ln_Succ;
    struct Node *ln_Pred;
    UBYTE ln_Type;
    BYTE ln_Pri;
    char *ln_Name;
};
struct List {
    struct Node *lh_Head;
    struct Node *lh_Tail;
    struct Node *lh_TailPred;
    UBYTE lh_Type;
};
struct Library {
    struct Node lib_Node;
    UWORD lib_Version;
    UWORD lib_Revision;
    char *lib_IdString;
};
struct ExecBase {
    struct Library LibNode;
    UWORD SoftVer;
    struct List LibList;
    struct List DeviceList;
    APTR *ResModules;
};
struct Resident {
    UWORD rt_MatchWord;
    struct Resident *rt_MatchTag;
    UWORD rt_Version;
    char *rt_Name;
    char *rt_IdString;
    UWORD rt_Type;
};
struct Segment {
    UWORD seg_UC;
    BPTR seg_Seg;
};
struct DosList {
    LONG dol_Type;
    union {
        struct { BPTR dol_SegList; } dol_handler;
    } dol_misc;
};
struct DevProc {
    struct DosList *dvp_DevNode;
};
struct RDArgs { int unused; };
struct DateStamp { ULONG ds_Days; ULONG ds_Minute; ULONG ds_Tick; };
struct DateTime {
    struct DateStamp dat_Stamp;
    UBYTE dat_Format;
    UBYTE dat_Flags;
    STRPTR dat_StrDay;
    STRPTR dat_StrDate;
    STRPTR dat_StrTime;
};
struct elfheader {
    unsigned char ident[16];
    UWORD machine;
    UWORD shnum;
    UWORD shentsize;
    ULONG shoff;
};
struct sheader {
    ULONG type;
    ULONG offset;
    ULONG size;
};
struct attrs_section {
    ULONG size;
    char vendor[8];
};
struct attrs_subsection {
    ULONG size;
    UBYTE tag;
};

extern struct ExecBase *SysBase;

struct Library *OpenLibrary(const char *name, unsigned long version);
void CloseLibrary(struct Library *lib);
void Forbid(void);
void Permit(void);
void *AllocVec(unsigned long size, unsigned long flags);
void FreeVec(void *block);
void *AllocMem(unsigned long size, unsigned long flags);
void FreeMem(void *block, unsigned long size);
struct RDArgs *ReadArgs(const char *templ, IPTR *array, struct RDArgs *rdargs);
void FreeArgs(struct RDArgs *rdargs);
void PrintFault(LONG code, const char *header);
void Printf(const char *fmt, ...);
void PutStr(const char *s);
LONG IoErr(void);
void SetIoErr(LONG code);
BPTR Open(const char *name, LONG mode);
void Close(BPTR file);
LONG Read(BPTR file, void *buf, LONG len);
LONG Seek(BPTR file, LONG pos, LONG mode);
BPTR LoadSeg(const char *name);
void UnLoadSeg(BPTR seg);
struct Segment *FindSegment(char *name, struct Segment *prev, LONG system);
int Stricmp(const char *a, const char *b);
LONG StrToLong(const char *s, LONG *value);
char *FilePart(const char *path);
void RawDoFmt(const char *fmt, RAWARG data, void *putch, char *target);
#define RAWFMTFUNC_STRING ((void *)1)
struct DevProc *GetDeviceProc(char *name, struct DevProc *prev);
void FreeDeviceProc(struct DevProc *proc);
LONG SetVar(char *name, char *buf, LONG size, LONG flags);
void CopyMem(const void *src, void *dst, unsigned long len);
void SetMem(void *dst, unsigned long value, unsigned long len);
LONG StrToDate(struct DateTime *dt);
LONG DateToStr(struct DateTime *dt);

#endif
