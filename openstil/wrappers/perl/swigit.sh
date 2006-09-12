#!/bin/sh

set -x

OSTYPE=`uname -s`
if [[ $OSTYPE = "CYGWIN_NT-5.1" ]]; then
  make -f Makefile.cygwin
elif [[ $OSTYPE = "Linux" ]]; then
  make -f Makefile.linux
else
  echo "SWIG Perl wrapper not yet supported on this platform."
  exit 16
fi
