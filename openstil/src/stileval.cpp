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
 *     Revision 1.4  2006/02/28 21:05:00  joel1234567
 *     Fixed problem evaluating signals arrays arranged in decreasing order
 *
 *     Revision 1.3  2006/02/04 21:02:15  dsprague
 *     Fix stileval processing broken from previous segmentation fault fix
 *
 *     Revision 1.2  2006/02/02 01:45:58  dsprague
 *     Fix segmentation faults related to no PatternExec in the STIL stream
 *
 *     Revision 1.1.1.1  2006/01/10 18:53:39  joel1234567
 *     Initial checkin
 *
 *
 *****************************************************************************/

#include "stilcom.h"
#include "stilcomstr.h"
#include "stil.h"          // STIL interface
#include "stileval.h"      // STIL truthtable interface
#include "stil.h"          // STIL interface

#include "stilvectorblock.h"
#include "stilvector.h"
#include "stilcondition.h"

STILEvalGlobals globals;

///////////////////////////////////////////////////////////////////////////////
void showSyntax()
{
  TRACEID("showSyntax",SEV_2);

  MSG(NOID,("Syntax:"));
  MSG(NOID,("  stileval [-h] -I<stil input file> [-P<pattern name>] [-O<eval output file>]"));
  MSG(NOID,(""));
  MSG(NOID,("     -h                    Help (show command syntax)"));
  MSG(NOID,("     -I<stil input file>   STIL file to process. Required."));
  MSG(NOID,("     -O<eval output file>  Evaluated vector data file. Optional."));
  MSG(NOID,("     -P<pattern name>      Pattern block to evaluate. Optional."));
  MSG(NOID,("                            If undefined, process first PatternExec block)"));
}

///////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
// Process the flags, call the evaluator
///////////////////////////////////////////////////////////////////////////////
int main(LONG argc, char *argv[])
{

  TRACEID("main",SEV_2);

  globals.indentation = 0;
  globals.options.createTTFile = false;
  globals.options.fnameSTIL = "";

  //! Process all of the input parameters except the "function name"
  for (LONG i=1; i<argc; i++) {

    switch (argv[i][1]) {
      case 'h' : showSyntax();          // set abort RC
                 MSG(SEV_T,("Exiting."));
                 break;
      case 'I' : globals.options.fnameSTIL = &argv[i][2];
                 break;
      case 'O' : globals.options.fnameTT = &argv[i][2];
                 globals.options.createTTFile = true;
                 break;
      case 'P' : globals.options.patName = &argv[i][2];
                 break;
      default  : MSG(SEV_E,("Invalid parameter for STILEval : %s",argv[i]));
    } // switch

  } // for all arguments


  if (globals.options.fnameSTIL == "") {
    MSG(SEV_E,("Invalid parameters."));
    showSyntax();
    MSG(SEV_T,("Aborting."));
  }

  stilevalMain();

}

///////////////////////////////////////////////////////////////////////////////
// Iterate thru high-level STIL blocks to locate the desired STIL Pattern block
///////////////////////////////////////////////////////////////////////////////
//STILPattern* stilevalGetPattern(const sstring & patternName, const STIL & stilobj)
//{
//
//  TRACEID("stilevalGetPattern",SEV_2);
//
//  // Setup an overall iterator for the entire STIL file
//  STIL::ConstIterator stilIter;
//
//  // Get an instance
//  stilIter = stilobj.constIterator();
//
//  sstring quotedPatternName = "\"" + patternName + "\"";
//
//  // Iterate through top-level STIL blocks in STIL object until named block
//  //   is located
//  while (stilIter.isValid()) {
//    if ( ((*stilIter).getType() == STIL::Pattern) &&
//         ((*stilIter).getName() == patternName) )
//    {
//      return ((STILPattern*)(&(*stilIter)));
//    }
//    else if ( ((*stilIter).getType() == STIL::Pattern) &&
//              ((*stilIter).getName() == quotedPatternName) )
//    {
//      MSG(SEV_I,("Found matching pattern name in quotes (%s == %s).", patternName.c_str(), quotedPatternName.c_str()));
//      globals.options.patName = quotedPatternName;
//      return ((STILPattern*)(&(*stilIter)));
//    }
//
//    stilIter++;   // iterate to next STIL block entry
//  }
//
//  return NULL;
//
//}

