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

#ifndef DIRENT_H
#define DIRENT_H

#include <conflict.h>

#include <direct.h>

struct dirent {
    char *d_name;
};

struct _dirdesc {
    HANDLE hFindFile;
    WIN32_FIND_DATA ffd;
    int first;
    struct dirent de;
};

#define DIRENT struct dirent
typedef struct _dirdesc DIR;

#define opendir  my_opendir
#define readdir  my_readdir
#define closedir my_closedir

extern DIR *opendir(const char *path);
extern DIRENT *readdir(DIR * dp);
extern int closedir(DIR * dp);

#endif /* dirent.h */
