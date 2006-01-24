# $Revision$

# $Id$

# *******************************************************************************
#  Copyright (c) 2006 International Business Machines Corporation
#  All rights reserved. This program and the accompanying materials
#  are made available under the terms of the Common Public License v1.0
#  which accompanies this distribution, and is available at
#  http://www.opensource.org/licenses/cpl1.0.php
#
#  Contributors:
#     Douglas Sprague, Joel Wheeler - initial API and implementation
#
#  Modification Log:
#      $Log$
#      Revision 1.3  2006/01/24 19:27:11  dsprague
#      * Updates for building on RHEL4 & Ubuntu
#
#      Revision 1.2  2006/01/12 20:51:15  dsprague
#      Add test case and allow now for "make test"
#
#      Revision 1.1.1.1  2006/01/10 18:53:38  joel1234567
#      Initial checkin
#
#
# *****************************************************************************/


OSTYPE=$(shell uname -s)

ifeq ($(OSTYPE),AIX)
  CPUTYPE=$(shell uname -m)
endif

ifeq ($(OSTYPE),AIX)
  CXX=xlC
  CC=xlC
  CXXFLAGS=-q64	-qnolm
  LDFLAGS=-lpthread -q64
  LEX_OPTS=-t
endif
ifeq ($(OSTYPE),Linux)
  CXX=g++
  CC=g++
  LEX_OPTS=-t -l
  CPUTYPE=$(shell uname -m)
  ifeq ($(CPUTYPE),x86_64)
    CXXFLAGS=-Wno-deprecated -m64
    LDFLAGS=-lpthread -m64
  else
    #CXXFLAGS=-Wno-deprecated 
    LDFLAGS=-lpthread
  endif
endif

ifeq ($(OPT),TRUE)
  CXXFLAGS:=$(CXXFLAGS) -O3
  LDFLAGS:=$(LDFLAGS) -O3
else
  CXXFLAGS:=$(CXXFLAGS) -g
  LDFLAGS:=$(LDFLAGS) -g
endif

ifeq ($(DEPS),TRUE)
  # How	do I change the	output name from .o to .deps ??
  CXXFLAGS:=$(CXXFLAGS)	-M
endif

all:\
	stilverify \
	stileval

OBJS=\
	stilgmr.o \
	stiltok.o \
	stilblock.o \
	stilblockiterator.o \
	stilblockconstiterator.o \
	stilcall.o \
	stilcategory.o \
	stilcondition.o	\
	stil.o \
	stilentity.o \
	stilevalengine.o \
	stilevent.o \
	stileventlist.o	\
	stilfixed.o \
	stilheader.o \
	stilhistory.o \
	stilincludefile.o \
	stilloop.o \
	stilmacro.o \
	stilmacrodef.o \
	stilmacrodefs.o	\
	stilnamelist.o \
	stilnumber.o \
	stilpatlist.o \
	stilpatternblock.o \
	stilpatternburstblock.o	\
	stilpatternburst.o \
	stilpattern.o \
	stilpatternexec.o \
	stilprocedure.o	\
	stilprocedures.o \
	stilscanchain.o	\
	stilscanmatrix.o \
	stilscanstring.o \
	stilscanstructures.o \
	stilselector.o \
	stilshift.o \
	stilsignalblock.o \
	stilsignal.o \
	stilsignalgroup.o \
	stilsignalgroups.o \
	stilsignallist.o \
	stilsignals.o \
	stilsigrefexpr.o \
	stilspec.o \
	stilsubwaveform.o \
	stilsubwaveforms.o \
	stilfactory.o \
	stilentitytable.o \
	stiltokentable.o \
	stilterminationitem.o \
	stilterminations.o \
	stiltimeexpr.o \
	stiltimelist.o \
	stiltiming.o \
	stiltimingwaveformref.o	\
	stilvariable.o \
	stilvectorblock.o \
	stilvector.o \
	stilvectorevent.o \
	stilvectoreventlist.o \
	stilvectoritem.o \
	stilwaveform.o \
	stilwaveformeval.o \
	stilwaveformevent.o \
	stilwaveformitem.o \
	stilwaveforms.o	\
	stilwaveformtable.o \
	stilwfcs.o \
	stilwfcsitem.o	\
	stilcom.o \
	stilcomstr.o \
	stilcomyacc.o


stilverify:	\
	stilverify.o \
	$(OBJS)

stileval: \
	stileval.o \
	$(OBJS)


# Not working yet-
## To regenerate	the dependencies file:
## gmake	clean	    (to	clean out files)
## DEPS=TRUE gmake   (to	rebuild	stil.deps file)
## gmake		    (to	rebuild	stilverify)
#ifeq ($(DEPS),TRUE)
#	cat *.o	> stil.deps
#	rm *.o
#endif

include	stil.deps

stil.deps:
	# If stil.deps does not	exist, just create a dummy dependencies	file
	touch stil.deps

stilgmr.o: \
	stilgmr.y
	yacc -d	-b stilgmr_yacc	stilgmr.y
	sed "s/yy/stil_yy/g" stilgmr_yacc.tab.c	> stilgmr_yacc.cpp
	sed "s/yy/stil_yy/g" stilgmr_yacc.tab.h	> stilgmr.h
	chmod +w stilgmr.h    #	allow to overwrite
	${CXX} ${CXXFLAGS} -c stilgmr_yacc.cpp -o stilgmr.o


stiltok.o: \
	stiltok.l
	lex $(LEX_OPTS)	stiltok.l > stiltok_lex.tmp
	sed "s/yy/stil_yy/g" stiltok_lex.tmp > stiltok_lex.cpp
	${CXX} ${CXXFLAGS} -c stiltok_lex.cpp -o stiltok.o

clean:
	rm -f *.o
	rm -f *_yacc* *_lex* stilgmr.h
	rm -f stilverify
	rm -f stileval

test: 
	./stilverify -I../testSuite/simple.stil
	./stileval   -I../testSuite/simple.stil


