/*******************************************************************************
 * Copyright (c) 2006 International Business Machines Corporation
 * All rights reserved. This program and the accompanying materials
 * are made available under the terms of the Common Public License v1.0
 * which accompanies this distribution, and is available at
 * http://www.opensource.org/licenses/cpl1.0.php
 *
 * Contributors:
 *    Joel Wheeler - initial API and implementation
 *
 *****************************************************************************/

#ifndef PIOSINT_HPP
#define PIOSINT_HPP

#include "stilcomstr.h"
#include "stil.h"
#include "stilblockiterator.h"

//////////////////////////////////////////////////////////////////////////////
// Some useful info on SWIG & the OpenSTIL Wrapper for Perl ("OSWpl"):
//
// The Perl wrapper treats almost everything as a pointer-
// The only things it doesn't treat as pointers are the basic types (such as int).
// Also, the Perl wrapper implicitly knows how to treat char*'s (so we
//  can also consider these a "basic" type as well).
// All other 'non-basic' types referred to in the API end up in the
//  wrapper as a pointer. Additionally, any typedef's are treated as
//  a non-basic type, and will be converted by the wrapper to pointers.
//
// For example, a function in the OpenSTIL-API (C/C++ code)
//  that declares function 'foo':
//       LONG foo(Type1 & a, Type2 * pB)
//  will be converted by SWIG and seen by the Perl wrapper as:
//       LONG* foo(Type1 * a, Type2 * pB)
//  Here, both the parameter type of 'Type1' and the return value
//    of 'LONG' were converted to ptrs, since they are not a 'basic' type
//    understood implicitly in Perl.
// This is all done under-the-covers, during the SWIG process.
//
// As you can see, the wrapper is very picky about types.
// Although a seemingly simple type like 'LONG' is really only a typedef
//  of the basic 'long' type, the wrapper doesn't understand this
//  connection, and treats 'LONG' as a complex type. Therefore any
//  references in the API to 'LONG' will be treated as 'LONG*' in the wrapper.
// Similarly, the wrapper treats 'std::string' and 'sstring' as two different
//  types, although they are typdef'd to the same thing.
//
// So, what does that all mean? It means that there needs to be a lot of
//  conversion functions for converting 'LONG*' back into a basic 'long' (or
//  int) value that the Perl & the wrapper can understand.
// Perl can understand basic types like 'int' or 'char*',
//  but not something like 'sstring' or 'LONG'.
//
// In the example above, a call to function 'foo' in Perl might look like this:
//   my $a = <create ptr to object of Type1>;
//   my $b = <create ptr to object of Type2>;
//   my $LONGval = foo($a, $b);
//   print "LONGval = ".$LONGval."\n";  # Will print garbage- $LONGval is a ptr
//   print "LONGval = ".OSWpl::LONG2long($LONGval)."\n"; # Converts (dereferences) LONG* into a basic type (long) that Perl can understand and print the value of
//
// A new function, foo2, might have the following C declaration:
//    void foo2(LONG val);
// A call from Perl, which passes a value of '5' to foo2 might look like this:
//    my $val = 5;
//    foo2(OSWpl::long2LONG($val)); # converts basic type 'long' to 'LONG*'
//    foo2(OWSpl::long2LONG(5));    # Also acceptable
// The following would return an error during runtime:
//    my $val = 5;
//    foo2($val);
//  because foo2 expects a LONG*, and not the value '5'.
//
/////////////////////////////////////////////////////////////////////////////


// Convert an OpenSTIL-API 'LONG*' back to a 'long' the Perl can understand.
long LONG2long(LONG i);
// Perl is very picky on the different between 'sstring' and 'std::string'-
// it cannot implicitly convert between the two !! Always try and use sstring
// in OpenSTIL and in the Perl wrapper.
const char * STR2chars(const sstring & str);

LONG long2LONG(long i);
//ULONG long2ULONG(long i);
sstring chars2STR(const char * s);



// Maybe create a 'FILE*' creation routine (for STIL*::write(FILE*) calls) ??
FILE* openFILE(const char * filename);
FILE* appendFILE(const char * filename);
void  closeFILE(FILE * fp);
void write2FILE(FILE * fp, const char * txt);


// Or, another way that I could do this would be to create derived classes from
//  the main STIL classes, and change 'LONG' to 'long', and stuff like that
//  (operator[]'s, operator*, etc). Then the casts would point to the derived
//  classes and not the main classes. Returned ptrs to classes would point at
//  PIOS* classes.
//  But that could be a lot of work, and
//  it could be painful to keep the two in sync. Something to think about...


// create a bunch of casting funcs- these could also be used by the regular STIL
//  processing to do type-safe casts (via dynamic_cast)
// ex: STILSIGNAL(STILEntity* pobj) { return dynamic_cast<STILSignal>pobj; }
STILSignal * STIL_SIGNAL(STILEntity * pEnt);
STILSignalGroups * STIL_SIGNALGROUPS(STILEntity * pEnt);
STILSignalGroup * STIL_SIGNALGROUP(STILEntity * pEnt);
STILPattern * STIL_PATTERN(STILEntity * pEnt);
STILVector * STIL_VECTOR(STILEntity * pEnt);
STILVectorItem * STIL_VECTOR_ITEM(STILEntity * pEnt);

STILSignals * STIL_SIGNALS(STILEntity * pEnt);
STILTiming * STIL_TIMING(STILEntity * pEnt);
STILPatternBurst * STIL_PATTERNBURST(STILEntity * pEnt);
STILPatternExec * STIL_PATTERNEXEC(STILEntity * pEnt);
STILProcedures * STIL_PROCEDURES(STILEntity * pEnt);
STILMacroDefs * STIL_MACRODEFS(STILEntity * pEnt);

void msgGeneric(const char *);
void msgInfo(const char *);
void msgError(const char *);
void msgSevere(const char *);
void msgTerminal(const char *);

#endif
