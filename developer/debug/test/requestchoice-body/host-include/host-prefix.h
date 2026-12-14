#ifndef HOST_PREFIX_H
#define HOST_PREFIX_H

#include <stddef.h>

typedef unsigned long ULONG;
typedef long LONG;
typedef unsigned long IPTR;
typedef int BOOL;
typedef char *STRPTR;
typedef unsigned char UBYTE;
typedef char TEXT;

#define TRUE 1
#define FALSE 0
#define RETURN_OK 0
#define RETURN_FAIL 20
#define ERROR_NO_FREE_STORE 103
#define MEMF_ANY 0

struct RDArgs { int unused; };
struct Window { int unused; };
struct Screen { struct Window *FirstWindow; };
struct EasyStruct {
    ULONG es_StructSize;
    ULONG es_Flags;
    STRPTR es_Title;
    STRPTR es_TextFormat;
    STRPTR es_GadgetFormat;
};

struct RDArgs *ReadArgs(const char *templ, IPTR *args, struct RDArgs *rdargs);
void FreeArgs(struct RDArgs *rdargs);
void *AllocVec(unsigned long size, unsigned long flags);
void FreeVec(void *block);
void PrintFault(LONG code, const char *header);
void Printf(const char *fmt, ...);
LONG IoErr(void);
struct Screen *LockPubScreen(UBYTE *name);
void UnlockPubScreen(UBYTE *name, struct Screen *screen);
LONG EasyRequestArgs(struct Window *win, struct EasyStruct *es, void *id, void *args);

#endif
