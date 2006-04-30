/* $Revision$ */

/* $Id$ */

/*******************************************************************************
 * Copyright (c) 2006 International Business Machines Corporation
 * All rights reserved. This program and the accompanying materials
 * are made available under the terms of the Common Public License v1.0
 * which accompanies this distribution, and is available at
 * http://www.opensource.org/licenses/cpl1.0.php
 *
 * Contributors:
 *    Douglas Sprague, Joel Wheeler - initial API and implementation
 *
 * Modification Log:
 *     $Log$
 *     Revision 1.1  2006/03/22 20:32:28  joel1234567
 *     Added stil2wave
 *
 *
 *****************************************************************************/

#include "stilcom.h"
#include "stil2wavepatterneval.h"

// *****************************************************************************
// Syntax: stil2wave <STIL filename>
// Invoke as:
//    stil2wave simple.stil 2>&1 >/tmp/log | /local/downloads/gtkwave-1.3.24/bin/gtkwave -vcd
// *****************************************************************************

int
main(LONG argc, char *argv[])
{
  TRACEID("STIL2WAVE",SEV_2);

  STIL2WAVEPatternEval pattEval; // uses new patterneval routines
  pattEval.open(argv[1]);
  if (!pattEval.loadPattern(0)) { // load first pattern
    MSG(SEV_T,("Error loading pattern."));
  }
  pattEval.evaluate();
  pattEval.close();
}
