/******************************************************************************
 * Copyright 1995-2020,2025 by Thomas E. Dickey                               *
 *                                                                            *
 * Permission is hereby granted, free of charge, to any person obtaining a    *
 * copy of this software and associated documentation files (the "Software"), *
 * to deal in the Software without restriction, including without limitation  *
 * the rights to use, copy, modify, merge, publish, distribute, distribute    *
 * with modifications, sublicense, and/or sell copies of the Software, and to *
 * permit persons to whom the Software is furnished to do so, subject to the  *
 * following conditions:                                                      *
 *                                                                            *
 * The above copyright notice and this permission notice shall be included in *
 * all copies or substantial portions of the Software.                        *
 *                                                                            *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR *
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,   *
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL   *
 * THE ABOVE COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER      *
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING    *
 * FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER        *
 * DEALINGS IN THE SOFTWARE.                                                  *
 *                                                                            *
 * Except as contained in this notice, the name(s) of the above copyright     *
 * holders shall not be used in advertising or otherwise to promote the sale, *
 * use or other dealings in this Software without prior written               *
 * authorization.                                                             *
 ******************************************************************************/

/*
 * $Id: msdos.c,v 6.9 2025/09/30 10:40:10 tom Exp $
 *
 * MSDOS, WIN32 (and some OS/2) support functions.
 */

#include "conflict.h"
#include <ctype.h>

char *
fleaf(char *name)
{
    char *s;

    while ((s = strpbrk(name, ":/\\")) != 0) {
	name = s + 1;
    }
    return name;
}

char *
ftype(char *name)
{
    char *leaf = fleaf(name);
    char *type = strrchr(leaf, '.');
    if (type == 0)
	type = leaf + strlen(leaf);
    return type;
}

void
blip(int c)
{
    putc(c, stderr);
}

int
have_drive(char *name)
{
    return (isalpha(name[0]) && name[1] == ':');
}

int
same_drive(char *a, char *b)
{
    return have_drive(a) && have_drive(b) && (toupper(*a) == toupper(*b));
}

int
set_directory(char *name)
{
    return set_drive(name) && (_chdir(name) >= 0);
}

#if SYS_MSDOS
#include <dos.h>		/* ...for _getdrive/_setdrive */

int
set_drive(char *name)
{
    if (have_drive(name)) {
	unsigned want = name[0] - 'A';
	unsigned have;
	bdos(0x0e, want, 0);	/* set drive */
	have = (bdos(0x19, 0, 0) & 0xff);	/* get drive */
	if (want != have)
	    return FALSE;
    }
    return TRUE;
}
#endif /* SYS_MSDOS */

#if SYS_OS2 || SYS_OS2_EMX || SYS_WIN32
#include <dos.h>		/* ...for _getdrive/_setdrive */

int
set_drive(char *name)
{
    if (have_drive(name)) {
	char letter = name[0];
	if (isalpha(letter)) {
	    letter = toupper(letter);
	    if (_chdrive(letter + 1 - 'A') < 0)
		return FALSE;
	} else {
	    return FALSE;
	}
    }
    return TRUE;
}
#endif /* SYS_OS2 || SYS_OS2_EMX || SYS_WIN32 */

#ifndef HAVE_GETOPT
int optind;
char *optarg;

/*
 * This version of 'getopt()' uses either '/' or '-' for the switch
 * character to look more like a native dos or os/2 application.
 */
int
getopt(int argc, char *const *argv, const char *opts)
{
    int code = EOF;
    char *s, *t;

    if (optind == 0) {
	optind = 1;
	optarg = "";
    }
    if (optind < argc) {
	s = argv[optind];
	if (*s == '/' || *s == '-') {
	    optind++;
	    code = '?';
	    if (*++s != EOS) {
		t = strchr(opts, *s++);
		if (t != 0 && *t != ':') {
		    code = *t++;
		    if (*t == ':') {
			if (*s != EOS)
			    optarg = s;
			else if (optind < argc)
			    optarg = argv[optind++];
		    } else if (*s != EOS) {
			optind--;
			while ((s[-1] = s[0]) != EOS)
			    s++;
		    }
		}
	    }
	}
    }
    return code;
}
#endif

#if !HAVE_REALPATH
/*
 * Note: OS/2 EMX fixes slashes in _fullpath().
 */
char *
my_realpath(char *given, char *actual)
{
    char *result;
    if (_fullpath(actual, given, MAXPATHLEN) == 0) {
	result = actual;
    } else {
	result = given;
    }
    return result;
}
#endif
