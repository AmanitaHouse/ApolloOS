#ifndef DOS_DOS_H
#define DOS_DOS_H

#include <stddef.h>
#include <stdint.h>

typedef char TEXT;
typedef TEXT *STRPTR;
typedef unsigned char UBYTE;
typedef unsigned short UWORD;
typedef unsigned long ULONG;
typedef long LONG;
typedef int BOOL;
typedef uintptr_t IPTR;
typedef void *BPTR;
typedef uint8_t BYTE;
typedef int16_t WORD;
typedef void VOID;

#define BNULL NULL
#define TRUE 1
#define FALSE 0

#define RETURN_OK 0
#define RETURN_WARN 5
#define RETURN_ERROR 10
#define RETURN_FAIL 20

#define OFFSET_BEGINNING (-1L)
#define OFFSET_CURRENT 0L
#define OFFSET_END 1L
#define MODE_OLDFILE 1005L

#define SIGBREAKF_CTRL_C (1L << 12)
#define SIGBREAKF_CTRL_D (1L << 13)

#define APF_ITSWILD 1
#define APF_DODIR 2
#define APF_DIDDIR 4
#define APF_DirChanged 8

#define ERROR_NO_FREE_STORE 103
#define ERROR_NO_MORE_ENTRIES 232
#define ERROR_BREAK 208

struct DateStamp {
    LONG ds_Days, ds_Minute, ds_Tick;
};

struct FileInfoBlock {
    LONG fib_DiskKey;
    LONG fib_DirEntryType;
    char fib_FileName[108];
    LONG fib_Protection;
    LONG fib_EntryType;
    LONG fib_Size;
    LONG fib_NumBlocks;
    struct DateStamp fib_Date;
    char fib_Comment[80];
};

struct AChain {
    BPTR an_Lock;
};

struct AnchorPath {
    struct AChain *ap_Current;
    LONG ap_BreakBits;
    LONG ap_FoundBreak;
    LONG ap_Flags;
    struct FileInfoBlock ap_Info;
    struct AChain ap_Chain;
};

struct RDArgs {
    LONG rd_Dummy;
};

#endif
