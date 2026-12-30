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
// Process a "VectorItem". Each vector item consists of a SigRefExpr and
//  the Waveform Character String (WFCS) associated with it.
///////////////////////////////////////////////////////////////////////////////
void stilevalProcessVectorItem(const STILVectorItem *pVecItem)
{
  TRACEID("stilevalProcessVectorItem",SEV_2);

  const STILSignalList      * sigList;   // ptr to the returned list of signals
  const STILVectorEventList * eventlist; // ptr to the returned list of vector events
  const STILWFCS            * pWFCSObj;  // the WFCS associated with the sigrefexpr
  sstring  sigexp = "";                  // The current sigref expression
  LONG sigCnt;                           // # signals in the signal list
  sstring sigName;                       // signal name of signal in the signal list
  STILEvent                   genEvent;  // vectoreventlist event (waveform edge @ time)

  // Get this sigrefexpr
  sigexp = (pVecItem->getSigRefExpr() )->getText();

  // Get a pointer to the list of signals for the sigrefexpr in the loaded envaluator
  sigList = globals.pSTILEE->evalSigRefExpr(*(pVecItem->getSigRefExpr()));

  // Get this vector's WFCS data
  pWFCSObj = pVecItem->getWFCS();

  // Get a pointer to the list of vector events in this evaluator for the signal list
  eventlist = globals.pSTILEE->evalWFCS(*pWFCSObj,(*sigList));


  // If creating an output file
  if (globals.options.createTTFile) {

    // How many signals are there on the siglist
    sigCnt = sigList->getCount();

    // For the number of signals in the signalist
    for (LONG i=0; i<sigCnt; i++) {

      // Get a signal name
      sigName   = (*sigList)[i].getName();
      // Output the signal name
      fprintf(globals.pTTFile, "%*s%s->", globals.indentation, " ", sigName.c_str());

      // For each of the events defined for a WFC:
      LONG numEvents = (*eventlist)[i].getCount();
      for (LONG numEvent=1; numEvent <= numEvents; ++numEvent)  {

        // Get the event for this signal
        genEvent = (*eventlist)[i].getEvent(numEvent);

        // Output the event
        fprintf(globals.pTTFile, "%c@%s,",
                stilEventMapToChar(genEvent),
                (*eventlist)[i].getTime(numEvent).eval().getText().c_str());
      }
      fprintf(globals.pTTFile, "\n");
    }
  }
}
