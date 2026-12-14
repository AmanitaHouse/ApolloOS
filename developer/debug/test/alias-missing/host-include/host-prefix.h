#ifndef HOST_PREFIX_H
#define HOST_PREFIX_H

typedef unsigned char UBYTE;
typedef unsigned long ULONG;
typedef long LONG;
typedef unsigned long IPTR;
typedef void *APTR;
typedef char *STRPTR;
typedef int BOOL;

#define TRUE 1
#define FALSE 0
#define NULL ((void *)0)
#define RETURN_OK 0
#define RETURN_WARN 5
#define RETURN_ERROR 10
#define GVF_LOCAL_ONLY 1
#define LV_ALIAS 2
#define LV_VAR 1

struct Node {
    struct Node *ln_Succ;
    struct Node *ln_Pred;
    char *ln_Name;
    UBYTE ln_Type;
};
struct List {
    struct Node *lh_Head;
    struct Node *lh_Tail;
    struct Node *lh_TailPred;
};
struct LocalVar { struct Node lv_Node; };
struct Process { struct List pr_LocalVars; };
struct Task { int unused; };

#define ForeachNode(list, node) \
    for ((node) = (void *)(((struct List *)(list))->lh_Head); \
         ((struct Node *)(node))->ln_Succ != NULL; \
         (node) = (void *)(((struct Node *)(node))->ln_Succ))

#define AROS_SHA(type, abbr, name, modf, def) name
#define AROS_SHCOMMAND_INIT
#define AROS_SHCOMMAND_EXIT
extern IPTR *host_shargs;
#define SHArg(name) (*(SHA_##name##_type *)&host_shargs[SHA_##name])
#define AROS_SH2(c, v, a1, a2) AROS_SH2_EXP(c, v, a1, a2)
#define AROS_SH2_EXP(c, v, a1, a2) \
    enum { SHA_##a1 = 0, SHA_##a2 }; \
    typedef char *SHA_##a1##_type; \
    typedef char *SHA_##a2##_type; \
    int c##_main(void)

struct Task *FindTask(const char *name);
LONG GetVar(const char *name, char *buffer, LONG size, LONG flags);
LONG SetVar(const char *name, const char *value, LONG size, LONG flags);
LONG IoErr(void);
void PrintFault(LONG code, const char *header);
void Printf(const char *fmt, ...);

#endif