///////////////////////////////////////////////////////////////////////////////
// Iterate thru high-level STIL blocks to locate the desired STIL Pattern block
///////////////////////////////////////////////////////////////////////////////
STILPattern* stilevalGetPattern(LONG patNum, const STIL & stilobj)
{

  TRACEID("stilevalGetPattern",SEV_2);

  LONG patIdx = 0;
  static bool done = false;

  if (done == true) { return NULL; }

  // Setup an overall iterator for the entire STIL file
  STIL::ConstIterator stilIter;

  // Get an instance
  stilIter = stilobj.constIterator();

  // Iterate through top-level STIL blocks in STIL object until named block
  //   is located
  while (stilIter.isValid()) {
    if ((*stilIter).getType() == STIL::Pattern)
    {
      sstring quotedPatternName = "\"" + globals.options.patName + "\"";

      //ignore the pattern number if name specified
      if (globals.options.patName != "") {
        if (globals.options.patName == (*stilIter).getName()) {
          //MSG(SEV_I,("MATCH! (%s == %s)", globals.options.patName.c_str(), quotedPatternName.c_str() ));
          done = true;
          return ((STILPattern*)(&(*stilIter)));
        }
        else if (quotedPatternName == (*stilIter).getName()) {
          MSG(SEV_I,("Using quoted pattern name (%s == %s)", globals.options.patName.c_str(), quotedPatternName.c_str() ));
          done = true;
          return ((STILPattern*)(&(*stilIter)));
        }
      }
      else if (patIdx == patNum) {
        return ((STILPattern*)(&(*stilIter)));
      }
      ++patIdx;
    }
    stilIter++;   // iterate to next STIL block entry
  }

  return NULL;

}


///////////////////////////////////////////////////////////////////////////////
// Open the output file (if specified),
// Read the STIL file,
// Process the Pattern block
// Close STIL file (& output file, if specified)
///////////////////////////////////////////////////////////////////////////////
void  stilevalMain()
{

  TRACEID("stilevalMain",SEV_2);

  STIL                          stilIn;


  //! Open the stil file for reading
  stilIn.open(globals.options.fnameSTIL, STIL::OPEN_READ, STIL_DEFAULT_PAT_BUF_SIZE);

  //! Process the Pattern block
  stilevalProcessPatterns(stilIn);

  //! Close the input STIL file
  stilIn.close();

}

