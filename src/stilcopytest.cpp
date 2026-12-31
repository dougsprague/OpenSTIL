/*******************************************************************************
 * Copyright (c) 2026 Douglas Sprague
 * All rights reserved. This program and the accompanying materials
 * are made available under the terms of the Common Public License v1.0
 * which accompanies this distribution, and is available at
 * http://www.opensource.org/licenses/cpl1.0.php
 *
 *****************************************************************************/

// Test program: copies blocks and whole STIL objects in several ways, frees the
// originals, and writes the result out. Run by ../devel-tools/featuretest.sh.
//
//   stilcopytest <file>     reads <file> and writes <file>_copy

#include "stilcom.h"
#include "stil.h"
#include "stilprocedures.h"

#include <list>

static void run(LONG argc, char *argv[]) {

  TRACEID("main",SEV_2);

  if (argc != 2) {
    MSG(SEV_T,("Syntax: stilcopytest <file>"));
  }

  STIL * p_in = new STIL;
  p_in->open(argv[1],STIL::OPEN_READ,0);   // 0 = keep all patterns in memory

  //! Copy each block that can hold loops, change the copies, then free them.
  //! None of this may affect the original.
  for (STIL::Iterator iter = p_in->iterator(); iter.isValid(); iter++) {
    if ((*iter).getType() == STIL::Pattern) {
      STILPattern & original = (STILPattern &)*iter;
      STILPattern * p_first  = new STILPattern(original);
      STILPattern   second;
      second = *p_first;         // assign to an empty block
      second = *p_first;         // assign over existing contents
      STILPattern & same = second;
      second = same;             // assign to itself
      delete p_first;
      STILPattern   third(second);
      second.clear();
      original = third;          // must be the same as before
      break;                     // moving past a pattern would empty it
    }
    else if ((*iter).getType() == STIL::Procedures) {
      STILProcedures & original = (STILProcedures &)*iter;
      STILProcedures   copy(original);
      original = copy;
    }
  }

  //! Copy the whole object, free the original, then write the copy
  STIL out(*p_in);
  p_in->close();
  delete p_in;
  out.close();

} // end run

int main(int argc, char *argv[]) {
  return com_run_program(run,argc,argv);
} // end main
