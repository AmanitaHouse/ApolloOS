/* Links Search to rom/dos/patternmatching.c.
   ToUpper is the body of rom/utility/toupper.c. */

#include "host-pattern.h"

int pattern_called;

static struct RootNode root;
static struct DosLibrary base;
static int ready;

UBYTE ToUpper(ULONG character)
{
    return (UBYTE)((character >= 'a' && character <= 'z')
        || (character >= 0xE0 && character <= 0xEE && character != 0xE7)
        ? character - 0x20 : character);
}

static struct DosLibrary *dosbase(void)
{
    if (!ready) {
        root.rn_Flags = 0;
        base.dl_Root = &root;
        ready = 1;
    }
    return &base;
}

LONG patternParse(CONST_STRPTR source, STRPTR dest, LONG length, BOOL use_case,
                  struct DosLibrary *dos);
BOOL patternMatch(CONST_STRPTR pat, CONST_STRPTR str, BOOL use_case,
                  struct DosLibrary *dos);

LONG ParsePattern(const char *source, char *dest, LONG length)
{
    pattern_called = 1;
    return patternParse((CONST_STRPTR)source, (STRPTR)dest, length, TRUE, dosbase());
}

LONG ParsePatternNoCase(const char *source, char *dest, LONG length)
{
    pattern_called = 1;
    return patternParse((CONST_STRPTR)source, (STRPTR)dest, length, FALSE, dosbase());
}

LONG MatchPattern(const char *pat, const char *str)
{
    pattern_called = 1;
    return patternMatch((CONST_STRPTR)pat, (CONST_STRPTR)str, TRUE, dosbase());
}

LONG MatchPatternNoCase(const char *pat, const char *str)
{
    pattern_called = 1;
    return patternMatch((CONST_STRPTR)pat, (CONST_STRPTR)str, FALSE, dosbase());
}
