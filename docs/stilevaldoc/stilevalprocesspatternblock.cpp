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
// Iterate thru the Pattern block statements, evaluating vector statements
///////////////////////////////////////////////////////////////////////////////
void stilevalProcessPatternBlock(const STILPatternBlock * pPatternBlock)
{
  TRACEID("stilevalProcessPatternBlock",SEV_2);

  STILPatternBlock::ConstIterator  patternIter;

  const STILLoop*       pLoop;
  const STILShift*      pShift;
  const STILCall*       pCall;
  const STILProcedure*  pProc;
  const STILCondition*  pCond;
  const STILMacro*      pMacro;
  const STILMacroDef*   pMacroDef;

  LONG                  shiftCnt;

  patternIter = pPatternBlock->constIterator();

  // While there is valid pattern data to process
  while (patternIter.isValid())
  {
    //! Determine the STIL entity type and process accordingly
    switch ((*patternIter).getType()) {
      case STIL::Ann           :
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
         globals.pSTILEE->loadWaveformTable((*patternIter).getValue());
        break;

      case STIL::Vector        : // "V {...}" block
        stilevalProcessVectorBlock((const STILVectorBlock*)&(*patternIter));
        break;

      case STIL::Loop          : // "Loop NNN {...}" block
        if (globals.options.createTTFile) {
          fprintf(globals.pTTFile, "%*sloop {\n", globals.indentation, " ");
          globals.indentation+=2;
        }

        pLoop = (const STILLoop*)&(*patternIter);
        stilevalProcessPatternBlock(pLoop);

        if (globals.options.createTTFile) {
          globals.indentation-=2;
          fprintf(globals.pTTFile, "%*s} // loop end\n", globals.indentation, " ");
        }
        break;

      case STIL::Shift         : // scan "Shift {...}" block
        if (globals.options.createTTFile) {
          fprintf(globals.pTTFile, "%*sshift {\n", globals.indentation, " ");
          globals.indentation+=2;
        }

        pShift = (const STILShift*)&(*patternIter);
        shiftCnt = pShift->getCount();
        if (shiftCnt == -1) {
          MSG(SEV_T,("No scan data in the scan matrix."));
        }
        //! Loop explicitly over all entries in this shift block
        for (LONG i=0; i < shiftCnt; i++) {
          //! Call the common pattern block processing code
          stilevalProcessPatternBlock(pShift);
        }

        if (globals.options.createTTFile) {
          globals.indentation-=2;
          fprintf(globals.pTTFile, "%*s} // shift end\n", globals.indentation, " ");
        }
        break;

      case STIL::Call          : // procedure "Call <proc> {...}" block

        if (globals.options.createTTFile) {
          fprintf(globals.pTTFile, "%*sproc {\n", globals.indentation, " ");
          globals.indentation+=2;
        }

        pCall = (const STILCall*)&(*patternIter);
        // Setup for the procedure call in the evaluator
        pProc = globals.pSTILEE->callProcedure(*pCall);
        stilevalProcessPatternBlock(pProc);

        if (globals.options.createTTFile) {
          globals.indentation-=2;
          fprintf(globals.pTTFile, "%*s} // proc end\n", globals.indentation, " ");
        }

        // Setup for procedure return in the evaluator-
        // When returning from a Procedure block, all vector states must be
        //  returned to their pre-Procedure call state. To accomplish this,
        //  the evaluator returns a STIL "Condition" statement so that the
        //  pins can be "conditioned" back to a pre-Procedure-call state in
        //  any evaluator consumers.
        pCond = globals.pSTILEE->returnProcedure();

        if (globals.options.createTTFile) {
          fprintf(globals.pTTFile, "%*sproc_return_condition {\n", globals.indentation, " ");
          globals.indentation+=2;
        }

        // Process the returned Condition state to reset pins in the consumer
        stilevalProcessVectorBlock(pCond);

        if (globals.options.createTTFile) {
          globals.indentation-=2;
          fprintf(globals.pTTFile, "%*s} // proc_return_condition end\n", globals.indentation, " ");
        }
        break;

      case STIL::Macro         : // Macrodef call "Macro <macro> {...}" block

        if (globals.options.createTTFile) {
          fprintf(globals.pTTFile, "%*smacro {\n", globals.indentation, " ");
          globals.indentation+=2;
        }

        pMacro    = (const STILMacro*)&(*patternIter);
        // Setup for the Macro call in the evaluator
        pMacroDef = globals.pSTILEE->callMacroDef(*pMacro);
        stilevalProcessPatternBlock(pMacroDef);

        if (globals.options.createTTFile) {
          globals.indentation-=2;
          fprintf(globals.pTTFile, "%*s} // macro end\n", globals.indentation, " ");
        }

        // Setup for Macro return in the evaluator-
        // Unlike Procedure Call's, vector states do not need to be reset.
        // Any pinstates modified in the Macro are preserved after Macro processing.
        globals.pSTILEE->returnMacroDef();
        break;

      case STIL::Condition     : // "Condition {...}" block
        // Doesnt specify a vector to be applied, but rather specifies
        //  pinstates to initialize the current vector states.
        if (globals.options.createTTFile) {
          fprintf(globals.pTTFile, "%*scondition {\n", globals.indentation, " ");
          globals.indentation+=2;
        }

        pCond = (const STILCondition*)&(*patternIter);
        stilevalProcessVectorBlock(pCond);

        if (globals.options.createTTFile) {
          globals.indentation-=2;
          fprintf(globals.pTTFile, "%*s} // end condition\n", globals.indentation, " ");
        }
        //stilevalProcessCondition((const STILCondition*)&(*patternIter));
        break;

    } // end switch

    patternIter++;    // iterate to next Pattern block entity

  } // end while loop through pattern block

}
