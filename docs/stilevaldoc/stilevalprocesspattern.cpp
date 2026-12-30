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
 *****************************************************************************/

///////////////////////////////////////////////////////////////////////////////
// Iterate thru the Pattern block, evaluating vector statements
///////////////////////////////////////////////////////////////////////////////
void stilevalProcessPattern(STIL & stilobj)
{

  TRACEID("stilevalProcessPattern",SEV_2);

  STILEvalEngine stilEE;  // The heart of the STIL pattern evaluator
  STILPattern * pPattern = stilevalGetPattern(globals.options.patName, stilobj);

  if (pPattern == NULL) {
    MSG(SEV_T,("Pattern %s could not be located in the STIL file.", globals.options.patName.c_str()));
  }

  // Load up an evaluator for the named pattern
  stilEE = stilobj.getEvalEngine(globals.options.patName);
  globals.pSTILEE = &stilEE; // save a global copy to avoid passing it around

  // Locate clock pins
  MSG(SEV_I,("Searching for clock pins."));
  stilEE.findClocks();
  stilEE.findScanClocks();

  // Process the Pattern block statements
  stilevalProcessPatternBlock(pPattern);

} // end process pattern
