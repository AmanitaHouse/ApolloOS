/* Types and tokens required to compile rom/dos/patternmatching.c.
   The function bodies in that file are unchanged. Only dl_Root->rn_Flags
   is read, and the ApolloOS tree does not set RNF_WILDSTAR. */

#ifndef HOST_PATTERN_H
#define HOST_PATTERN_H

#define EXEC_MEMORY_H
#define PROTO_EXEC_H
#define PROTO_UTILITY_H
#define PROTO_DOS_H
#define DOS_DOSEXTENS_H
#define DOS_DOSASL_H
#define DOS_INTERN_H

typedef unsigned long ULONG;
typedef long LONG;
typedef unsigned char UBYTE;
typedef unsigned char TEXT;
typedef TEXT *STRPTR;
typedef const TEXT *CONST_STRPTR;
typedef int BOOL;

#define TRUE 1
#define FALSE 0
#define NULL ((void *)0)
#define MEMF_ANY 0L

#define ERROR_NO_FREE_STORE 103
#define ERROR_BAD_TEMPLATE 114
#define ERROR_BUFFER_OVERFLOW 303

#define P_ANY      0x80
#define P_SINGLE   0x81
#define P_ORSTART  0x82
#define P_ORNEXT   0x83
#define P_OREND    0x84
#define P_NOT      0x85
#define P_NOTEND   0x86
#define P_NOTCLASS 0x87
#define P_CLASS    0x88
#define P_REPBEG   0x89
#define P_REPEND   0x8a
#define P_STOP     0x8b

#define RNF_WILDSTAR (1L << 24)

struct RootNode {
    LONG rn_Flags;
};

struct DosLibrary {
    struct RootNode *dl_Root;
};

void *AllocMem(unsigned long size, unsigned long flags);
void FreeMem(void *block, unsigned long size);
void SetIoErr(LONG code);
UBYTE ToUpper(ULONG character);

struct marker {
    UBYTE type;
    CONST_STRPTR pat;
    CONST_STRPTR str;
};

struct markerarray {
    struct markerarray *next;
    struct markerarray *prev;
    struct marker marker[128];
};

#define PUSH(t,p,s)                                                     \
{                                                                       \
    if(macnt==128)                                                      \
    {                                                                   \
        if(macur->next==NULL)                                           \
        {                                                               \
            macur->next=AllocMem(sizeof(struct markerarray),MEMF_ANY);  \
            if(macur->next==NULL)                                       \
                ERROR(ERROR_NO_FREE_STORE);                             \
            macur->next->prev=macur;                                    \
        }                                                               \
        macur=macur->next;                                              \
        macnt=0;                                                        \
    }                                                                   \
    macur->marker[macnt].type=(t);                                      \
    macur->marker[macnt].pat=(p);                                       \
    macur->marker[macnt].str=(s);                                       \
    macnt++;                                                            \
}

#define POP(t,p,s)                      \
{                                       \
    macnt--;                            \
    if(macnt<0)                         \
    {                                   \
        macnt=127;                      \
        macur=macur->prev;              \
        if(macur==NULL)                 \
            ERROR(0);                   \
    }                                   \
    (t)=macur->marker[macnt].type;      \
    (p)=macur->marker[macnt].pat;       \
    (s)=macur->marker[macnt].str;       \
}

#endif
