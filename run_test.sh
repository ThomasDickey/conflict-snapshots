#!/bin/sh
###############################################################################
# Copyright 1989-2020,2025 by Thomas E. Dickey
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to
# deal in the Software without restriction, including without limitation the
# rights to use, copy, modify, merge, publish, distribute, distribute with
# modifications, sublicense, and/or sell copies of the Software, and to permit
# persons to whom the Software is furnished to do so, subject to the following
# conditions:
# 
# The above copyright notice and this permission notice shall be included in
# all copies or substantial portions of the Software.
# 
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL THE
# ABOVE COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY,
# WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR
# IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
# SOFTWARE.
# 
# Except as contained in this notice, the name(s) of the above copyright
# holders shall not be used in advertising or otherwise to promote the sale,
# use or other dealings in this Software without prior written authorization.
################################################################################
# $Id: run_test.sh,v 6.7 2025/09/29 19:28:08 tom Exp $
# Run a test to show that CONFLICT is working
BIN=`pwd`
PROG=$BIN/conflict
PATH=".:$BIN:/bin"; export PATH
#
cat <<eof/
**
**	Set PATH = $PATH
**	This produces no conflict (unless /bin contains conflict!):
eof/
$PROG
#
cat <<eof/
**
**	Set PATH = $PATH
**	This shows conflict between different filetypes
eof/
$PROG -r -t.c.o. conflict
cat <<eof/
**
**	Set PATH = $PATH
**	This repeats the last test, with pathnames-only
eof/
$PROG -p -r -t.c.o. conflict

# make a temporary directory
DIR=`mktemp -d "${TMPDIR-/tmp}"/conflict.XXXXXX 2>/dev/null`
if test -z "$DIR" ; then
	DIR=/tmp/conflict.$$
	mkdir $DIR
fi
trap "cd /;rm -rf $DIR" EXIT INT QUIT HUP TERM
cd "$DIR" || exit 1

cat <<eof/
**
**	Add a dummy executable in the current directory
**		$DIR
**
**	producing a conflict with the executable
**		$PROG
**
**	For Unix, the conflict will be in the empty suffix (first column
**	of the report).  For Win32 it will be in the combination of empty
**	and "e" (.exe) suffixes.
eof/

# try to test conflicts on case-insensitive systems
TEST=conflict
rm -f $TEST
cat >$TEST <<EOF
EOF
#touch $TEST
if test -f Conflict ; then
	TEST=Conflict
	rm -f $TEST
fi

echo "#!${SHELL-/bin/sh}" >$TEST
echo echo hello >>$TEST
chmod 755 $TEST
$PROG -t..exe
