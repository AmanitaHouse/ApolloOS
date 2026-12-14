#ifndef HOST_PREFIX_H
#define HOST_PREFIX_H

typedef unsigned long IPTR;
typedef long LONG;
typedef char *STRPTR;
typedef char TEXT;
typedef void *APTR;

#define NULL ((void *)0)
#define RETURN_OK 0
#define RETURN_FAIL 20
#define DOSTRUE (-1)
#define DOSFALSE 0

struct RDArgs { int unused; };

struct RDArgs *ReadArgs(const char *templ, IPTR *args, struct RDArgs *rd);
void FreeArgs(struct RDArgs *rd);
LONG Inhibit(const char *name, LONG on);
LONG IoErr(void);
void PrintFault(LONG code, const char *header);

#endif
