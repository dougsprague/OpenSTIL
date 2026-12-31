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

#include "stilpatterneval.h"
using namespace std;

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILPatternEval::~STILPatternEval()
{
}

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
void STILPatternEval::open(const string & filename)
{
  m_stilobj.open(filename, STIL::OPEN_READ, STIL_DEFAULT_PAT_BUF_SIZE);
}

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
void STILPatternEval::close()
{

  for (LONG e = 0; e < m_pEvalEngs.size(); ++e) {
    m_stilobj.destroyEvalEngine(m_pEvalEngs[e]);
    m_pEvalEngs.clear();
  }

  m_stilobj.close();

}


//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return (STILPattern*)
//!
//--------------------------------------------------------------------------
STILPattern* STILPatternEval::getPattern(LONG patNum)
{
  TRACEID("STILPatternEval::getPattern",SEV_2);

  // Setup an overall iterator for the entire STIL file
  STIL::Iterator stilIter = m_stilobj.iterator();
  LONG currPatIdx = 0;

  // Iterate through top-level STIL blocks in STIL object until named block
  //   is located
  while (stilIter.isValid()) {
    if ((*stilIter).getType() == STIL::Pattern)
    {
      if (currPatIdx == patNum) { return ((STILPattern*)(&(*stilIter))); }
      ++currPatIdx;
    }
    stilIter++;   // iterate to next STIL block entry
  }

  return NULL;

}


//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return  (bool)
//!
//--------------------------------------------------------------------------
bool STILPatternEval::loadPattern(LONG patNum)
{

  TRACEID("STILPatternEval::loadPattern",SEV_2);

  m_pPattern = getPattern(patNum);
  if (m_pPattern == NULL) return false;

  MSG(SEV_I,("Pattern[%d] = %s", patNum, m_pPattern->getName().c_str() ));

  // load all evaluation engines for the current pattern
  LONG pathIdx = 1;
  m_currEnvIdx = 0;
  m_pCurrEvalEng = m_stilobj.getEvalEngine(m_pPattern->getName(), pathIdx);
  while (m_pCurrEvalEng != NULL) {
    MSG(SEV_I,("EvalEngine for env #%d loaded.", pathIdx));
    m_pEvalEngs.push_back(m_pCurrEvalEng);
    init();

    // get next EE, if possible
    ++pathIdx;
    ++m_currEnvIdx;
    m_pCurrEvalEng = m_stilobj.getEvalEngine(m_pPattern->getName(), pathIdx);

  }

  return true;

}

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
void  STILPatternEval::evaluate()
{
  TRACEID("STILPatternEval::evaluate",SEV_2);

  // Process the Pattern block statements,
  // iterate thru the pattern block
  iterPatternBlock();

}

//--------------------------------------------------------------------------
//!
//!\brief   Iterate thru Pattern, process each pattern statement across ALL eval engines
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
void STILPatternEval::iterPatternBlock()
{
  TRACEID("STILPatternEval::iterPatternBlock",SEV_2);

  STILPatternBlock::ConstIterator  patternIter;

  patternIter = m_pPattern->constIterator();

  LONG envsToProcess = m_pEvalEngs.size();


  // While there is valid pattern data to process
  while (patternIter.isValid())  {

    for (LONG eeNum = 0; eeNum < envsToProcess; ++eeNum) {

      m_currEnvIdx = eeNum;
      m_pCurrEvalEng = m_pEvalEngs[eeNum];

      // Process this pattern block statement
      iterPatternBlockStatements(*patternIter);

    } // end for all eval engines

    patternIter++;    // iterate to next Pattern block entity

  } // end while loop through pattern block
}

//--------------------------------------------------------------------------
//!
//!\brief  Iterate thru sub-Pattern, process each pattern statement using ONLY the CURRENT eval engine
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
void STILPatternEval::iterSubPatternBlock(const STILPatternBlock * pPatternBlock)
{
  TRACEID("STILPatternEval::iterSubPatternBlock",SEV_2);

  STILPatternBlock::ConstIterator  patternIter;

  patternIter = pPatternBlock->constIterator();

  // While there is valid pattern data to process
  while (patternIter.isValid())   {

    // Process this pattern block statement
    iterPatternBlockStatements(*patternIter);

    patternIter++;    // iterate to next Pattern block entity

  } // end while loop through pattern block

}


