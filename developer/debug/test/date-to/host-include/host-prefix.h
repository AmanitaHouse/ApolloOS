#ifndef HOST_PREFIX_H
#define HOST_PREFIX_H

#define PROTO_EXEC_H
#define PROTO_DOS_H
#define EXEC_ERRORS_H
#define EXEC_IO_H
#define DOS_DOS_H
#define DOS_DATETIME_H
#define DEVICES_TIMER_H

typedef unsigned long ULONG;
typedef long LONG;
typedef unsigned char UBYTE;
typedef char BYTE;
typedef short WORD;
typedef char TEXT;
typedef TEXT *STRPTR;
typedef unsigned long IPTR;
typedef void *BPTR;

#define NULL ((void *)0)
#define BNULL NULL
#define RETURN_OK 0
#define RETURN_FAIL 20
#define MODE_NEWFILE 1006
#define TICKS_PER_SECOND 50
#define FORMAT_DOS 0
#define DTF_FUTURE 1
#define TIMERNAME "timer.device"
#define UNIT_VBLANK 1
#define TR_SETSYSTIME 11
#define IOF_QUICK 1
#define LEN_DATSTRING 16

struct DateStamp {
    ULONG ds_Days;
    ULONG ds_Minute;
    ULONG ds_Tick;
};

struct DateTime {
    struct DateStamp dat_Stamp;
    UBYTE dat_Format;
    UBYTE dat_Flags;
    STRPTR dat_StrDay;
    STRPTR dat_StrDate;
    STRPTR dat_StrTime;
};

struct IORequest {
    UBYTE io_Command;
    UBYTE io_Flags;
};

struct timerequest {
    struct IORequest tr_node;
    struct { ULONG tv_secs; ULONG tv_micro; } tr_time;
};

struct MsgPort { int unused; };
struct RDArgs { int unused; };

struct MsgPort *CreateMsgPort(void);
void DeleteMsgPort(struct MsgPort *port);
void *CreateIORequest(struct MsgPort *port, unsigned long size);
void DeleteIORequest(struct IORequest *request);
BYTE OpenDevice(const char *name, unsigned long unit, struct IORequest *request, unsigned long flags);
void CloseDevice(struct IORequest *request);
void DoIO(struct IORequest *request);
struct DateStamp *DateStamp(struct DateStamp *stamp);
LONG StrToDate(struct DateTime *datetime);
void DateToStr(struct DateTime *datetime);
void PutStr(const char *text);
void PrintFault(LONG code, const char *header);
struct RDArgs *ReadArgs(const char *template, IPTR *args, void *rdargs);
void FreeArgs(struct RDArgs *args);
BPTR Open(const char *name, LONG mode);
void Close(BPTR file);
LONG Write(BPTR file, const void *buffer, LONG length);
BPTR Output(void);
void CopyMem(const void *src, void *dst, unsigned long size);
LONG IoErr(void);

#endif
