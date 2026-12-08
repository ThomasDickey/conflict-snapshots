/******************************************************************************
 * Copyright 1999-2020,2025 by Thomas E. Dickey                               *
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

#include <dirent.h>

#define is_slashc(c) ((c) == '/' || (c) == '\\')
#define WILDCARD "*"

DIR *
opendir(const char *fname)
{
    char buf[MAX_PATH];
    DIR *od;

    (void) strcpy(buf, fname);

    if (!strcmp(buf, "."))	/* if its just a '.', replace with '*.*' */
	(void) strcpy(buf, WILDCARD);
    else {
	/* If the name ends with a slash, append '*.*' otherwise '\*.*' */
	if (!is_slashc(buf[strlen(buf) - 1]))
	    (void) strcat(buf, "\\");
	(void) strcat(buf, WILDCARD);
    }

    /* allocate the structure to maintain currency */
    if ((od = (DIR *) malloc(sizeof(DIR))) == 0)
	return NULL;

    /* Let's try to find a file matching the given name */
    if ((od->hFindFile = FindFirstFile(buf, &od->ffd))
	== INVALID_HANDLE_VALUE) {
	free(od);
	return NULL;
    }
    od->first = 1;
    return od;
}

DIRENT *
readdir(DIR * dirp)
{
    if (dirp->first)
	dirp->first = 0;
    else if (!FindNextFile(dirp->hFindFile, &dirp->ffd))
	return NULL;
    dirp->de.d_name = dirp->ffd.cFileName;
    return &dirp->de;
}

int
closedir(DIR * dirp)
{
    FindClose(dirp->hFindFile);
    free(dirp);
    return 0;
}
