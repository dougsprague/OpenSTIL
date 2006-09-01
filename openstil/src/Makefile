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
#      $Log: Makefile,v $
#      Revision 1.6  2006/04/10 13:08:13  joel1234567
#      Added stil2wave
#
#      Revision 1.5  2006/01/25 06:25:35  dsprague
#      Fix "make test" to run a new script, stiltest.sh
#
#      Revision 1.4  2006/01/25 01:09:49  joel1234567
#      Minor updates- makefile, docs
#
#      Revision 1.3  2006/01/24 19:27:11  dsprague
#      Updates for building on RHEL4 & Ubuntu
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
YACC=yacc
LEX=lex

ifeq ($(OSTYPE),AIX)
  CPUTYPE=$(shell uname -m)
endif

# Sometimes we want to disable building shared libs to enable easier debugging;
# If so, set SHARED=FALSE before calling make.
ifeq ($(SHARED),FALSE)
  SHARED_FLAGS=
  LIBEXT=a
else
  # Default settings
  SHARED_FLAGS=-shared -fPIC
  LIBEXT=so
endif

ifeq ($(OSTYPE),AIX)
  CXX=xlC
  CC=xlC
  CXXFLAGS=-q64	-qnolm
  LDFLAGS=-lpthread -q64
  LEX_OPTS=-t
  SHARED_FLAGS=
endif
ifeq ($(OSTYPE),Linux)
  CXX=g++
  CC=g++
  LEX_OPTS=-t -l
  CPUTYPE=$(shell uname -m)
  ifeq ($(CPUTYPE),x86_64)
    CXXFLAGS=-m64 $(SHARED_FLAGS)
    LDFLAGS=-lpthread -m64
  else
    CXXFLAGS=$(SHARED_FLAGS)
    LDFLAGS=-lpthread
  endif
endif
ifeq ($(OSTYPE),CYGWIN_NT-5.1)
  CXX=g++
  CC=g++
  YACC=byacc
  LEX=flex   
  LEX_OPTS=-t -l
  ######################################################################################################
  # NOTE: Below we hard code the extention to generate static libs (i.e. ".a" extension) for Cygwin
  #       This is because for some reason, we get link errors when linking with the  .so files (dynamic libs).
  #       The errors we get complain about multiple definitions of std::min()
  ######################################################################################################
  LIBEXT=a
  CPUTYPE=$(shell uname -m)
  ifeq ($(CPUTYPE),x86_64)
    CXXFLAGS=-Wno-deprecated -m64 -shared 
    LDFLAGS=-lpthread -m64
  else
    #CXXFLAGS=-Wno-deprecated
    CXXFLAGS=-shared 
    LDFLAGS=-lpthread
  endif
endif

ifeq ($(OPT),TRUE)
  CXXFLAGS:=$(CXXFLAGS) -O3
  LDFLAGS:=$(LDFLAGS) -O3
else
  ifeq ($(PROF),TRUE)
    CXXFLAGS:=$(CXXFLAGS) -pg
    LDFLAGS:=$(LDFLAGS) -pg
  else
    CXXFLAGS:=$(CXXFLAGS) -g
    LDFLAGS:=$(LDFLAGS) -g
  endif
endif


all:\
	stilverify \
	stileval \
	stil2wave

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
	stilpatterneval.o \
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

libstil.a:  \
	  $(OBJS)
	ar rs libstil.a $(OBJS)

libstil.so:  \
	  $(OBJS)
	${CXX} ${CXXFLAGS} -o libstil.$(LIBEXT) \
	  $(OBJS)

stilverify:	\
	  stilverify.o \
	  libstil.$(LIBEXT)

stileval: \
	  stileval.o \
	  libstil.$(LIBEXT)

stil2wave: \
	  stil2wave.o \
	  stil2wavepatterneval.o \
	  libstil.$(LIBEXT)


include stil.deps

stil.deps:
	# If stil.deps does not	exist, just create a dummy dependencies	file
	# Eventually, do a "gmake -f make.deps", when that is working (portably)
	touch stil.deps

stilgmr.o: \
	stilgmr.y
	$(YACC) -d -b stilgmr_yacc	stilgmr.y
	sed "s/yy/stil_yy/g" stilgmr_yacc.tab.c	> stilgmr_yacc.cpp
	sed "s/yy/stil_yy/g" stilgmr_yacc.tab.h	> stilgmr.h
	chmod +w stilgmr.h    #	allow to overwrite
	${CXX} ${CXXFLAGS} -c stilgmr_yacc.cpp -o stilgmr.o


stiltok.o: \
	stiltok.l
	$(LEX) $(LEX_OPTS) stiltok.l > stiltok_lex.tmp
	sed "s/yy/stil_yy/g" stiltok_lex.tmp > stiltok_lex.cpp
	${CXX} ${CXXFLAGS} -c stiltok_lex.cpp -o stiltok.o

clean:
	rm -f *.o
	rm -f *_yacc* *_lex* stilgmr.h
	rm -f stilverify
	rm -f stileval
	rm -f stil2wave
	rm -f stil.deps
	rm -f libstil.$(LIBEXT)

test:
	./stiltest.sh

docs:
	STILROOT=../.. ../docs/dox/doxit.k


