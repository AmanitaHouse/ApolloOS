#ifndef PROTO_DOS_H
#define PROTO_DOS_H

#include <dos/dos.h>
#include <stdarg.h>

struct RDArgs *ReadArgs(const STRPTR template, IPTR *args, void *rdargs);
void FreeArgs(struct RDArgs *args);
LONG MatchFirst(const TEXT *pat, struct AnchorPath *anchor);
LONG MatchNext(struct AnchorPath *anchor);
void MatchEnd(struct AnchorPath *anchor);
LONG Printf(const char *fmt, ...);
void PutStr(const char *text);
void WriteChars(const char *text, unsigned long length);
BPTR CurrentDir(BPTR lock);
BPTR Open(const char *name, LONG mode);
void Close(BPTR file);
LONG Read(BPTR file, void *buf, LONG length);
LONG Seek(BPTR file, LONG offset, LONG mode);
LONG IoErr(void);
void SetIoErr(LONG code);
void PrintFault(LONG code, const char *header);
LONG NameFromLock(BPTR lock, TEXT *buffer, LONG length);
LONG AddPart(TEXT *dirname, const TEXT *filename, unsigned long size);
LONG ParsePattern(const TEXT *source, TEXT *dest, LONG length);
LONG ParsePatternNoCase(const TEXT *source, TEXT *dest, LONG length);
LONG MatchPattern(const TEXT *pat, const TEXT *str);
LONG MatchPatternNoCase(const TEXT *pat, const TEXT *str);

#endif
