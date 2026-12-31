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
# *****************************************************************************/

OSTYPE=$(shell uname -s)
YACC=bison
LEX=lex

OBJ=../obj
TMP=../obj/tmp
LIB=../lib
BIN=../bin

ifeq ($(YACC),bison)
  PP_SUFFIX=pp
else
  PP_SUFFIX=
endif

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
  LEX=flex
  LEX_OPTS=-t -l
  LIBEXT=dll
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
    # Turn on optimization and preserve debug info here. OK for Linux...
    # Maybe need to remove -O2 for AIX.
    # The default build mode SHOULD be -O, and not -g, making it easy for users
    #  to build as optimized (without setting OPT=TRUE) and not as easy for
    #  developers...
    CXXFLAGS:=$(CXXFLAGS) -g -O2
    LDFLAGS:=$(LDFLAGS) -g -O2
  endif
endif


all:\
	$(OBJ) \
	$(TMP) \
	$(LIB) \
	$(BIN) \
	$(BIN)/stilverify \
	$(BIN)/stileval \
	$(BIN)/stil2wave

#	$(BIN)/stilbench \

# Default rule for generating .o files in the obj dir:
$(OBJ)/%.o	: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

OBJS=\
	$(OBJ)/stilgmr.o \
	$(OBJ)/stiltok.o \
	$(OBJ)/stilblock.o \
	$(OBJ)/stilblockiterator.o \
	$(OBJ)/stilblockconstiterator.o \
	$(OBJ)/stilcall.o \
	$(OBJ)/stilcategory.o \
	$(OBJ)/stilcondition.o	\
	$(OBJ)/stil.o \
	$(OBJ)/stilentity.o \
	$(OBJ)/stilevalengine.o \
	$(OBJ)/stilpatterneval.o \
	$(OBJ)/stilevent.o \
	$(OBJ)/stileventlist.o	\
	$(OBJ)/stilfixed.o \
	$(OBJ)/stilheader.o \
	$(OBJ)/stilhistory.o \
	$(OBJ)/stilincludefile.o \
	$(OBJ)/stilloop.o \
	$(OBJ)/stilmacro.o \
	$(OBJ)/stilmacrodef.o \
	$(OBJ)/stilmacrodefs.o	\
	$(OBJ)/stilnamelist.o \
	$(OBJ)/stilnumber.o \
	$(OBJ)/stilparserthread.o \
	$(OBJ)/stilpatlist.o \
	$(OBJ)/stilpatternblock.o \
	$(OBJ)/stilpatternburstblock.o	\
	$(OBJ)/stilpatternburst.o \
	$(OBJ)/stilpattern.o \
	$(OBJ)/stilpatternexec.o \
	$(OBJ)/stilprocedure.o	\
	$(OBJ)/stilprocedures.o \
	$(OBJ)/stilscanchain.o	\
	$(OBJ)/stilscanmatrix.o \
	$(OBJ)/stilscanstring.o \
	$(OBJ)/stilscanstructures.o \
	$(OBJ)/stilselector.o \
	$(OBJ)/stilshift.o \
	$(OBJ)/stilsignalblock.o \
	$(OBJ)/stilsignal.o \
	$(OBJ)/stilsignalgroup.o \
	$(OBJ)/stilsignalgroups.o \
	$(OBJ)/stilsignallist.o \
	$(OBJ)/stilsignals.o \
	$(OBJ)/stilsigrefexpr.o \
	$(OBJ)/stilspec.o \
	$(OBJ)/stilsubwaveform.o \
	$(OBJ)/stilsubwaveforms.o \
	$(OBJ)/stilfactory.o \
	$(OBJ)/stilentitytable.o \
	$(OBJ)/stiltokentable.o \
	$(OBJ)/stilterminationitem.o \
	$(OBJ)/stilterminations.o \
	$(OBJ)/stiltimeexpr.o \
	$(OBJ)/stiltimelist.o \
	$(OBJ)/stiltiming.o \
	$(OBJ)/stiltimingwaveformref.o	\
	$(OBJ)/stilvariable.o \
	$(OBJ)/stilvectorblock.o \
	$(OBJ)/stilvector.o \
	$(OBJ)/stilvectorevent.o \
	$(OBJ)/stilvectoreventlist.o \
	$(OBJ)/stilvectoritem.o \
	$(OBJ)/stilwaveform.o \
	$(OBJ)/stilwaveformeval.o \
	$(OBJ)/stilwaveformevent.o \
	$(OBJ)/stilwaveformitem.o \
	$(OBJ)/stilwaveforms.o	\
	$(OBJ)/stilwaveformtable.o \
	$(OBJ)/stilwfcs.o \
	$(OBJ)/stilwfcsitem.o	\
	$(OBJ)/stilcom.o \
	$(OBJ)/stilcomstr.o \
	$(OBJ)/stilcomyacc.o

