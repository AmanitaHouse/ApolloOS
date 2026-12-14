#ifndef HOST_PREFIX_H
#define HOST_PREFIX_H

#define DOS_DOS_H
#define PROTO_DOS_H

typedef char TEXT;
typedef unsigned long ULONG;
typedef long LONG;
typedef unsigned long IPTR;
typedef const char *CONST_STRPTR;
typedef char *STRPTR;
typedef void *BPTR;

#define NULL ((void *)0)
#define RETURN_OK 0
#define RETURN_FAIL 20
#define MODE_READWRITE 1004
#define MODE_NEWFILE 1006
#define ERROR_OBJECT_NOT_FOUND 205
#define ERROR_WRITE_PROTECTED 223

struct DateStamp {
    ULONG ds_Days;
    ULONG ds_Minute;
    ULONG ds_Tick;
};

struct RDArgs { int unused; };

struct RDArgs *ReadArgs(const char *template, IPTR *args, void *rdargs);
void FreeArgs(struct RDArgs *args);
struct DateStamp *DateStamp(struct DateStamp *stamp);
LONG SetFileDate(CONST_STRPTR name, struct DateStamp *date);
BPTR Open(STRPTR name, LONG mode);
void Close(BPTR file);
void PrintFault(LONG code, const char *header);
LONG IoErr(void);

#endif
