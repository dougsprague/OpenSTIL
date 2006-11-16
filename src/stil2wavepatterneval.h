#ifndef STIL2WAVEPATTERNEVAL_H
#define STIL2WAVEPATTERNEVAL_H

#include <vector>

#include "stilpatterneval.h"

//---------------------------------------------------------------------------
//!\brief Pattern processing implementation specific to the stil2wave application.
//!
//!  Converts STIL vectors to VCD data for gtkwave to consume.
//!  Streams data to stderr. Externally stdout/stderr are swapped, and
//!   the data is streamed to the gtkwave waveform viewer.
//!
//!  There is a buffer of WFC data the size of the number of signals in the
//!    Signals block. Every WFC is added to this buffer and all WFC's are
//!    evaluated after each cycle(/vector)
//!
//---------------------------------------------------------------------------
class STIL2WAVEPatternEval : public STILPatternEval
{
  public:

    ~STIL2WAVEPatternEval() { }

    // These overloaded the default base implementation:
    void init();
    void processVector(const STILVector*);
    void processVectorEnd(const STILVector*);
    void processCondition(const STILCondition*);
    void processConditionEnd(const STILCondition*);
    void processShift(const STILShift*);
    void processShiftEnd(const STILShift*);

    void processVectorItem(const STILVectorItem*);
    void processWaveformTableRef(const sstring &);

  private:

    void processVectorBlock(const STILVectorBlock*);
    void processVectorBlockEnd(const STILVectorBlock*);

    void genSigs();     // generate VCD signal names/mappings
    void saveTiming();  // save ptr to timing block so we can determine current waveformtable cycle time
    void outputEvent(const STILEvent & genEvent, char vcdId); // output a vector event on a given pin

    LONG m_numSigs;     // total # signals
    std::vector<long> m_currPinEdge;                 // current timing edge being processed into VCD
    std::vector<const STILVectorEvent*> m_pinEvents; // array of pin vectorevents (all events at all times for a given pin during a single cycle)
    sstring  m_wfcs;    // Latest WFCs (a string == #pins)
    sstring  m_buffwfcs;// Last (buffered) WFC
    std::vector<bool> m_explicit; // Boolean flags specifying whether or not a given pin was explicitly assigned a WFC in the current vector

    //long currTime = 0;
    LONG m_currTime; // current time marker
    LONG m_period; // = 100; // hardcode for now... period unit is hardcoded to ns (not ps)
    const STILTiming * m_pTiming;
    bool m_conditionVec; // = false;
    bool m_shiftVec; // = false;
    LONG m_totalShiftCnt;
    LONG m_currShiftCnt;
    LONG m_shiftBlockNum;
    LONG m_lineCnt;

};


#endif
