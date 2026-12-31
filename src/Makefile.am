# $Revision: 1.6 $

# $Id: Makefile.am,v 1.6 2006/07/08 05:41:02 njain Exp njain $

# *******************************************************************************
#  Copyright (c) 2006 International Business Machines Corporation
#  All rights reserved. This program and the accompanying materials
#  are made available under the terms of the Common Public License v1.0
#  which accompanies this distribution, and is available at
#  http://www.opensource.org/licenses/cpl1.0.php
#
#  Contributors:
#     Douglas Sprague, Joel Wheeler - initial API and implementation
#     Navneet Jain - Porting Makefile to  Makefile.am 
#
#  Modification Log:
#      $Log: Makefile.am,v $
#      Revision 1.7  2006/07/06 01:22:27  njain
#      Initial revision
#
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


#OSTYPE=$(shell uname -s)
#
#ifeq ($(OSTYPE),AIX)
#  CPUTYPE=$(shell uname -m)
#endif
#
#ifeq ($(OSTYPE),AIX)
#  CXX=xlC
#  CC=xlC
#  CXXFLAGS=-q64	-qnolm
#  LDFLAGS=-lpthread -q64
#  LEX_OPTS=-t
#  LIBEXT=a
#endif
#ifeq ($(OSTYPE),Linux)
#  CXX=g++
#  CC=g++
#  LEX_OPTS=-t -l
#  LIBEXT=so
#  CPUTYPE=$(shell uname -m)
#  ifeq ($(CPUTYPE),x86_64)
#    CXXFLAGS=-Wno-deprecated -m64 -shared -fPIC
#    LDFLAGS=-lpthread -m64
#  else
#    #CXXFLAGS=-Wno-deprecated
#    CXXFLAGS=-shared -fPIC
#    LDFLAGS=-lpthread
#  endif
#endif
#
#ifeq ($(OPT),TRUE)
#  CXXFLAGS:=$(CXXFLAGS) -O3
#  LDFLAGS:=$(LDFLAGS) -O3
#else
#  CXXFLAGS:=$(CXXFLAGS) -g -shared
#  LDFLAGS:=$(LDFLAGS) -g
#endif
#
##




#LIBEXT=so
#AM_CXXFLAGS =  -shared  -fPIC
#AM_LDFLAGS = -g


#LEX options retained(eventually we must get rid of the lex options
#not sure if we need AM_LDFLAGS '-lpthread -q64' for AIX and '-lpthread -m64' for X86_64
#not sure if we need AM_CXXFLAGS at  all. configure shd  guess it.
if AIX
  LEX_OPTS=-t
  AM_CXXFLAGS=-q64	-qnolm
  AM_LDFLAGS=-lpthread -q64
endif

if LINUX
LEX_OPTS=-t -l
endif


if X86_64
LEX_OPTS=-t -l
    AM_CXXFLAGS=-Wno-deprecated -m64 
    AM_LDFLAGS=-lpthread -m64
endif



SRCS=\
	stilgmr_yacc.cpp  \
	stiltok_lex.cpp  \
	stilblock.cpp \
	stilblockiterator.cpp \
	stilblockconstiterator.cpp \
	stilcall.cpp \
	stilcategory.cpp \
	stilcondition.cpp	\
	stil.cpp \
	stilentity.cpp \
	stilevalengine.cpp \
	stilpatterneval.cpp \
	stilevent.cpp \
	stileventlist.cpp	\
	stilfixed.cpp \
	stilheader.cpp \
	stilhistory.cpp \
	stilincludefile.cpp \
	stilloop.cpp \
	stilmacro.cpp \
	stilmacrodef.cpp \
	stilmacrodefs.cpp	\
	stilnamelist.cpp \
	stilnumber.cpp \
	stilparserthread.cpp \
	stilpatlist.cpp \
	stilpatternblock.cpp \
	stilpatternburstblock.cpp	\
	stilpatternburst.cpp \
	stilpattern.cpp \
	stilpatternexec.cpp \
	stilprocedure.cpp	\
	stilprocedures.cpp \
	stilscanchain.cpp	\
	stilscanmatrix.cpp \
	stilscanstring.cpp \
	stilscanstructures.cpp \
	stilselector.cpp \
	stilshift.cpp \
	stilsignalblock.cpp \
	stilsignal.cpp \
	stilsignalgroup.cpp \
	stilsignalgroups.cpp \
	stilsignallist.cpp \
	stilsignals.cpp \
	stilsigrefexpr.cpp \
	stilspec.cpp \
	stilsubwaveform.cpp \
	stilsubwaveforms.cpp \
	stilfactory.cpp \
	stilentitytable.cpp \
	stiltokentable.cpp \
	stilterminationitem.cpp \
	stilterminations.cpp \
	stiltimeexpr.cpp \
	stiltimelist.cpp \
	stiltiming.cpp \
	stiltimingwaveformref.cpp	\
	stilvariable.cpp \
	stilvectorblock.cpp \
	stilvector.cpp \
	stilvectorevent.cpp \
	stilvectoreventlist.cpp \
	stilvectoritem.cpp \
	stilwaveform.cpp \
	stilwaveformeval.cpp \
	stilwaveformevent.cpp \
	stilwaveformitem.cpp \
	stilwaveforms.cpp	\
	stilwaveformtable.cpp \
	stilwfcs.cpp \
	stilwfcsitem.cpp	\
	stilcom.cpp \
	stilcomstr.cpp \
	stilcomyacc.cpp


#Define the library 
noinst_LTLIBRARIES      = libstil.la
libstil_la_SOURCES = stilgmr_yacc.cpp stiltok_lex.cpp    $(SRCS)  
libstil_la_LDFLAGS =  -shared 


#Define the programs
bin_PROGRAMS = stilverify  stileval  stil2wave
stilverify_SOURCES =     stilverify.cpp  
stilverify_LDADD =  libstil.la

stileval_SOURCES =   stileval.cpp
stileval_LDADD =  libstil.la

stil2wave_SOURCES =   stil2wave.cpp stil2wavepatterneval.cpp
stil2wave_LDADD =  libstil.la



#yacc specialization
stilgmr_yacc.cpp: \
	stilgmr.y
	yacc -d	-b stilgmr_yacc	stilgmr.y
	sed "s/yy/stil_yy/g" stilgmr_yacc.tab.c	> stilgmr_yacc.cpp
	sed "s/yy/stil_yy/g" stilgmr_yacc.tab.h	> stilgmr.h
	chmod +w stilgmr.h    #	allow to overwrite


#lex specialization
stiltok_lex.cpp: \
	stiltok.l
	lex $(LEX_OPTS)	stiltok.l > stiltok_lex.tmp
	sed "s/yy/stil_yy/g" stiltok_lex.tmp > stiltok_lex.cpp


#need to adopt to the stadndard gnu build clean and dist-clean procedure
clean:
	rm -f *.o *.lo
	rm -f *_yacc* *_lex* stilgmr.h
	rm -f stilverify
	rm -f stileval
	rm -f stil2wave
	rm -f stil.deps
	rm -f libstil.la

#need to adopt to the standard test procedure thruogh configure
test:
	./stiltest.sh

#TESTS = stiltest.sh

