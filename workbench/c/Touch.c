/*
    Copyright © 1995-2001, The AROS Development Team. All rights reserved.
    $Id$

    Desc: Touch CLI command. 
    Lang: english
*/

/******************************************************************************


    NAME

        Touch

    SYNOPSIS

        NAME/A

    LOCATION

        C:

    FUNCTION

        Sets the time stamp of the file to the current time. If the file doesn't
        exist it will be created.

    INPUTS

        NAME -- The name of the file to be touched.

    RESULT

    NOTES

    EXAMPLE

    BUGS

    SEE ALSO

    INTERNALS

    HISTORY

******************************************************************************/

#include <dos/dos.h>
#include <proto/dos.h>

const TEXT version[] = "$VER: Touch 41.2 (8.8.2016)";

int __nocommandline;

int main(void)
{
    IPTR           args[1] = { 0 };
    struct RDArgs *rda     = ReadArgs("NAME/A", args, NULL);

    if (rda)
    {
        struct DateStamp ds;

        /* Attempt to update the file's date stamp */
        if (SetFileDate((CONST_STRPTR)args[0], DateStamp(&ds))) {
            FreeArgs(rda);
            return RETURN_OK;
        } else if (IoErr() == ERROR_OBJECT_NOT_FOUND) {
            /* The file was absent. MODE_READWRITE creates it if it is
               still absent and leaves an existing file intact, so a file
               created after SetFileDate is not replaced. */
            BPTR fh = Open((STRPTR)args[0], MODE_READWRITE);
            if (fh) {
                Close(fh);
                FreeArgs(rda);
                return RETURN_OK;
            }
        }
        FreeArgs(rda);
   }

   PrintFault(IoErr(), NULL);
   return RETURN_FAIL;
}
