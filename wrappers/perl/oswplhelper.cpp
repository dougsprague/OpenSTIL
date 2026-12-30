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

#include <iostream> // delete this line later
#include "oswplhelper.hpp"


long LONG2long(LONG i)
{
  return i;
}

//long ULONG2long(ULONG i)
//{
//  return i;
//}

const char * STR2chars(const sstring & str)
{
  return str.c_str();
}

// I dont know if these should be working... If my knowledge of swig is correct,
//  these are really returning LONG*, ULONG*, sstring* etc... under the covers.
//  So my conversion is possibly just returning the address of a temporary var,
//  which may get hosed up.
// I may need to expliciltiy do a 'new' on each value prior to returning anything,
//  and then require that the user later call some function to cleanup the 'new's.
// For now, it seems to be working.
LONG long2LONG(long i) {
  return (LONG(i));
}

//ULONG long2ULONG(long i) { return (ULONG(i)); }
sstring chars2STR(const char * s)
{
  return sstring(s);
}

FILE* openFILE(const char * filename)
{
  return (fopen(filename, "w"));
}
FILE* appendFILE(const char * filename)
{
  return (fopen(filename, "a"));
}
void  closeFILE(FILE * fp)
{
  fclose(fp);
}
void write2FILE(FILE * fp, const char * txt)
{
  fprintf(fp, txt);
}



// Comment out '#define STIL_DYNCAST' to disable dynamic casts,
//  which will do some type checking of an object's type at runtime.
// The type checking is a safer approach (for someone that might incorrectly
//  cast something), but it will make things a little slower, and are not always
//  easily portable (for example, AIX needs to have special flags set during
//  compile & link to enable dynamic casts).
// With dynamic casting, if an cast is attempted on an object of the wrong type,
//  a NULL ptr will be returned.
#define STIL_DYNCAST
#ifdef STIL_DYNCAST
  #define STIL_CAST(type,obj)  (dynamic_cast< type *>(obj))
#else
  #define STIL_CAST(type,obj)  ((type *)(obj))
#endif



STILSignal * STIL_SIGNAL(STILEntity * pEnt)     { return STIL_CAST(STILSignal,pEnt);   }
STILSignalGroups * STIL_SIGNALGROUPS(STILEntity * pEnt)     { return STIL_CAST(STILSignalGroups,pEnt);   }
STILSignalGroup * STIL_SIGNALGROUP(STILEntity * pEnt)     { return STIL_CAST(STILSignalGroup,pEnt);   }
STILPattern * STIL_PATTERN(STILEntity * pEnt)   { return STIL_CAST(STILPattern, pEnt); }
STILVector * STIL_VECTOR(STILEntity * pEnt)     { return STIL_CAST(STILVector, pEnt); }
STILVectorItem * STIL_VECTOR_ITEM(STILEntity * pEnt)     { return STIL_CAST(STILVectorItem, pEnt); }

STILSignals * STIL_SIGNALS(STILEntity * pEnt)     { return STIL_CAST(STILSignals, pEnt); }
STILTiming * STIL_TIMING(STILEntity * pEnt)     { return STIL_CAST(STILTiming, pEnt); }
STILPatternBurst * STIL_PATTERNBURST(STILEntity * pEnt)     { return STIL_CAST(STILPatternBurst, pEnt); }
STILPatternExec * STIL_PATTERNEXEC(STILEntity * pEnt)     { return STIL_CAST(STILPatternExec, pEnt); }
STILProcedures * STIL_PROCEDURES(STILEntity * pEnt)     { return STIL_CAST(STILProcedures, pEnt); }
STILMacroDefs * STIL_MACRODEFS(STILEntity * pEnt)     { return STIL_CAST(STILMacroDefs, pEnt); }


// It is highly recommended to use these 'msg' functions for writing output via
//  the Perl program rather than using the Perl 'print' function. Perl's print
//  uses a different output buffer (stdio??) than OpenSTIL (iostream??), so the
//  output doesn't get written in the desired order. By using these funcs the
//  sync of messages between OpenSTIL and Perl is correctly ordered.
void msgGeneric(const char * m)  { TRACEID("OSWpl",SEV_5); MSG(NOID,("%s", m));  }
void msgInfo(const char * m)     { TRACEID("OSWpl",SEV_5); MSG(SEV_I,("%s", m)); }
void msgError(const char * m)    { TRACEID("OSWpl",SEV_5); MSG(SEV_E,("%s", m)); }
void msgSevere(const char * m)   { TRACEID("OSWpl",SEV_5); MSG(SEV_S,("%s", m)); }
void msgTerminal(const char * m) { TRACEID("OSWpl",SEV_5); MSG(SEV_T,("%s", m)); }