$(OBJ):
	mkdir -p $(OBJ)

$(LIB):
	mkdir -p $(LIB)

$(BIN):
	mkdir -p $(BIN)

$(TMP):
	mkdir -p $(TMP)

$(LIB)/libstil.a:  \
	  $(OBJS)
	ar rs $(LIB)/libstil.a $(OBJS)

$(LIB)/libstil.so:  \
	  $(OBJS)
	${CXX} ${CXXFLAGS} -o $(LIB)/libstil.$(LIBEXT) \
	  $(OBJS)

$(LIB)/libstil.dll:  \
	  $(OBJS)
	${CXX} ${CXXFLAGS} -o $(LIB)/libstil.$(LIBEXT) \
	  $(OBJS)

$(BIN)/stilverify:	\
	  $(OBJ)/stilverify.o \
	  $(LIB)/libstil.$(LIBEXT)
	$(CXX) $(LDFLAGS) $(OBJ)/stilverify.o -L$(LIB) -lstil -o $(BIN)/stilverify

$(BIN)/stileval: \
	  $(OBJ)/stileval.o \
	  $(LIB)/libstil.$(LIBEXT)
	$(CXX) $(LDFLAGS) $(OBJ)/stileval.o -L$(LIB) -lstil -o $(BIN)/stileval

#$(BIN)/stilbench: \
#	  $(OBJ)/stilbench.o \
#	  $(LIB)/libstil.$(LIBEXT)
#	$(CXX) $(LDFLAGS) $(OBJ)/stilbench.o -L$(LIB) -lstil -o $(BIN)/stilbench

$(BIN)/stil2wave: \
	  $(OBJ)/stil2wave.o \
	  $(OBJ)/stil2wavepatterneval.o \
	  $(LIB)/libstil.$(LIBEXT)
	$(CXX) $(LDFLAGS) $(OBJ)/stil2wave.o $(OBJ)/stil2wavepatterneval.o -L$(LIB) -lstil -o $(BIN)/stil2wave


# Test programs, only built by "make test"
$(BIN)/stilcopytest: \
	  $(OBJ)/stilcopytest.o \
	  $(LIB)/libstil.$(LIBEXT)
	$(CXX) $(LDFLAGS) $(OBJ)/stilcopytest.o -L$(LIB) -lstil -o $(BIN)/stilcopytest

$(BIN)/stilerrortest: \
	  $(OBJ)/stilerrortest.o \
	  $(LIB)/libstil.$(LIBEXT)
	$(CXX) $(LDFLAGS) $(OBJ)/stilerrortest.o -L$(LIB) -lstil -o $(BIN)/stilerrortest

include stil.deps

stil.deps:
	# If stil.deps does not	exist, just create a dummy dependencies	file
	# Eventually, do a "gmake -f make.deps", when that is working (portably)
	touch stil.deps

# To-Do: output the intermediate lex/yacc files to the $(TMP) dir ...
$(OBJ)/stilgmr.o: \
	stilgmr.ypp
	$(YACC) -d -b stilgmr -p stil_yy stilgmr.ypp
	chmod +w stilgmr.tab.h$(PP_SUFFIX) # allow to overwrite
	# if older yacc tool being used, build symbolic link to yacc tab.hpp file
ifeq ($(PP_SUFFIX),)
	ln -sf stilgmr.tab.h stilgmr.tab.hpp
endif
	${CXX} ${CXXFLAGS} -c stilgmr.tab.c$(PP_SUFFIX) -o $(OBJ)/stilgmr.o


$(OBJ)/stiltok.o: \
	stiltok.l $(OBJ)/stilgmr.o
	$(LEX) $(LEX_OPTS) stiltok.l > stiltok_lex.tmp
	sed "s/yy/stil_yy/g" stiltok_lex.tmp > stiltok_lex.cpp
	${CXX} ${CXXFLAGS} -c stiltok_lex.cpp -o $(OBJ)/stiltok.o

clean:
	rm -rf ../obj ../bin ../lib
	rm -f *_yacc* *_lex* stilgmr.h
	rm -f *gmr.tab.* stilgmr.tab.*
	rm -f stil.deps
	# Files from before seperate lib/bin/obj dirs:
	rm -f *.o libstil.$(LIBEXT) stileval stilbench stil2wave stilverify

# Run all tests
test: all $(BIN)/stilcopytest $(BIN)/stilerrortest
	./stiltest.sh
	../devel-tools/featuretest.sh
	../devel-tools/pathtest.sh
	export STILROOT=$(abspath ..) LD_LIBRARY_PATH=$(abspath ../lib) \
	  PATH="$(abspath ../bin):$(abspath ../devel-tools):$$PATH"; \
	  regtrun.sh 1 || { cat ../testcases/test1/diffs; exit 1; }

