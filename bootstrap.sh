# This program and the accompanying materials
#  are made available under the terms of the Common Public License v1.0
#  which accompanies this distribution, and is available at
#  http://www.opensource.org/licenses/cpl1.0.php
#
#  Contributors:
#     Navneet Jain (navneet_jain@yahoo.com)


\rm -rf  config.h  autom4te.cache 
#\rm -rf  config.h aclocal.m4 autom4te.cache src/.dep  src/.lib
rm -f src/*.o  src/*.lo
rm -f src/*_yacc* src/*_lex* src/stilgmr.h src/lex.yy.c
rm -f src/stilverify
rm -f src/stileval
rm -f src/stil2wave
\rm -rf src/.deps
\rm -rf src/.libs
rm -f src/libstil.la

libtoolize --force
aclocal
autoheader
autoconf
automake -a
./configure
#make