///////////////////////////////////////////////////////////////////////////////
// Process an individual Pattern block statement
///////////////////////////////////////////////////////////////////////////////
void stilevalProcessPatternBlockStatement(const STILEntity & stmt)
{
  TRACEID("stilevalProcessPatternBlockStatement",SEV_2);

  const STILLoop*       pLoop;
  const STILShift*      pShift;
  const STILCall*       pCall;
  const STILProcedure*  pProc;
  const STILCondition*  pCond;
  const STILMacro*      pMacro;
  const STILMacroDef*   pMacroDef;

  LONG                  shiftCnt;


  //! Determine the STIL entity type and process accordingly
  switch (stmt.getType()) {
    case STIL::Ann         :
    case STIL::Stop          :
    case STIL::IddqTestPoint :
    case STIL::Goto          :
    case STIL::BreakPoint    :
    case STIL::UserKeywords  :
    case STIL::UserStatement :
    case STIL::UserBlock     :
    case STIL::Fixed         :
            // ignore these blocks in this example
            break;

    case STIL::WaveformTableRef : // reference to waveformtable to load
            // Load waveformtable reference into the eval engine for timing eval's
            globals.pCurrEE->loadWaveformTable(stmt.getValue());
            break;

    case STIL::Vector        : // "V {...}" block
            stilevalProcessVectorBlock((const STILVectorBlock*)&stmt);
            break;

    case STIL::Loop          : // "Loop NNN {...}" block
            if (globals.options.createTTFile) {
              fprintf(globals.pCurrTTFile, "%*sloop {\n", globals.indentation, " ");
              globals.indentation+=2;
            }

            pLoop = (const STILLoop*)&stmt;
            stilevalProcessSubPatternBlock(pLoop);

            if (globals.options.createTTFile) {
              globals.indentation-=2;
              fprintf(globals.pCurrTTFile, "%*s} // loop end\n", globals.indentation, " ");
            }
            break;

    case STIL::Shift         : // scan "Shift {...}" block
            if (globals.options.createTTFile) {
              fprintf(globals.pCurrTTFile, "%*sshift {\n", globals.indentation, " ");
              globals.indentation+=2;
            }

            pShift = (const STILShift*)&stmt;
            shiftCnt = pShift->getCount();
            if (shiftCnt == -1) {
              MSG(SEV_T,("No scan data in the scan matrix."));
            }
            //! Loop explicitly over all entries in this shift block
            for (LONG i=0; i < shiftCnt; i++) {
              //! Call the common pattern block processing code
              stilevalProcessSubPatternBlock(pShift);
            }

            if (globals.options.createTTFile) {
              globals.indentation-=2;
              fprintf(globals.pCurrTTFile, "%*s} // shift end\n", globals.indentation, " ");
            }
            break;

    case STIL::Call          : // procedure "Call <proc> {...}" block

           if (globals.options.createTTFile) {
              fprintf(globals.pCurrTTFile, "%*sproc {\n", globals.indentation, " ");
              globals.indentation+=2;
            }

            pCall = (const STILCall*)&stmt;
            // Setup for the procedure call in the evaluator
            pProc = globals.pCurrEE->callProcedure(*pCall);
            stilevalProcessSubPatternBlock(pProc);

            if (globals.options.createTTFile) {
              globals.indentation-=2;
              fprintf(globals.pCurrTTFile, "%*s} // proc end\n", globals.indentation, " ");
            }

            // Setup for procedure return in the evaluator-
            // When returning from a Procedure block, all vector states must be
            //  returned to their pre-Procedure call state. To accomplish this,
            //  the evaluator returns a STIL "Condition" statement so that the
            //  pins can be "conditioned" back to a pre-Procedure-call state in
            //  any evaluator consumers.
            pCond = globals.pCurrEE->returnProcedure();

            if (globals.options.createTTFile) {
              fprintf(globals.pCurrTTFile, "%*sproc_return_condition {\n", globals.indentation, " ");
              globals.indentation+=2;
            }

            // Process the returned Condition state to reset pins in the consumer
            stilevalProcessVectorBlock(pCond);

            if (globals.options.createTTFile) {
              globals.indentation-=2;
              fprintf(globals.pCurrTTFile, "%*s} // proc_return_condition end\n", globals.indentation, " ");
            }
            break;

    case STIL::Macro         : // Macrodef call "Macro <macro> {...}" block

            if (globals.options.createTTFile) {
              fprintf(globals.pCurrTTFile, "%*smacro {\n", globals.indentation, " ");
              globals.indentation+=2;
            }

            pMacro    = (const STILMacro*)&stmt;
            // Setup for the Macro call in the evaluator
            pMacroDef = globals.pCurrEE->callMacroDef(*pMacro);
            stilevalProcessSubPatternBlock(pMacroDef);

            if (globals.options.createTTFile) {
              globals.indentation-=2;
              fprintf(globals.pCurrTTFile, "%*s} // macro end\n", globals.indentation, " ");
            }

            // Setup for Macro return in the evaluator-
            // Unlike Procedure Call's, vector states do not need to be reset.
            // Any pinstates modified in the Macro are preserved after Macro processing.
            globals.pCurrEE->returnMacroDef();
            break;

    case STIL::Condition     : // "Condition {...}" block
            // Doesnt specify a vector to be applied, but rather specifies
            //  pinstates to initialize the current vector states.
            if (globals.options.createTTFile) {
              fprintf(globals.pCurrTTFile, "%*scondition {\n", globals.indentation, " ");
              globals.indentation+=2;
            }

            pCond = (const STILCondition*)&stmt;
            stilevalProcessVectorBlock(pCond);

            if (globals.options.createTTFile) {
              globals.indentation-=2;
              fprintf(globals.pCurrTTFile, "%*s} // end condition\n", globals.indentation, " ");
            }
            break;

  } // end switch

}


///////////////////////////////////////////////////////////////////////////////
// Iterate thru the Pattern block statements, evaluating vector statements
// NOTE: This if for only primary Pattern block statement in STIL, not Macros/Proc
///////////////////////////////////////////////////////////////////////////////
void stilevalProcessPatternBlock(const STILPatternBlock * pPatternBlock,
                                 LONG maxEnvIdx)
{
  TRACEID("stilevalProcessPatternBlock",SEV_2);

  STILPatternBlock::ConstIterator  patternIter;

  patternIter = pPatternBlock->constIterator();

  LONG envsToProcess = maxEnvIdx;

  // While there is valid pattern data to process
  while (patternIter.isValid())  {

    for (LONG eeNum = 0; eeNum < envsToProcess; ++eeNum) {

      // Use the env in the array. Otherwise, use the currently set env (for
      //  something like macro or proc)
      if (maxEnvIdx != 0) {
        globals.pCurrEE = globals.pSTILEEArr[eeNum];
        if (globals.options.createTTFile) {
          globals.pCurrTTFile = globals.pTTFileArr[eeNum];
        }
      }

      // Process this pattern block statement
      stilevalProcessPatternBlockStatement(*patternIter);


    } // end for all eval engines

    patternIter++;    // iterate to next Pattern block entity

  } // end while loop through pattern block

}

