#ifndef HOST_PREFIX_H
#define HOST_PREFIX_H

#include <stdarg.h>

typedef unsigned long ULONG;
typedef long LONG;
typedef unsigned long IPTR;
typedef void *APTR;
typedef void *BPTR;
typedef char *STRPTR;
typedef char TEXT;
typedef unsigned char UBYTE;
typedef int BOOL;

#define NULL ((void *)0)
#define BNULL NULL
#define RETURN_OK 0
#define RETURN_WARN 5
#define RETURN_FAIL 20
#define DOS_RDARGS 1
#define SIGBREAKF_CTRL_C (1L << 12)
#define SIGBREAKF_CTRL_D (1L << 13)
#define SIGBREAKF_CTRL_E (1L << 14)
#define SIGBREAKF_CTRL_F (1L << 15)

struct Task { int unused; };
struct Process { BPTR pr_CES; };
struct MsgPort { struct Task *mp_SigTask; };
struct RDArgs { STRPTR RDA_ExtHelp; };

void *AllocDosObject(LONG type, const void *tags);
void FreeDosObject(LONG type, void *obj);
struct RDArgs *ReadArgs(const char *templ, IPTR *args, struct RDArgs *rd);
void FreeArgs(struct RDArgs *rd);
void Forbid(void);
void Permit(void);
struct Process *FindCliProc(LONG num);
struct MsgPort *FindPort(const char *name);
struct Task *FindTask(const char *name);
void Signal(struct Task *task, ULONG mask);
BPTR Output(void);
void VFPrintf(BPTR fh, const char *fmt, void *args);
void FPrintf(BPTR fh, const char *fmt, LONG arg);
void FPuts(BPTR fh, const char *s);
void PrintFault(LONG code, const char *header);
void SetIoErr(LONG code);
LONG IoErr(void);

#endif
