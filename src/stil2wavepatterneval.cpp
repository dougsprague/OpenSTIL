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

#include "stil2wavepatterneval.h"
#include <algorithm>
#include <fstream>
#include <iterator>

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
void STIL2WAVEPatternEval::init()
{
  TRACEID(" STIL2WAVEPatternEval::init",SEV_2);

  // Only handle the 0th pattern environment- ignore the rest...
  if (getEnvIdx() == 0) {

    // Count the lines in the file, to report progress
    // Doesnt handle .gz files currently
    std::ifstream file(getSTIL()->getFileName().c_str());
    m_lineCnt = std::count(std::istreambuf_iterator<char>(file),
                           std::istreambuf_iterator<char>(), '\n');


    // Save ptr to timing (to get the Period for each WFT)
    m_pTiming = getCurrEvalEngine()->getLoadedTiming();
    if (m_pTiming == NULL) {
      MSG(SEV_T,("Error locating Timing block."));
    }

    m_numSigs = getSTIL()->getSignals()->getCount();
    m_wfcBuff.resize(m_numSigs, '?');
    m_wfcs = "";

    m_firstVec = true;
    m_validSignals.init();
    m_cycT0 = 0;
    m_conditionVec = false;
    m_shiftVec = false;
    m_totalShiftCnt = 0;
    m_currShiftCnt = 0;
    m_shiftBlockNum = 0;
    m_period = -1;

    // Output all of the signal mappings, and buffer them
    genSigs();

  }
  else {
    MSG(SEV_W,("STIL2WAVE only handles one Pattern environment. Multiple environments are found. Only the first will be used."));
  }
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
void STIL2WAVEPatternEval::genSigs()
{
  TRACEID(" STIL2WAVEPatternEval::genSigs",SEV_2);

  m_stilsig2vcdsig.resize(m_numSigs, "");

  // Output VCD header information
  cerr << "$date" << endl;
  cerr << "  Jan 27, 2006 12:00:00" << endl;
  cerr << "$end" << endl << endl;

  cerr << "$timescale" << endl;
  cerr << "  1 ns" << endl;
  cerr << "$end" << endl << endl;

  cerr << "$scope module stil $end" << endl;
  cerr << "$scope module signals $end" << endl;


  const STILSignals * pSig = getSTIL()->getSignals();
  STILSignalBlock::ConstIterator sigsIter;
  sigsIter = pSig->constIterator();

  int c = 33;
  while (sigsIter.isValid()) {
    if ((*sigsIter).getType() == STIL::Signal)
    {
      // chars 33->126 are allowable VCD caharacters (I think)
      // For now, just map the STIL signal to a VCD signal "name" which
      //  contains only a single character.
      // Multi-character VCD mapped signal names are allowable, but I will not
      //  implement them here (yet), for the sake of simplicity getting started.
      // But it wouldn't take much to add support for longer mapped signal names.
      // So- if (#sigs > (126-33)), then someone needs to do a little implementin'...
      const STILSignal & signal((const STILSignal&)(*sigsIter));
      if (signal.getFirstIndex() == -1) { // this is not a signal array
        cerr << "$var wire      1 " << (char)c << " ";
        cerr << signal.getName().c_str() << "  $end" << endl;
        m_stilsig2vcdsig[signal.getID()] = (char)c; // save the mapping
        ++c;
      }
      else { // this is an indexed array of signals
        for (LONG i = signal.getFirstIndex();
             i <= signal.getLastIndex();
             ++i) // assumes an incrementing array, like A[1..3]. Will not work for A[3..1]
        {
          cerr << "$var wire      1 " << (char)c << " ";
          // GTKwave doesn't present let me view the signals if they are grouped
          //  as an array. Maybe I am outputting some illegal VCD here, or
          //  maybe there is a special tag needed for arrays? I'm not much
          //  of a VCD guru...
          //cerr << (*sigsIter).getName().c_str() << "[" << i << "]"
          //     << "  $end" << endl;
          // Instead of giving the name with brackets, put in a "__"
          cerr << (*sigsIter).getName().c_str() << "__" << i
               << "  $end" << endl;
          m_stilsig2vcdsig[signal.getID() + (i-signal.getFirstIndex())] = (char)c; // save the mapping
          ++c;
        }
      }
      if (c >= 127) { MSG(SEV_T,("out of characters for signals")); } //stubbed for now
    }

    sigsIter++;   // iterate to next STIL block entry
  }


  cerr << "$enddefinitions $end" << endl;
  cerr << "$dumpvars" << endl;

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
void STIL2WAVEPatternEval::processShift(const STILShift* pShift)
{
  TRACEID("STIL2WAVEPatternEval::processShift",SEV_2);

  // only handle the 0th pattern environment- ignore the rest...
  if (getEnvIdx() > 0)  return;

  m_shiftVec = true;
  m_totalShiftCnt = pShift->getCount();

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
void STIL2WAVEPatternEval::processShiftEnd(const STILShift * pShift)
{
  TRACEID("STIL2WAVEPatternEval::processShiftEnd",SEV_2);

  // only handle the 0th pattern environment- ignore the rest...
  if (getEnvIdx() > 0)  return;

  m_shiftVec = false;
  m_currShiftCnt = 0;
  m_shiftBlockNum++;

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
void STIL2WAVEPatternEval::processVector(const STILVector* pVec)
{
  TRACEID("STIL2WAVEPatternEval::processVector",SEV_2);

  // only handle the 0th pattern environment- ignore the rest...
  if (getEnvIdx() > 0)  return;

  processVectorBlock(pVec);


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
void STIL2WAVEPatternEval::processVectorEnd(const STILVector* pVec)
{

  TRACEID("STIL2WAVEPatternEval::processVectorEnd",SEV_2);

  // only handle the 0th pattern environment- ignore the rest...
  if (getEnvIdx() > 0)  return;

  processVectorBlockEnd(pVec);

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
void STIL2WAVEPatternEval::processVectorBlock(const STILVectorBlock* pVec)
{
  TRACEID("STIL2WAVEPatternEval::processVectorBlock",SEV_2);

  // only handle the 0th pattern environment- ignore the rest...
  if (getEnvIdx() > 0)  return;

  // If its a shift block, output someinfo so the user can see how the processing
  // is goind. May be obnoxious for really large shift blocks...
  if (m_shiftVec) {
    MSG(NOID,("shift[%d]: %d/%d", m_shiftBlockNum, m_currShiftCnt, m_totalShiftCnt ));
    ++m_currShiftCnt;
  } else {
    MSG(NOID,("line %d/%d", pVec->getLineNumber(), m_lineCnt ));
  }

}



//--------------------------------------------------------------------------
//!
//!\brief   Convert all buffered WFC data into VCD data
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
void STIL2WAVEPatternEval::processVectorBlockEnd(const STILVectorBlock* pVec)
{

  TRACEID("STIL2WAVEPatternEval::processVectorBlockEnd",SEV_2);

  // only handle the 0th pattern environment- ignore the rest...
  if (getEnvIdx() > 0)  return;

  // If this is the first vector that is processed, generate the list of valid
  //  signals for this pattern, and generate a sigref expr which corresponds to
  //  those signals.
  if (m_firstVec) {
    genValidSignalSigRef();
    m_firstVec = false;
  }

  // convert buffered WFC's into complete WFC string
  genWFCS();

  // convert buffered data into complete list of sigs & events
  const STILSignalList      * pSigList;   // ptr to the returned list of signals
  LONG sigCnt;                            // # signals in the signal list
  const STILVectorEventList * pVEL;       // ptr to list of vec events
  STILEvent                   genEvent;   // vectoreventlist event (waveform edge @ time)

  // maps each time in the current cycle to a VCD string of events for that time
  std::map<LONG, sstring> m_wfevents;

  // Get a pointer to the list of signals for the sigrefexpr in the loaded envaluator
  pSigList = getCurrEvalEngine()->evalSigRefExpr(m_validSignals);

  // Get a pointer to the list of vector events
  STILWFCS wfcsObj;
  STILWFCSItem wfcsItem;
  wfcsItem.setValue(m_wfcs);
  wfcsObj.addWFCSItem(wfcsItem);
  pVEL = getCurrEvalEngine()->evalWFCS(wfcsObj, *pSigList);

  // Verify the eval was successful
  if (pVEL->getCount() != pSigList->getCount()) {
    MSG(SEV_E,("Number of evaluated signals does not match the number of WFC's"));
    return;
  }


  sstring vcdSigName;
  sstring vcdEvent;
  LONG    vcdTime;
  // For the number of signals in the signalist
  for (LONG i=0; i<pSigList->getCount(); i++) {

    // Get the mapped VCD signal name
    vcdSigName = m_stilsig2vcdsig[(*pSigList)[i].getID()];

    // For each of the events defined for a WFC:
    LONG numEvents = (*pVEL)[i].getCount();
    const STILVectorEvent * pVecEvent = &((*pVEL)[i]);
    LONG firstEvent = 1;
    // If its a Condition block, just process the last event specified in the
    // waveform, as a pre-conditioning of the next vector
    if (m_conditionVec) { firstEvent = numEvents; }
    for (LONG numEvent=firstEvent; numEvent <= numEvents; ++numEvent)  {

      // Get the first waveform edge event
      genEvent = pVecEvent->getEvent(numEvent);

      vcdEvent = mapEvent2Char(genEvent);

      // Get the time for the waveform edge event
      if (!m_conditionVec) {
        vcdTime = m_cycT0 +
                  atoi(pVecEvent->getTime(numEvent).eval().getText().c_str());
      } else {
        // Dont offset the cycle time if we're just processing a Condition
        vcdTime = m_cycT0;
      }

      m_wfevents[vcdTime] += (vcdEvent + vcdSigName + "\n");

    }

  }


  // Iterate through each of the times in the hash, and output the string
  //  of events for that time
  for (std::map<LONG, sstring>::const_iterator eventsIter = m_wfevents.begin();
       eventsIter != m_wfevents.end();
       ++eventsIter)
  {
    cerr << "#" << (*eventsIter).first << endl  // print the time
         << (*eventsIter).second;                 // print the signals & events
  }

  m_wfevents.clear();

  // Dont advance the cycle time if we're just processing a Condition
  if (!m_conditionVec) m_cycT0 += m_period;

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
void STIL2WAVEPatternEval::processCondition(const STILCondition* pCond)
{
  TRACEID("STIL2WAVEPatternEval::processCond",SEV_2);

  // only handle the 0th pattern environment- ignore the rest...
  if (getEnvIdx() > 0)  return;

  m_conditionVec = true;

  processVectorBlock((STILVectorBlock*)pCond);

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
void STIL2WAVEPatternEval::processConditionEnd(const STILCondition* pCond)
{
  TRACEID("STIL2WAVEPatternEval::processCondEnd",SEV_2);

  // only handle the 0th pattern environment- ignore the rest...
  if (getEnvIdx() > 0)  return;

  processVectorBlockEnd((STILVectorBlock*)pCond);
  m_conditionVec = false;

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
void STIL2WAVEPatternEval::processVectorItem(const STILVectorItem* pVecItem)
{

  // this buffers the WFC data

  TRACEID("STIL2WAVEPatternEval::processVectorItem",SEV_2);

  // only handle the 0th pattern environment- ignore the rest...
  if (getEnvIdx() > 0)  return;

  const STILSignalList      * pSigList;   // ptr to the returned list of signals
  LONG sigCnt;                            // # signals in the signal list
  const STILVectorEventList * pVEL;       // ptr to list of vec events
  STILEvent                   genEvent;   // vectoreventlist event (waveform edge @ time)

  // Get a pointer to the list of signals for the sigrefexpr in the loaded envaluator
  pSigList = getCurrEvalEngine()->evalSigRefExpr(*(pVecItem->getSigRefExpr()));

  // Get a pointer to the list of vector events
  // This would be a perfect candidate for my new resolveWFCS function:
  // I don't need a VectorEventList at this point- just a list of resolved WFC's.
  // Currently, however, I can only get that with a call to evalWFCS, which
  //  generates the full vectoreventlist along with corresponding WFC's.
  pVEL = getCurrEvalEngine()->evalWFCS(*pVecItem->getWFCS(), *pSigList);

  // How many signals are there on the siglist
  sigCnt = pSigList->getCount();

  // Verify the eval was successful
  if (pVEL->getCount() != pSigList->getCount()) {
    MSG(SEV_E,("Number of evaluated signals does not match the number of WFC's"));
    return;
  }


  sstring vcdSigName;
  sstring vcdEvent;
  LONG    vcdTime;
  // For the number of signals in the signalist
  for (LONG i=0; i<sigCnt; i++) {
    // Buffer the resolved WFC
    m_wfcBuff[(*pSigList)[i].getID()] = ((*pVEL)[i]).getWFC();
  }

}


//--------------------------------------------------------------------------
//!
//!\brief   Each time a new waveform table is specified, get the new cycle time
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
void STIL2WAVEPatternEval::processWaveformTableRef(const sstring & ref)
{
  TRACEID(" STIL2WAVEPatternEval::processWaveformTableRef",SEV_2);

  // it might be a good idea to cache this time away somewhere, so I dont need
  //  to keep finding the waveformtable and re-evaulating the period time.

  // only handle the 0th pattern environment- ignore the rest...
  if (getEnvIdx() > 0)  return;

  STILTiming::ConstIterator timIter;
  timIter = m_pTiming->constIterator();
  LONG lastPeriod = m_period;

  // loop thru timing block until desired wft is found
  while (timIter.isValid()) {
    if ( ((*timIter).getType() == STIL::WaveformTable) &&
         ((*timIter).getName() == ref) )
    {
      // get the wft's period
      m_period = atoi(((const STILWaveformTable&)(*timIter)).getPeriod().eval().getText().c_str());
      if (lastPeriod != m_period) { // only output if period changes
        MSG(SEV_I,("Period=%d, WaveformTable=%s", m_period, ref.c_str())); // always assume 'ns' units for now
      }
    }

    timIter++;   // iterate to next STIL block entry
  }

  if (m_period == -1) {
    MSG(SEV_T,("Error locating WaveformTable block."));
  }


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
sstring  STIL2WAVEPatternEval::mapEvent2Char(const STILEvent & genEvent)
{
  TRACEID(" STIL2WAVEPatternEval::outputEvent",SEV_2);

  switch (genEvent) {
    case ForceDown:
    case CompareLow:
    case CompareLowWindow:
      //if (!m_conditionVec)
        return "0";
      break;

    case ForceUp:
    case CompareHigh:
    case CompareHighWindow:
      //if (!m_conditionVec)
        return "1";
      break;

    case ForceOff:
      //if (!m_conditionVec)
        return "z";
      break;

    case CompareUnknown:
      //if (!m_conditionVec)
        return "x";
      break;

    default :
      MSG(SEV_E,("unknown value '%c'", stilEventMapToChar(genEvent) ));
      break;
  }

  return "x";  // unknown event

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
void STIL2WAVEPatternEval::genValidSignalSigRef()
{

  TRACEID("STIL2WAVEPatternEval::genValidSignalSigRef",SEV_2);

  // I could also use this function in place of genSigs. Currently, genSigs
  // will create a Signal in the VCD for every signal, even if it is unused.
  // Not sure which is better- only put used signals in VCD, or all signals?

  const STILSignals * pSigs = getSTIL()->getSignals();
  STILSignalBlock::ConstIterator sigsIter;
  sigsIter = pSigs->constIterator();

  int c = 33;
  while (sigsIter.isValid()) {
    const STILSignal & signal((const STILSignal&)(*sigsIter));
    if ( (signal.getType() == STIL::Signal) && (m_wfcBuff[signal.getID()] != '?') )
    {
      const STILSignal & signal((const STILSignal&)(*sigsIter));
      if (m_validSignals.getText().size()) { m_validSignals.addOp(STILSigRefExpr::Plus); }
      // Verify that this is working with arrays of signals
      m_validSignals.addId(signal.getName(), signal.getFirstIndex(), signal.getLastIndex());
    }

    sigsIter++;   // iterate to next STIL block entry
  }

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
void STIL2WAVEPatternEval::genWFCS()
{

  TRACEID("STIL2WAVEPatternEval::genWFCS",SEV_2);

  m_wfcs = m_wfcBuff;
  LONG i;
  while ((i = m_wfcs.find('?')) > -1) {
    m_wfcs.erase(i,1); // remove any unused signals (?'s)
  }

}

