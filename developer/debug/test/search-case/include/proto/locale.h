#ifndef PROTO_LOCALE_H
#define PROTO_LOCALE_H

#include <dos/dos.h>
#include <libraries/locale.h>

struct Locale *OpenLocale(const char *name);
void CloseLocale(struct Locale *locale);
TEXT ConvToUpper(struct Locale *locale, TEXT ch);
LONG IsPrint(struct Locale *locale, ULONG ch);

#endif