///////////////////////////////////////////////////////////////////////////////
// Iterate thru a Sub Pattern block -- Macros, Procedures, Loops,...
///////////////////////////////////////////////////////////////////////////////
void stilevalProcessSubPatternBlock(const STILPatternBlock * pPatternBlock)
{
  TRACEID("stilevalProcessPatternBlock",SEV_2);

  STILPatternBlock::ConstIterator  patternIter;

  patternIter = pPatternBlock->constIterator();

  // While there is valid pattern data to process
  while (patternIter.isValid())   {

    // Process this pattern block statement
    stilevalProcessPatternBlockStatement(*patternIter);

    patternIter++;    // iterate to next Pattern block entity

  } // end while loop through pattern block

}


///////////////////////////////////////////////////////////////////////////////
// Iterate thru the Pattern block, evaluating vector statements
///////////////////////////////////////////////////////////////////////////////
void stilevalProcessPatterns(STIL & stilobj)
{

  TRACEID("stilevalProcessPatterns",SEV_2);

  STILEvalEngine* pEE;  // The heart of the STIL pattern evaluator
  STILPattern * pPattern;

  // If no pattern name specified,
  //if (globals.options.patName == "") {
    LONG patIdx = 0;
    pPattern = stilevalGetPattern(0, stilobj);
    while (pPattern != NULL) {
      MSG(NOID,(""));
      MSG(NOID,(""));
      MSG(SEV_I,("Pattern #%d = %s", patIdx+1, pPattern->getName().c_str() ));
      //globals.options.patName = pPattern->getName();

      LONG pathIdx = 1;
      //pEE = stilobj.getEvalEngine(globals.options.patName, pathIdx);
      pEE = stilobj.getEvalEngine(pPattern->getName(), pathIdx);
      while (pEE != NULL) {
        MSG(SEV_I,("EvalEngine for env #%d loaded.", pathIdx));
        globals.pSTILEEArr.push_back(pEE);

        //! If output filename specified
        if (globals.options.createTTFile) {
          if (globals.options.createTTFile) {
            sstring filename = globals.options.fnameTT + ".pat" + NUM_STR(patIdx+1);
            filename = filename + ".env" + NUM_STR(pathIdx);
            MSG(SEV_I,("Output will be written to %s", filename.c_str()));
            //! Open the output truth table file
            globals.pCurrTTFile = fopen(filename.c_str(), "w");
            if (!globals.pCurrTTFile) {
              MSG(SEV_T,("Failed to open output file: %s",filename.c_str()));
            }
          }
          globals.pTTFileArr.push_back(globals.pCurrTTFile);
          //stilobj.printPatternPaths(globals.pCurrTTFile);
        }
        MSG(NOID,(""));

        ++pathIdx;
        //pEE = stilobj.getEvalEngine(globals.options.patName, pathIdx);
        pEE = stilobj.getEvalEngine(pPattern->getName(), pathIdx);
      }

      globals.pCurrEE = pEE; // save a global copy to avoid passing it around

      // Process the Pattern block statements
      stilevalProcessPatternBlock(pPattern, globals.pSTILEEArr.size());

      for (LONG e = 0; e < globals.pSTILEEArr.size(); ++e) {
        stilobj.destroyEvalEngine(globals.pSTILEEArr[e]);
        //! Close the output file
        if (globals.options.createTTFile) {
          //! Close the output tt file
          fclose(globals.pTTFileArr[e]);
        }
      }
      globals.pSTILEEArr.clear();
      globals.pTTFileArr.clear();

      //fprintf(globals.pCurrTTFile, "---------------------\n");

      ++patIdx;
      pPattern = stilevalGetPattern(patIdx, stilobj);
    }
  //}
  //// Otherwise, a Pattern block name was specified
  //else {
  //  pPattern = stilevalGetPattern(globals.options.patName, stilobj);
  //
  //  if (pPattern == NULL) {
  //    MSG(SEV_T,("Pattern '%s' could not be located in the STIL file.", globals.options.patName.c_str()));
  //  }
  //
  //  // Load up an evaluator for the named pattern
  //  pEE = stilobj.getEvalEngine(globals.options.patName);
  //  globals.pSTILEEArr.push_back(pEE);
  //
  //  globals.pCurrEE = pEE; // save a global copy to avoid passing it around
  //
  //  //// Locate clock pins
  //  //MSG(SEV_I,("Searching for clock pins."));
  //  //globals.pSTILEE->findClocks();
  //  //globals.pSTILEE->findScanClocks();
  //
  //  // Process the Pattern block statements
  //  stilevalProcessPatternBlock(pPattern, 1);
  //}

} // end process patterns

