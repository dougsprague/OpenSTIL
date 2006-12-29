#!/bin/sh

set -x

# Check for the correct version of SWIG in here somewhere....
# The user needs 1.3.29 (via swig -version)


OSTYPE=`uname -s`
if \test $OSTYPE = "CYGWIN_NT-5.1"; then
  make -f Makefile.cygwin
elif \test $OSTYPE = "Linux"; then
  make -f Makefile.linux
else
  echo "SWIG Perl wrapper not yet supported on this platform."
  exit 16
fi

