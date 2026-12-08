/******************************************************************************
 * Copyright 1995-2024,2025 by Thomas E. Dickey                               *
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
 * $Id: unix.c,v 6.7 2025/01/17 23:09:04 tom Exp $
 */

#include "conflict.h"

void
blip(int c)
{
    static int more = 1;
    static char text[] = "?";
    text[0] = (char) c;
    if (more && write(fileno(stderr), text, 1) <= 0)
	more = 0;
}

char *
fleaf(char *name)
{
    char *leaf = strrchr(name, PATHNAME_SEP);
    if (leaf != NULL)
	leaf++;
    else
	leaf = name;
    return leaf;
}

char *
ftype(char *name)
{
    char *leaf = fleaf(name);
    char *type = strrchr(leaf, '.');
    if (type == NULL)
	type = leaf + strlen(leaf);
    return type;
}

#if !USE_INODE && !HAVE_REALPATH
char *
my_realpath(char *given, char *actual)
{
    char current[MAXPATHLEN];
    char *extra = 0;
    char *result = 0;

    if (getwd(current) != 0) {
	struct stat sb;

	if (stat(strcpy(actual, given), &sb) >= 0) {
	    if ((sb.st_mode & S_IFMT) != S_IFDIR) {
		extra = fleaf(given);
		if (extra == given) {
		    (void) strcpy(actual, current);
		} else {
		    actual[(int) (extra - given)] = EOS;
		}
	    }
	    if (!strcmp(actual, current)) {
		result = actual;
	    } else if (chdir(actual) >= 0) {
		if (getwd(actual) != 0) {
		    result = actual;
		}
		(void) chdir(current);
	    }
	    if (result != 0 && extra != 0) {
		char *s = actual + strlen(actual);
		*s++ = PATHNAME_SEP;
		(void) strcpy(s, extra);
	    }
	}
    }
    return result;
}
#endif

#if !HAVE_STRDUP
char *
my_strdup(char *s)
{
    if (s != 0) {
	char *t = malloc(strlen(s) + 1);
	if (t != 0) {
	    (void) strcpy(t, s);
	}
	s = t;
    }
    return s;
}
#endif