//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
void STILPatternEval::iterPatternBlockStatements(const STILEntity & stmt)
{
  TRACEID("STILPatternEval::iterPatternBlockStatements",SEV_2);

  LONG                  shiftCnt;
  const STILShift*      pShift;
  const STILCall*       pCall;
  const STILProcedure*  pProc;
  const STILCondition*  pCond;
  const STILMacro*      pMacro;
  const STILMacroDef*   pMacroDef;

  //! Determine the STIL entity type and process accordingly
  switch (stmt.getType()) {
    case STIL::Ann           :
    case STIL::Stop          :
    case STIL::IddqTestPoint :
    case STIL::Goto          :
    case STIL::BreakPoint    :
    case STIL::UserKeywords  :
    case STIL::UserStatement :
    case STIL::UserBlock     :
    case STIL::Fixed         :
            // ignore these blocks for now
            break;

    case STIL::WaveformTableRef : // reference to waveformtable to load
            // Load waveformtable reference into the eval engine for timing eval's
            m_pCurrEvalEng->loadWaveformTable(stmt.getValue());
            processWaveformTableRef(stmt.getValue());
            break;

    case STIL::Vector        : // "V {...}" block
            processVector((const STILVector*)&stmt);
            iterVectorBlock((const STILVectorBlock*)&stmt);
            processVectorEnd((const STILVector*)&stmt);
            break;

    case STIL::Loop          : // "Loop NNN {...}" block
            //processLoop
            iterSubPatternBlock((const STILLoop*)&stmt);
            //processLoopEnd??
            break;

    case STIL::Shift         : // scan "Shift {...}" block
            pShift = (const STILShift*)&stmt;
            processShift(pShift);
            shiftCnt = pShift->getCount();
            if (shiftCnt == -1) {
              MSG(SEV_T,("No scan data in the scan matrix."));
            }
            //! Loop explicitly over all entries in this shift block
            for (LONG i=0; i < shiftCnt; i++) {
              //! Call the common pattern block processing code
              iterSubPatternBlock(pShift);
            }
            processShiftEnd(pShift);
            break;

    case STIL::Call          : // procedure "Call <proc> {...}" block
            pCall = (const STILCall*)&stmt;
            // Setup for the procedure call in the evaluator
            pProc = m_pCurrEvalEng->callProcedure(*pCall);
            if (pProc == NULL) {
              MSG(SEV_T,("Unable to continue without the called Procedure. %s",stmt.getParseInfo().c_str()));
            }
            iterSubPatternBlock(pProc);

            // Setup for procedure return in the evaluator-
            // When returning from a Procedure block, all vector states must be
            //  returned to their pre-Procedure call state. To accomplish this,
            //  the evaluator returns a STIL "Condition" statement so that the
            //  pins can be "conditioned" back to a pre-Procedure-call state in
            //  any evaluator consumers.
            pCond = m_pCurrEvalEng->returnProcedure();

            // Process the returned Condition state to reset pins in the consumer
            processCondition(pCond);
            iterVectorBlock((const STILVectorBlock*)pCond);
            processConditionEnd(pCond);

            break;

    case STIL::Macro         : // Macrodef call "Macro <macro> {...}" block
            pMacro    = (const STILMacro*)&stmt;
            // Setup for the Macro call in the evaluator
            pMacroDef = m_pCurrEvalEng->callMacroDef(*pMacro);
            if (pMacroDef == NULL) {
              MSG(SEV_T,("Unable to continue without the called MacroDef. %s",stmt.getParseInfo().c_str()));
            }
            iterSubPatternBlock(pMacroDef);

            // Setup for Macro return in the evaluator-
            // Unlike Procedure Call's, vector states do not need to be reset.
            // Any pinstates modified in the Macro are preserved after Macro processing.
            m_pCurrEvalEng->returnMacroDef();
            break;

    case STIL::Condition     : // "Condition {...}" block

            pCond = (const STILCondition*)&stmt;
            processCondition(pCond);
            iterVectorBlock((const STILVectorBlock*)pCond);
            processConditionEnd(pCond);

            break;

  default:
            MSG(SEV_E,("Unrecognized pattern block statement."));
            break;

  } // end switch

}


//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
void STILPatternEval::iterVectorBlock(const STILVectorBlock* pVecBlock)
{

  TRACEID("STILPatternEval::iterVectorBlock",SEV_2);

  STILVector::ConstIterator vectorIter = pVecBlock->constIterator();

  // Iterate thru all of the Vector block contents
  while (vectorIter.isValid()) {

    //! Determine the entity type and process accordingly
    switch ((*vectorIter).getType()) {
      case STIL::Ann           :
      case STIL::UserKeywords  :
      case STIL::UserStatement :
      case STIL::UserBlock     :
        // ignore these blocks for now
        break;

      case STIL::VectorItem    : processVectorItem((const STILVectorItem*)(&(*vectorIter)));
                                 break;

    } // end switch

    vectorIter++;    // iterate to next entity

  } // end while loop through vector block

}

//--------------------------------------------------------------------------
// These provide no base functionality- the real use comes in the overloaded
//  implementation:
//--------------------------------------------------------------------------
void STILPatternEval::init() { } // call when processing begins
void STILPatternEval::processVector(const STILVector*) { }
void STILPatternEval::processVectorEnd(const STILVector*) { }
void STILPatternEval::processCondition(const STILCondition*)   { }
void STILPatternEval::processConditionEnd(const STILCondition*) { }
void STILPatternEval::processShift(const STILShift*)   { }
void STILPatternEval::processShiftEnd(const STILShift*) { }
void STILPatternEval::processVectorItem(const STILVectorItem*) { }
void STILPatternEval::processWaveformTableRef(const std::string &) { }
