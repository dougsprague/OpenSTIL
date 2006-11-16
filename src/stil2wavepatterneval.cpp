#include "stil2wavepatterneval.h"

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

  // only handle the 0th pattern environment- ignore the rest...
  if (getEnvIdx() == 0) {

    // doesnt handle .gz files currently (just need to check for .gz extension, then use:
    //cmd = "gunzip -c " + getSTIL()->getFileName() + " | wc -l";
    string cmd;
    cmd = "wc -l " + getSTIL()->getFileName();
    char buff[1024];
    FILE * pipe = popen(cmd.c_str(), "r");
    fgets(buff, 1023, pipe);
    m_lineCnt = atoi(buff);
    pclose(pipe);


    // Save ptr to timing (for Period)
    saveTiming();
    m_currTime = 0;
    m_conditionVec = false;
    m_shiftVec = false;
    m_totalShiftCnt = 0;
    m_currShiftCnt = 0;
    m_shiftBlockNum = 0;
    m_period = -1;

    // Output all of the signals
    genSigs();

  }
  else {
    MSG(SEV_I,("STIL2WAVE only handles one pattern environment. Multiple environments are found. Only the first will be used."));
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

  const STILSignals * pSig = getSTIL()->getSignals();
  m_numSigs = pSig->getCount();
  m_currPinEdge.resize(m_numSigs, 0);
  m_pinEvents.resize(m_numSigs, NULL);
  m_wfcs.resize(m_numSigs, '-');
  m_buffwfcs.resize(m_numSigs, '-');

  // Output all of the signals
  //for (long p = 0; p < m_numSigs; ++p) {
  //  m_currPinEdge[p] = 0; // 0 means no data (edges start @ 1)
  //}

  cerr << "$date" << endl;
  cerr << "  Jan 27, 2006 12:00:00" << endl;
  cerr << "$end" << endl << endl;

  cerr << "$timescale" << endl;
  cerr << "  1 ns" << endl;
  cerr << "$end" << endl << endl;

  cerr << "$scope module stil $end" << endl;
  cerr << "$scope module signals $end" << endl;


  STILSignalBlock::ConstIterator sigsIter;
  sigsIter = pSig->constIterator();

  int c = 33;
  while (sigsIter.isValid()) {
    if ((*sigsIter).getType() == STIL::Signal)
    {
      // chars 33->126 are allowable (I think)
      // for now, just allow 1 char for name. But if # sigs > (126-33), then
      //  I can move to 2 chars or 3 chars, etc... For now, just use 1 char.
      // *Need to handle arrays too...
      cerr << "$var wire      1 " << (char)c << " "
            << (*sigsIter).getName().c_str() << "  $end" << endl;
      ++c;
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
void STIL2WAVEPatternEval::saveTiming()
{
  TRACEID(" STIL2WAVEPatternEval::saveTiming",SEV_2);

  m_pTiming = getCurrEvalEngine()->getLoadedTiming();

  if (m_pTiming == NULL) {
    MSG(SEV_T,("Error locating Timing block."));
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

  m_explicit.clear();
  m_explicit.resize(m_numSigs, false);


  if (m_shiftVec) {
    MSG(NOID,("shift[%d]: %d/%d", m_shiftBlockNum, m_currShiftCnt, m_totalShiftCnt ));
    ++m_currShiftCnt;
  } else {
    MSG(NOID,("line %d/%d", pVec->getLineNumber(), m_lineCnt ));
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
void STIL2WAVEPatternEval::processVectorBlockEnd(const STILVectorBlock* pVec)
{

  TRACEID("STIL2WAVEPatternEval::processVectorBlockEnd",SEV_2);

  //**There's still a lot of debug messages in here...

  // only handle the 0th pattern environment- ignore the rest...
  if (getEnvIdx() > 0)  return;

  const STILSignals * pSig = getSTIL()->getSignals();
  STILSignals::ConstIterator sigIter = pSig->constIterator();
  // should only need to do this once and save it as private member.
  // for now, I'm doing it every time...
  STILSigRefExpr sigref;
  sigref.addId((*sigIter).getName());
  sigIter++;
  while (sigIter.isValid()) {
    sigref.addOp(STILSigRefExpr::Plus);
    sigref.addId((*sigIter).getName());
    sigIter++;
  }

  //MSG(SEV_I,("sigref=%s", sigref.getText().c_str() ));
  const STILSignalList * sigList = getCurrEvalEngine()->evalSigRefExpr(sigref);


  STILWFCSItem wfcsItem;
  sstring wfcsStr("");
  for (LONG pinid = 0; pinid < m_numSigs; ++pinid) {
    // if explicitly assigned WFC in this vector, use the assigned value during
    //  evaluation.
    if (m_explicit[pinid]) { wfcsStr += m_wfcs[pinid]; }
    // Otherwise use the buffered WFC
    else { wfcsStr += m_buffwfcs[pinid]; }
  }
  wfcsItem.setValue(wfcsStr);
  STILWFCS wfcsobj;
  wfcsobj.addWFCSItem(wfcsItem);
  const STILVectorEventList * eventlist =
                          getCurrEvalEngine()->evalWFCS(wfcsobj,(*sigList));


  for (LONG pinid = 0; pinid < m_wfcs.size(); ++pinid) {
    m_currPinEdge[pinid] = 1; // first edge is 1
    if (m_pinEvents[pinid] == NULL) {
      m_pinEvents[pinid] = new STILVectorEvent((*eventlist)[pinid]);
    } else {
      m_pinEvents[pinid] = &((*eventlist)[pinid]);
    }
    // Need to buffer the evlauated result- otherwise we end up buffering '#' chars in m_wfcs
    //MSG(SEV_I,("WFC=%c", ((*eventlist)[pinid]).getWFC() ));
    // Here we save the WFC from the eventlist, not the assigned WFC. For example,
    //  the last WFC for a signal might have been a '#', but in the eventlist
    //  it will have been resolved to it's assigned parameter state.
    m_buffwfcs[pinid] = ((*eventlist)[pinid]).getWFC();
  }

  bool done = false;
  double minTime = 0.0;
  while (!done) {
    done = true;

    bool firstIter = true;
    // go thru pins, find lowest timing edge
    for (long p = 0; p < m_currPinEdge.size(); ++p) {
      if (m_currPinEdge[p] > (m_pinEvents[p])->getCount())
      { /* ignore it's time */ }
      else if (m_currPinEdge[p] == 0)
      { /* ignore it's time */
        cout << "No data for pin " << p << endl;
      }
      else {
        //cout << "pin=" << p << ", edge=" << m_currPinEdge[p]
        //     << ", time="
        //     << (m_pinEvents[p])->getTime(m_currPinEdge[p]).eval().asDouble()
        //     << endl;

        // if the first iteration thru loop, seed minTime with next available timing edge
        if (firstIter) {
          minTime = (m_pinEvents[p])->getTime(m_currPinEdge[p]).eval().asDouble();
          //cout << "  !new min time(a)=" << minTime << endl;
          firstIter = false;
        }
        // if not first iteration thru, find min time of next available edges
        else {
          minTime = min(minTime, (m_pinEvents[p])->getTime(m_currPinEdge[p]).eval().asDouble());
          //cout << "  !new min time(b)=" << minTime << endl;
        }
      }
    }

    // output all pins at that lowest edge:
    //cout << "Time = " << minTime << endl;
    //cout << "Time = " << currTime + (long)(minTime * 1000000000) << endl;
    //if (currTime > 0) {
    // hardcoding nano units here
    if ((m_currTime + (long)(minTime * 1000000000)) > 0) {
      if (!m_conditionVec) cerr << "#" << m_currTime + (long)(minTime * 1000000000) << endl;
    }

    for (long p = 0; p < m_currPinEdge.size(); ++p) {
      if (m_currPinEdge[p] == 0) { /* no data- ignore this pin */ }
      else if (m_currPinEdge[p] > (m_pinEvents[p])->getCount()) { // output the last time again
        // Get the event for this signal
        STILEvent genEvent = (m_pinEvents[p])->getEvent(m_currPinEdge[p]-1);
        //cout << "(REP)pin=" << p << ","
        //     << stilEventMapToChar(genEvent) << "@"
        //     << (m_pinEvents[p])->getTime(m_currPinEdge[p]-1).eval().getText().c_str() << endl;

        outputEvent(genEvent, p+33); //chars start at ASCII 33

      }
      else
      {
        // Get the event for this signal
        STILEvent genEvent = (m_pinEvents[p])->getEvent(m_currPinEdge[p]);
        //cout << "(NEW)pin=" << p << ","
        //     << stilEventMapToChar(genEvent) << "@"
        //     << (m_pinEvents[p])->getTime(m_currPinEdge[p]).eval().getText().c_str() << endl;

        outputEvent(genEvent, p+33); //chars start at ASCII 33

        // if time was the same, advance to the next edge. if it wasnt the same,
        //  we can assume that the pins edge is in the future, so we dont advance
        //  it yet.
        // problematic to compare doubles here...
        // for now i just multiply by a "nano" factor (yuck...)
        // The best way to do this would be to save the STILNumber value instead
        //  of the 'asDouble' value, and then use STILNumber::operator== instead.
        //if ((m_pinEvents[p])->getTime(m_currPinEdge[p]).eval().asDouble() == minTime)
        long v1 = (long)((m_pinEvents[p])->getTime(m_currPinEdge[p]).eval().asDouble() * 1000000000);
        long v2 = (long)(minTime * 1000000000);
        if (v1 == v2)
        {
          //cout << "match," << v1 << "==" << v2 << endl;
          ++m_currPinEdge[p];
          //done = false;
        }
        //else {
        //  cout << "NO match," << v1 << "!=" << v2 << endl;
        //}
      }
    }

    // iterate thru all, see if there are any more edges to process
    for (long p = 0; p < m_currPinEdge.size(); ++p) {
      if (m_currPinEdge[p] <= (m_pinEvents[p])->getCount()) {
        done = false;
        break;
      }
    }

  }

  if (!m_conditionVec) m_currTime += m_period;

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
  MSG(SEV_I,("Processing condition"));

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
  MSG(SEV_I,("Processing condition end"));

  //// copy all specified states into the buffer
  //for (LONG pinid = 0; pinid < m_numSigs; ++pinid) {
  //  if (m_explicit[pinid]) { m_buffwfcs[pinid] = m_wfcs[pinid]; }
  //}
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
  TRACEID("STIL2WAVEPatternEval::processVectorItem",SEV_2);

  // only handle the 0th pattern environment- ignore the rest...
  if (getEnvIdx() > 0)  return;

  const STILSignalList      * sigList;   // ptr to the returned list of signals
  sstring wfcs;
  LONG sigCnt;                           // # signals in the signal list

  // Get a pointer to the list of signals for the sigrefexpr in the loaded envaluator
  sigList = getCurrEvalEngine()->evalSigRefExpr(*(pVecItem->getSigRefExpr()));

  // Get this vector's WFCS data
  wfcs = pVecItem->getWFCS()->expand();

  // How many signals are there on the siglist
  sigCnt = sigList->getCount();

  // For all pins in the current vectoritem
  for (LONG i=0; i<sigCnt; i++) {
    long pinid = (*sigList)[i].getID();
    // save the WFC in the array of per-pin WFC data
    m_wfcs[pinid] = wfcs[i];
    // set flag saying that WFC was specified for this pin during this cycle
    m_explicit[pinid] = true;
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
        MSG(SEV_I,("Period=%d ns, WaveformTable=%s", m_period, ref.c_str())); // always assume 'ns' units for now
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
void  STIL2WAVEPatternEval::outputEvent(const STILEvent & genEvent, char vcdId)
{
  TRACEID(" STIL2WAVEPatternEval::outputEvent",SEV_2);

  // only handle the 0th pattern environment- ignore the rest...
  if (getEnvIdx() > 0)  return;

   switch (genEvent) {
    case ForceDown:
    case CompareLow:
      if (!m_conditionVec) cerr << "0" << vcdId << endl;
      break;

    case ForceUp:
    case CompareHigh:
      if (!m_conditionVec) cerr << "1" << vcdId << endl;
      break;

    case ForceOff:
      if (!m_conditionVec) cerr << "z" << vcdId << endl;
      break;

    case CompareUnknown:
      if (!m_conditionVec) cerr << "x" << vcdId << endl;
      break;

    default : cout << "unknown value" << endl;
              break;
  }

}