///////////////////////////////////////////////////////////////////////////////
// Process a vector (V {...}) statement
///////////////////////////////////////////////////////////////////////////////
void stilevalProcessVectorBlock(const STILVectorBlock *pVecBlock)
{
  TRACEID("stilevalProcessVectorBlock",SEV_2);

  if (globals.options.createTTFile) {
    fprintf(globals.pCurrTTFile, "%*svec {\n", globals.indentation, " ");
  }

  STILVector::ConstIterator vectorIter = pVecBlock->constIterator();

  // Iterate thru all of the Vector block contents
  while (vectorIter.isValid()) {

    //! Determine the entity type and process accordingly
    switch ((*vectorIter).getType()) {
      case STIL::Ann           :
      case STIL::UserKeywords  :
      case STIL::UserStatement :
      case STIL::UserBlock     :
        // ignore these blocks in this example
        break;

      case STIL::VectorItem    : stilevalProcessVectorItem((const STILVectorItem*)(&(*vectorIter)));
                                 break;

    } // end switch

    vectorIter++;    // iterate to next entity

  } // end while loop through vector block

  if (globals.options.createTTFile) {
    fprintf(globals.pCurrTTFile, "%*s} // end vec\n", globals.indentation, " ");
  }

}

///////////////////////////////////////////////////////////////////////////////
// Process a "VectorItem". Each vector item consists of a SigRefExpr and
//  the Waveform Character String (WFCS) associated with it.
///////////////////////////////////////////////////////////////////////////////
void stilevalProcessVectorItem(const STILVectorItem *pVecItem)
{
  TRACEID("stilevalProcessVectorItem",SEV_2);

  const STILSignalList      * pSigList;   // ptr to the returned list of signals
  const STILVectorEventList * pEventList; // ptr to the returned list of vector events
  const STILWFCS            * pWFCSObj;  // the WFCS associated with the sigrefexpr
  sstring  sigexp = "";                  // The current sigref expression
  LONG sigCnt;                           // # signals in the signal list
  sstring sigName;                       // signal name of signal in the signal list
  STILEvent                   genEvent;  // vectoreventlist event (waveform edge @ time)

  // Get this sigrefexpr
  sigexp = (pVecItem->getSigRefExpr() )->getText();

  // Get a pointer to the list of signals for the sigrefexpr in the loaded envaluator
  pSigList = globals.pCurrEE->evalSigRefExpr(*(pVecItem->getSigRefExpr()));

  // Get this vector's WFCS data
  pWFCSObj = pVecItem->getWFCS();

  // Get a pointer to the list of vector events in this evaluator for the signal list
  pEventList = globals.pCurrEE->evalWFCS(*pWFCSObj,(*pSigList));

  // If creating an output file
  if (globals.options.createTTFile) {

    // Make sure there were no errors during evalWFCS.
    // If there were, the #sigs!=#events
    if (pEventList->getCount() == pSigList->getCount()) {
      // How many signals are there on the siglist
      sigCnt = pSigList->getCount();

      // For the number of signals in the signalist
      for (LONG i=0; i<sigCnt; i++) {

        // Get a signal name
        sigName   = (*pSigList)[i].getName();
        // Output the signal name
        fprintf(globals.pCurrTTFile, "%*s%s->", globals.indentation, " ", sigName.c_str());

        // For each of the events defined for a WFC:
        LONG numEvents = (*pEventList)[i].getCount();
        for (LONG numEvent=1; numEvent <= numEvents; ++numEvent)  {

          // Get the event for this signal
          genEvent = (*pEventList)[i].getEvent(numEvent);

          // Output the event
          fprintf(globals.pCurrTTFile, "%c@%s,",
                  stilEventMapToChar(genEvent),
                  (*pEventList)[i].getTime(numEvent).eval().getText().c_str());
        }
        fprintf(globals.pCurrTTFile, "\n");
      }
    }
    // Errors inside evalWFCS- mismatched #sigs and #events
    else {
      MSG(NOID,("* Ignoring invalid WFCS evaluation."));
    }
  }
}
