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
 *     Revision 1.5  2006/05/16 18:27:50  joel1234567
 *     Replaced terminal error with warning on \l length mismatch
 *
 *     Revision 1.4  2006/04/28 05:24:56  dsprague
 *
 *     * Finish off support for backslash L functionality
 *
 *     Revision 1.3  2006/02/28 21:05:00  joel1234567
 *     Fixed problem evaluating signals arrays arranged in decreasing order
 *
 *     Revision 1.2  2006/02/22 21:55:54  joel1234567
 *     Fixed vector processing error
 *
 *     Revision 1.1.1.1  2006/01/10 18:53:40  joel1234567
 *     Initial checkin
 *
 *
 *****************************************************************************/


#include "stilcomstr.h"

#include "stilevalengine.h"
#include "stil.h"

#include "stilcall.h"
#include "stilmacro.h"
#include "stilcondition.h"
#include "stilwaveformeval.h"

#include <list>
#include <vector>

using std::list;
using std::vector;
using std::map;

//--------------------------------------------------------------------------
//!
//!\brief   Copy Constructor
//!
//!\param   env Evaluation Engine to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILEvalEngine::STILEvalEngine (const STILEvalEngine& env)
:   m_pSTIL(env.m_pSTIL),
    m_proSymTab(env.m_proSymTab),
    m_macSymTab(env.m_macSymTab),
    m_pTiming(env.m_pTiming),
    m_wfArraySize(env.m_wfArraySize),
    m_currSymtabIdx(env.m_currSymtabIdx),
    m_WFEvalMap(env.m_WFEvalMap),
    m_eventList(env.m_eventList),
    m_currWFTName(env.m_currWFTName),
    m_WFTStack(env.m_WFTStack),
    m_scanMatrix(env.m_scanMatrix),
    m_parmsTab(env.m_parmsTab),
    m_findScanClkFlag(env.m_findScanClkFlag),
    m_padWFC(env.m_padWFC),
    m_padWFCSaved(env.m_padWFCSaved),
    m_pCurrWFEval(env.m_pCurrWFEval),
    m_currTimName(env.m_currTimName),
    m_currWFCBuffer(env.m_currWFCBuffer),
    m_WFCBufferStack(env.m_WFCBufferStack),
    m_signalNameList(env.m_signalNameList),
    m_inMacro(env.m_inMacro)
{
  TRACEID("STILEvalEngine::copy ctor",SEV_4);

  LONG i, j;
  STILWaveform* p_wf;
  LONG addr;


  //m_signalSymtabs[0] = env.m_signalSymtabs[0];
  //m_signalSymtabs[1] = env.m_signalSymtabs[1];

  // for both signallist tables
  for (LONG t = 0; t < 2; ++t) {
    map<sstring, STILSignalList*>::const_iterator  siglistIter = m_signalSymtabs[t].begin();
    map<sstring, STILSignalList*>::const_iterator  siglistIterEnd = m_signalSymtabs[t].end();
    // clean out any current entries
    while (siglistIter != siglistIterEnd) {
      delete (*siglistIter).second;
      ++siglistIter;
    }
    m_signalSymtabs[t].clear();

    siglistIter = env.m_signalSymtabs[t].begin();
    siglistIterEnd = env.m_signalSymtabs[t].end();
    STILSignalList * pSigList;
    // copy all entries to the new table
    while (siglistIter != siglistIterEnd) {
      pSigList = new STILSignalList(*((*siglistIter).second));
      m_signalSymtabs[t][(*siglistIter).first] = pSigList;
      ++siglistIter;
    }
  }

  //! Copy the clocks array
  if (env.m_wfArraySize)  {
    m_clocksArray = new UCHAR[m_wfArraySize];
    for (LONG idx = 0; idx < m_wfArraySize; ++idx)  {
      m_clocksArray[idx] = env.m_clocksArray[idx];
    }
  } else { m_clocksArray = NULL; }

  LONG num_pins = m_pSTIL->getSignals()->getCount();

  //! Copy the scan pins array
  if (env.m_scansArray != NULL)  {
    m_scansArray = new UCHAR[num_pins];
    for (LONG idx = 0; idx < num_pins; ++idx)  {
      m_scansArray[idx] = env.m_scansArray[idx];
    }
  } else { m_scansArray = NULL; }

  if (env.m_scanlenArray != NULL)  {
    m_scanlenArray = new LONG[num_pins];
    for (LONG idx = 0; idx < num_pins; ++idx)  {
      m_scanlenArray[idx] = env.m_scanlenArray[idx];
    }
  } else { m_scanlenArray = NULL; }

  //! Copy the contents of the procedure return condition
  if (env.m_pProcReturnCondition != NULL) {
    m_pProcReturnCondition = new STILCondition;
    (*m_pProcReturnCondition) = *(env.m_pProcReturnCondition);
  } else { m_pProcReturnCondition = NULL; }

}

//--------------------------------------------------------------------------
//!
//!\brief   Construct given a STIL pointer
//!
//!\param   p_s Pointer to STIL object requiring evaluations
//!
//!\return
//!
//--------------------------------------------------------------------------
STILEvalEngine::STILEvalEngine(STIL* p_s)
:   m_pSTIL(p_s),
    m_proSymTab(),
    m_macSymTab(),
    m_pTiming(NULL),
    m_wfArraySize(0),
    m_clocksArray(NULL),
    m_currSymtabIdx(-1),
    m_WFEvalMap(),
    m_eventList(),
    m_currWFTName(),
    m_WFTStack(),
    m_scanMatrix(),
    m_parmsTab(STILEntityTable::ALLOC),
    m_findScanClkFlag(FALSE),
    m_padWFC(),
    m_padWFCSaved(),
    m_pCurrWFEval(NULL),
    m_scansArray(NULL),
    m_scanlenArray(NULL),
    m_currTimName(""),
    m_currWFCBuffer(""),
    m_WFCBufferStack(),
    m_signalNameList(),
    m_pProcReturnCondition(NULL),
    m_inMacro(FALSE)
{
  TRACEID("STILEvalEngine::STILEvalEngine(STIL *)",SEV_4);


  //m_signalSymtabs[0].clear();
  //m_signalSymtabs[1].clear();

}

//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILEvalEngine::STILEvalEngine()
:   m_pSTIL(NULL),
    m_proSymTab(),
    m_macSymTab(),
    m_pTiming(NULL),
    m_wfArraySize(0),
    m_currSymtabIdx(-1),
    m_WFEvalMap(),
    m_eventList(),
    m_currWFTName(),
    m_WFTStack(),
    m_scanMatrix(),
    m_parmsTab(STILEntityTable::ALLOC),
    m_clocksArray(NULL),
    m_findScanClkFlag(FALSE),
    m_padWFC(),
    m_padWFCSaved(),
    m_pCurrWFEval(NULL),
    m_scansArray(NULL),
    m_scanlenArray(NULL),
    m_currTimName(""),
    m_currWFCBuffer(""),
    m_WFCBufferStack(),
    m_signalNameList(),
    m_pProcReturnCondition(NULL),
    m_inMacro(FALSE)
{
  TRACEID("STILEvalEngine::STILEvalEngine()",SEV_4);

  //m_signalSymtabs[0].clear();
  //m_signalSymtabs[1].clear();

}

//--------------------------------------------------------------------------
//!
//!\brief   Destructor
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILEvalEngine::~STILEvalEngine()
{

  TRACEID("STILEvalEngine::~STILEvalEngine",SEV_4);

  // for both signallist tables
  for (LONG t = 0; t < 2; ++t) {
    map<sstring, STILSignalList*>::const_iterator  siglistIter = m_signalSymtabs[t].begin();
    map<sstring, STILSignalList*>::const_iterator  siglistIterEnd = m_signalSymtabs[t].end();
    // clean out any current entries
    while (siglistIter != siglistIterEnd) {
      delete (*siglistIter).second;
      ++siglistIter;
    }
    m_signalSymtabs[t].clear();
  }

  //! Clear the clock information
  if (m_clocksArray != NULL) {
    delete[] m_clocksArray;
    m_clocksArray = NULL;
  }

  if (m_scansArray != NULL) {
    delete[] m_scansArray;
    m_scansArray = NULL;
  }

  if (m_scanlenArray != NULL) {
    delete[] m_scanlenArray;
    m_scanlenArray = NULL;
  }

  if (m_pProcReturnCondition != NULL) {
    delete m_pProcReturnCondition;
    m_pProcReturnCondition = NULL;
  }

}

//--------------------------------------------------------------------------
//!
//!\brief   Assignment Operator
//!
//!\param   ee const STILEvalEngine &
//!
//!\return
//!
//--------------------------------------------------------------------------
STILEvalEngine &  STILEvalEngine::operator=(const STILEvalEngine &ee)  {

  TRACEID("STILEvalEngine::operator=",SEV_4);

  LONG i, j, addr;
  STILWaveform*  p_wf;

  m_pSTIL  = ee.m_pSTIL;

  //m_signalSymtabs[0] = ee.m_signalSymtabs[0];
  //m_signalSymtabs[1] = ee.m_signalSymtabs[1];
  // for both signallist tables
  for (LONG t = 0; t < 2; ++t) {
    map<sstring, STILSignalList*>::const_iterator  siglistIter = m_signalSymtabs[t].begin();
    map<sstring, STILSignalList*>::const_iterator  siglistIterEnd = m_signalSymtabs[t].end();
    // clean out any current entries
    while (siglistIter != siglistIterEnd) {
      delete (*siglistIter).second;
      ++siglistIter;
    }
    m_signalSymtabs[t].clear();

    siglistIter = ee.m_signalSymtabs[t].begin();
    siglistIterEnd = ee.m_signalSymtabs[t].end();
    STILSignalList * pSigList;
    // copy all entries to the new table
    while (siglistIter != siglistIterEnd) {
      pSigList = new STILSignalList(*((*siglistIter).second));
      m_signalSymtabs[t][(*siglistIter).first] = pSigList;
      ++siglistIter;
    }
  }

  m_proSymTab       = ee.m_proSymTab;
  m_macSymTab       = ee.m_macSymTab;
  m_pTiming          = ee.m_pTiming;
  m_wfArraySize     = ee.m_wfArraySize;
  m_currSymtabIdx   = ee.m_currSymtabIdx;
  m_WFEvalMap           = ee.m_WFEvalMap;
  m_eventList         = ee.m_eventList;
  m_currWFTName     = ee.m_currWFTName;
  m_WFTStack         = ee.m_WFTStack;
  m_scanMatrix       = ee.m_scanMatrix;
  m_parmsTab         = ee.m_parmsTab;
  m_findScanClkFlag   = ee.m_findScanClkFlag;
  m_padWFC            = ee.m_padWFC;
  m_padWFCSaved       = ee.m_padWFCSaved;
  m_pCurrWFEval        = ee.m_pCurrWFEval;
  m_currTimName     = ee.m_currTimName;
  m_currWFCBuffer   = ee.m_currWFCBuffer;
  m_WFCBufferStack  = ee.m_WFCBufferStack;
  m_signalNameList  = ee.m_signalNameList;
  m_inMacro          = ee.m_inMacro;

  //! Copy the clocks array
  if (m_wfArraySize)  {
    m_clocksArray = new UCHAR[m_wfArraySize];
    for (LONG idx = 0; idx < m_wfArraySize; ++idx)  {
      m_clocksArray[idx] = ee.m_clocksArray[idx];
    }
  } else { m_clocksArray = NULL; }

  LONG num_pins = m_pSTIL->getSignals()->getCount();

  //! Copy the scan pins array
  if (ee.m_scansArray != NULL)  {
    m_scansArray = new UCHAR[num_pins];
    for (LONG idx = 0; idx < num_pins; ++idx)  {
      m_scansArray[idx] = ee.m_scansArray[idx];
    }
  } else { m_scansArray = NULL; }

  //! Copy the scanlen array
  if (ee.m_scanlenArray != NULL)  {
    m_scanlenArray = new LONG[num_pins];
    for (LONG idx = 0; idx < num_pins; ++idx)  {
      m_scanlenArray[idx] = ee.m_scanlenArray[idx];
    }
  } else { m_scanlenArray = NULL; }

  //! Copy the contents of the procedure return condition
  if (ee.m_pProcReturnCondition != NULL) {
    m_pProcReturnCondition = new STILCondition;
    (*m_pProcReturnCondition) = *(ee.m_pProcReturnCondition);
  } else { m_pProcReturnCondition = NULL; }


  return *this;
}

//--------------------------------------------------------------------------
//!
//!\brief   Load individual SignalGroup entries from a SignalGroups block
//!
//!\param   sgs_name Name of SignalGroups block to load
//!
//!\return  void
//!
//--------------------------------------------------------------------------
void STILEvalEngine::loadSignalGroups(const sstring& sgs_name)  {

  TRACEID("STILEvalEngine::loadSignalGroups",SEV_4);

  bool                         found = false;
  STILSignalGroups            *p_signalgroups(NULL);
  STILSignalGroups::Iterator   signalgroups_iter;
  STILSignalBlock             *p_sb;
  STILSignalList*              p_sl;

  LONG curr_symtab;

  //! If not loading the global signal groups, use the symbol override symbol
  //!  table[1]
  if (sgs_name.size() )  curr_symtab = 1;
  //! Otherwise use first symbol table[0]
  else                   curr_symtab = 0;

  //! Get an iterator for the list of signalgroups
  list<STILSignalGroups>::iterator sgs_iter;

  //! if the list of signalgroups in the STIL object has enties
  if (!m_pSTIL->m_signalGroupsList.empty() ) {
    sgs_iter = m_pSTIL->m_signalGroupsList.begin();

    //! Look through the list until the signalgroups block found
    while ( (!found) && (sgs_iter != m_pSTIL->m_signalGroupsList.end()) ) {
      if ( (*sgs_iter).getName() == sgs_name )  {
        found = true;
        break;
      } else { ++sgs_iter; }
    }

  }

  //! If we found the block of interest
  if (found)  {

    //! Get a pointer to the signalgroups block
    p_signalgroups = &(*sgs_iter);

    //! Get an iterator for the list of signalgroups
    signalgroups_iter = p_signalgroups->iterator();

    //! Get information for each signalgroup
    while (signalgroups_iter.isValid()) {
      //! The iter could point to an ann, a userstatement, userkeyword,...
      //! We only want the signalgroup.
      if ((*signalgroups_iter).getType() == STIL::SignalGroup) {
        //! Evaluate the SignalGroup (break into component SignalList)
        p_sl = new STILSignalList;
        (*p_sl) = ((STILSignalGroup&)(*signalgroups_iter)).getSigRefExpr()->eval(this);

        //! Set the base attributes of all the signals on the list
        p_sb = ((STILSignalBlock*)(&(*signalgroups_iter)));
        p_sl->resetBaseAttr(p_sb);

        sstring sreText = ((STILSignalGroup&)(*signalgroups_iter)).getSigRefExpr()->getText();
        //! If the sigrefexpr has not been stored into symbol table yet
        if (m_signalSymtabs[curr_symtab].find(sreText) ==
            m_signalSymtabs[curr_symtab].end())
        {
          //! Add the SignalList to the symbol table using the sigrefexpr text as key
          m_signalSymtabs[curr_symtab][sreText] = p_sl;
        }

        //! Now add a copy of the signallist to the symtab but key is grp name
        p_sl = new STILSignalList(*p_sl);
        p_sl->setSigRefText((*signalgroups_iter).getName());
        m_signalSymtabs[curr_symtab][(*signalgroups_iter).getName()] = p_sl;
      }
      signalgroups_iter++;
    }

    if (sgs_name.size())  {
      MSG(SEV_I,("SignalGroups \"%s\" loaded into the STIL Environment", sgs_name.c_str()));
    } else {
      MSG(SEV_I,("Global SignalGroups loaded into the STIL Environment"));
    }

  } // end if found

  //! Else not found so issue severe error msg unless globals (i.e. no name)
  else {
    if (sgs_name.size()) {
      MSG(SEV_S,("SignalGroups \"%s\" could not be located and loaded into the STIL Environment", sgs_name.c_str()));
    }
  }

  //! Figure out what pins are scan pins, based on the newly loaded attributes
  map<sstring, STILSignalList*>::const_iterator sl_sym_iter = m_signalSymtabs[curr_symtab].begin();
  map<sstring, STILSignalList*>::const_iterator sl_sym_iter_end = m_signalSymtabs[curr_symtab].end();
  LONG sl_idx;

  // For every signal list on the symbol table,
  while (sl_sym_iter != sl_sym_iter_end)  {
    p_sl = (*sl_sym_iter).second;
    // Iterate through every Signal to see if it is a Scan pin
    for (sl_idx = 0; sl_idx < p_sl->getCount(); ++sl_idx)  {
      // If it is, set a flag on the scan pins array
      if ( (*p_sl)[sl_idx].getScanIn() > -1) {
        m_scansArray[ (*p_sl)[sl_idx].getID()] |= SCAN_IN;
        m_scanlenArray[ (*p_sl)[sl_idx].getID()] = (*p_sl)[sl_idx].getScanIn();
      }
      if ( (*p_sl)[sl_idx].getScanOut() > -1)  {
        m_scansArray[ (*p_sl)[sl_idx].getID()] |= SCAN_OUT;
        m_scanlenArray[ (*p_sl)[sl_idx].getID()] = (*p_sl)[sl_idx].getScanOut();
      }
    }

    ++sl_sym_iter;
  }

}

//--------------------------------------------------------------------------
//!
//!\brief   Load the current WaveformTable entity
//!
//!\param   wft_name Name of WaveformTable block to load
//!
//!\return  void
//!
//--------------------------------------------------------------------------
void STILEvalEngine::loadWaveformTable(const sstring& wft_name) {

  TRACEID("STILEvalEngine::loadWaveformTable",SEV_4);

  //! WFT = WaveformTable,  ST = symbol table
  //! OK: Should anyone try and figure this out in the future (including myself),
  //! here's some handy pseudocode for what this function does:
  //!
  //! If we are re-loading the WFT that is already loaded, return.
  //! Look for a pre-defined wf_array (array of defined waveforms for each
  //!   signal) on a map of wf_array's. If found, set wf_array to the
  //!   already defined wf_array and return.
  //! Verify that a Timing block has already been loaded(If not SEV_T terminate)
  //! Init/Create variables.
  //!    (assume:if we're at this point, then this WFT hasnt yet been loaded)
  //! Iterate through the block of previously loaded timings until desired WFT is found
  //! Set a ptr to the WFT (p _wft = iterator)
  //! Set a ptr to the Waveforms block (p_wft->getWaveforms())
  //!
  //!  If WFT not found, issue SEVERE error msg
  //!  Else
  //!    Create a Signal->Waveform index array (wf_array) if needed, clear it if it exists (clear_wf_array() ).
  //!    Iterate through the Waveforms block:
  //!    For every Waveform in the Waveforms block,
  //!      Evaluate the SigRefExpr & flatten into component SignalList
  //!      For each of the Signals on the flattened SigRef SignalList,
  //!        Get the ID of the Signal, and add to the IDth element of wf_array
  //!         all of the waveform's waveformitems.  (ie wf_array[ID] = p_wf)
  //!
  //!  And thats it.... until evalWFCS...

  //! If WFT name is the same as the currently loaded WFT, just return
  if (m_currWFTName == wft_name) return;

  //! Save the current WFT name
  m_currWFTName = wft_name;

  WFMIterator wfm_iter;
  wfm_iter = m_WFEvalMap.find(m_currWFTName);
  //! If this WaveformTable has already been loaded into the environment,return
  if (wfm_iter != m_WFEvalMap.end() )  {
    m_pCurrWFEval = &((*wfm_iter).second);
    return;
  }

  //! Make sure that a timing block has been loaded
  if (m_pTiming == NULL) {
    MSG(SEV_T,("A Timing block has not been loaded into the STIL Environment-\n"
              "      WaveformTable %s cannot be loaded into the Environment.", wft_name.c_str() ));
  }

  //! Otherwise, this WaveformTable has never been loaded.
  //! Setup the variables and start looking...
  BOOLEAN                        found = false;    // Boolean flag
  LONG                           i;           // counter

  STILWaveformTable*             p_wft;       // Ptr to WFT (inside Timing block- the desired WFT to load)
  const STILWaveforms*           p_wfs;       // Ptr to Waveforms block (in WaveformTable block)
  STILWaveform                   wf;          // Waveform block (in Waveforms block)
  const STILSigRefExpr*          p_sre;       // Ptr to SigRefExpr (in Waveform block)

  const STILSignalList*          p_sre_siglist; // Ptr to SignalList, derived from flattened p_sre

  STILTiming::Iterator           timing_iter;      // Timing block iterator
  STILWaveforms::ConstIterator   wfs_iter;    // Waveforms block iterator
  STILWaveform::ConstIterator    wf_iter;     // Waveform block iterator

  STILSigRefExpr                 dummy_sre;   // used for wf_array
  STILWaveform*                  wf_array;    // array of Waveform's, indexed by SignalID

  //! If this WaveformTable hasn't been loaded yet, search for it and
  //!  add it's definition to wfm_map so if it is referenced again
  //!  in the future we can find it quickly.
  //! Get an iterator for the block of Timings
  timing_iter = m_pTiming->iterator();

  //! Get information for each Timing entity
  while ( (timing_iter.isValid()) && (!found) ) {
    //! The iter could point to an ann, a userstatement, userkeyword,...
    //! We only want the WaveformTable.
    if ((*timing_iter).getType() == STIL::WaveformTable) {
      if ((*timing_iter).getName() == wft_name)  {
        //! Once the WaveformTable is found, get a ptr to the Waveforms block
        p_wft = ((STILWaveformTable*)(&(*timing_iter)));
        p_wfs = ((STILWaveformTable*)(&(*timing_iter)))->getWaveforms();
        found = true;
      }
    }
    timing_iter++;
  }

  //! If we cant find the WaveformTable, echo a SEVERE MSG
  if (!found) {
    MSG(SEV_S,("WaveformTable %s could not be located and loaded into the STIL Environment"));
  }
  //! If we do find the WaveformTable and get ptr to Waveforms block,
  //! iterate through the Waveforms block to evaluate
  //!  the SigRefExpr Signals and their corresponding WaveformEvents
  else {
    wfs_iter = p_wfs->constIterator();
    //! Create a new wf_array
    m_wfArraySize = m_pSTIL->getSignals()->getCount();
    wf_array = new STILWaveform[m_wfArraySize];

    //! Set the name, in case we want to print it out at any point (for debugging)
    // (otherwise wf_array[i].write(stdout) will print nothing (just a return)
    dummy_sre.init();
    dummy_sre.addId("dummy");
    for (i = 0; i < m_wfArraySize; i++)  {
      wf_array[i].setSigRefExpr(dummy_sre);
    }

    while ( wfs_iter.isValid() ) {
      //! Type should be a SigRefExpr (or a simple type-Ann,etc)
      switch ((*wfs_iter).getType() )  {
        case STIL::Waveform :
          //! Get ptr to the sigrefexpr
          p_sre = ((STILWaveform*)(&(*wfs_iter)))->getSigRefExpr();

          //! Evalute the sigrefexpr to get a list of component signals
          //cout << "SignalList for SigRefExpr = ["<<p_sre->getText()<<"] [evaleng::ldWFT]\n";
          p_sre_siglist = evalSigRefExpr( *p_sre );
          //p_sre_siglist->print();

          //! Loop on each of the signals
          for ( i = 0; i < p_sre_siglist->getCount(); ++i)  {

            //! Tack on the Waveform's. There may already be some defined from
            //! another SigRefExpr
            wf = *((STILWaveform*)(&(*wfs_iter)));
            wf_iter = wf.constIterator();
            //! Iterate through the new waveform block, appending new
            //! new waveformitems onto the pre-existing signal waveform defn's
            while ( wf_iter.isValid() )  {
              switch ((*wf_iter).getType() )  {
                //! Only process InheritWaveforms or WaveformItems
                case STIL::TimingWaveformRef :
                  MSG(SEV_S,("Stubbed"));
                  break;
                case STIL::WaveformItem :
                  //! Add this waveform item to the previously existing
                  //!  waveform
                  wf_array[(*p_sre_siglist)[i].getID()].addWaveformItem( (*(STILWaveformItem*)(&(*wf_iter))) );
                  break;
                default:
                  break;
              }
              wf_iter++;
            }
          }

          break;

        default:
          break;
      } //end switch
      wfs_iter++;

    } // end while


    STILWaveformEval thegoodstuff(m_wfArraySize, wf_array);

    //! Add the new wf_array to the map of previously defined wf_array's
    m_WFEvalMap[m_currWFTName] = thegoodstuff;
    //! Save a pointer to the current waveform evaluator
    m_pCurrWFEval = &(m_WFEvalMap[m_currWFTName]);

    delete[] wf_array;
  }

}

//--------------------------------------------------------------------------
//!
//!\brief   Load a Timing entity
//!
//!\param   tim_name Name of Timing block to load
//!
//!\return  void
//!
//--------------------------------------------------------------------------
void STILEvalEngine::loadTiming(const sstring& tim_name) {

  TRACEID("STILEvalEngine::loadTiming",SEV_4);

  bool                          found = false;
  STILTiming::Iterator      timing_iter;

  //! Set the current timing name
  m_currTimName = tim_name;

  //! Clear out the map of Signals->Waveform
  m_WFEvalMap.clear();

  //! Get an iterator for the list of Timings
  list<STILTiming>::iterator tim_iter;

  //! if the list of Timings in the STIL object has Timing entities
  if (!m_pSTIL->m_timingList.empty() ) {
    tim_iter = m_pSTIL->m_timingList.begin();

    //! Look through the list until the desired Timing block found
    while ( (!found) && (tim_iter != m_pSTIL->m_timingList.end()) ) {
      if ( (*tim_iter).getName() == tim_name )  {
        found = true;
        m_pTiming = &(*tim_iter);

        // NOTE:
        // ** Clocks could be found automatically by using the following lines.
        //  However, some API users may not care about using this feature,
        //  so there's no need to find the clocks automatically each time a
        //  timing block is loaded (which requires a lot of overhead- searching
        //  all Signals, all defined Waveforms, and all shift blocks...)
        //  If the user wants to use the "clock-finding" features, make them
        //  explicitly call findClocks/findScanClocks in their program
        //  (If they dont call it, and then isClock/isScanClock is called,
        //   an error will be returned by clockType [out-of-range] )
        //findClocks();
        //findScanClocks();

        break;
      } else { ++tim_iter; }
    }

  }

  //! If not found issue severe error msg
  if (!found) {
    if (tim_name.size()) {
      MSG(SEV_S,("Timing \"%s\" does not exist and could not be loaded into the STIL Environment", tim_name.c_str()));
    }
  }
}

//--------------------------------------------------------------------------
//!
//!\brief   Load individual Category entries from a Category block
//!
//!\param   XXX Name of Category block to load
//!
//!\return  void
//!
//--------------------------------------------------------------------------
void STILEvalEngine::loadCategory(const sstring&) {

  TRACEID("STILEvalEngine::loadCategory",SEV_4);
  MSG(SEV_I,("Stubbed function"));
}

//--------------------------------------------------------------------------
//!
//!\brief   Load individual Selector entries from a Selector block
//!
//!\param   XXX Name of Selector block to load
//!
//!\return  void
//!
//--------------------------------------------------------------------------
void STILEvalEngine::loadSelector(const sstring&) {

  TRACEID("STILEvalEngine::loadSelector",SEV_4);
  MSG(SEV_I,("Stubbed function"));
}


//--------------------------------------------------------------------------
//!
//!\brief   Load individual MacroDefs entries from a MacroDefs block
//!
//!\param   mac_name Name of MacroDefs block to load
//!
//!\return  void
//!
//--------------------------------------------------------------------------
void STILEvalEngine::loadMacroDefs(const sstring& mac_name) {

  TRACEID("STILEvalEngine::loadMacroDefs",SEV_4);

  bool                          found = false;
  STILMacroDefs               *p_macrodefs(NULL);
  STILMacroDefs::Iterator      macrodefs_iter;

  //! Get an iterator for the list of macrodefs
  list<STILMacroDefs>::iterator mac_iter;

  //! if the list of macrodefs in the STIL object has enties
  if (!m_pSTIL->m_macroDefsList.empty() ) {
    mac_iter = m_pSTIL->m_macroDefsList.begin();

    //! Look through the list until the macrodefs block found
    while ( (!found) && (mac_iter != m_pSTIL->m_macroDefsList.end()) ) {
      if ( (*mac_iter).getName() == mac_name )  {
        found = true;
        break;
      } else { ++mac_iter; }
    }

  }

  //! If we found the block of interest
  if (found)  {

    if (mac_name.size()) {
      MSG(SEV_I,("Loading '%s' macrodefs block:", mac_name.c_str()));
    }
    else {
      MSG(SEV_I,("Loading global macrodefs block:"));
    }

    //! Get a pointer to the macrodefs block
    p_macrodefs = &(*mac_iter);

    //! Get an iterator for the list of macrodefs
    macrodefs_iter = p_macrodefs->iterator();

    //! Get information for each macrodef
    while (macrodefs_iter.isValid()) {
      //! The iter could point to an ann, a userstatement, userkeyword,...
      //! We only want the macrodef.
      if ((*macrodefs_iter).getType() == STIL::MacroDef) {

        MSG(NOID ,("   Loading macro........: %s",(*macrodefs_iter).getName().c_str()))

        //! Add the macrodef to the symbol table
        m_macSymTab.addTableEntity(&(*macrodefs_iter));
      }
      macrodefs_iter++;
    }
  } // end if found

  //! Else not found so issue severe error msg unless globals (i.e. no name)
  else {
    if (mac_name.size()) {
      MSG(SEV_S,("MacroDefs block '%s' could not be located and loaded.", mac_name.c_str()));
    }
    else {
      MSG(SEV_I,("No global macrodefs block to be loaded.", mac_name.c_str()));
    }
  }

}


//--------------------------------------------------------------------------
//!
//!\brief   Load individual Procedures entries from a Procedures block
//!
//!\param   pro_name Name of Procedures block to load
//!
//!\return  void
//!
//--------------------------------------------------------------------------
void STILEvalEngine::loadProcedures(const sstring& pro_name) {

  TRACEID("STILEvalEngine::loadProcedures",SEV_4);

  bool                          found = false;
  STILProcedures               *p_procedures(NULL);
  STILProcedures::Iterator      procedures_iter;

  //! Get an iterator for the list of procedures
  list<STILProcedures>::iterator pro_iter;

  //! if the list of procedures in the STIL object has enties
  if (!m_pSTIL->m_proceduresList.empty() ) {
    pro_iter = m_pSTIL->m_proceduresList.begin();

    //! Look through the list until the procedures block is found
    while ( (!found) && (pro_iter != m_pSTIL->m_proceduresList.end()) ) {
      if ( (*pro_iter).getName() == pro_name )  {
        found = true;
        break;
      } else { ++pro_iter; }
    }

  }

  //! If we found the block of interest
  if (found)  {

    if (pro_name.size()) {
      MSG(SEV_I,("Loading '%s' procedures block:", pro_name.c_str()));
    }
    else {
      MSG(SEV_I,("Loading global procedures block:"));
    }

    //! Get a pointer to the procedures block
    p_procedures = &(*pro_iter);

    //! Get an iterator for the list of procedures
    procedures_iter = p_procedures->iterator();

    //! Get information for each procedure
    while (procedures_iter.isValid()) {
      //! The iter could point to an ann, a userstatement, userkeyword,...
      //! We only want the procedure.
      if ((*procedures_iter).getType() == STIL::Procedure) {

        MSG(NOID ,("   Loading procedure...: %s",(*procedures_iter).getName().c_str()))

        //! Add the procedure to the symbol table
        m_proSymTab.addTableEntity(&(*procedures_iter));

      }
      procedures_iter++;
    }
  } // end if found

  //! Else not found so issue severe error msg unless globals (i.e. no name)
  else {
    if (pro_name.size()) {
      MSG(SEV_S,("Procedures block '%s' could not be located and loaded.", pro_name.c_str()));
    }
    else {
      MSG(SEV_I,("No global procedures block to be loaded.", pro_name.c_str()));
    }
  }

}

//--------------------------------------------------------------------------
//!
//!\brief   Load individual ScanStructures entries from a ScanStructures block
//!
//!\param   XXX Name of ScanStructures block to load
//!
//!\return  void
//!
//--------------------------------------------------------------------------
void STILEvalEngine::loadScanStructures(const sstring&) {

  TRACEID("STILEvalEngine::loadScanStructures",SEV_4);
  MSG(SEV_I,("Stubbed function"));
}

//--------------------------------------------------------------------------
//!
//!\brief   Load individual Termination entries from a Termination block
//!
//!\param   XXX Name of Termination block to load
//!
//!\return  void
//!
//--------------------------------------------------------------------------
void STILEvalEngine::loadTermination(const STILSigRefExpr & sre,
                                     STILTermination) {

  TRACEID("STILEvalEngine::loadTermination",SEV_4);
  MSG(SEV_I,("Stubbed function"));
}

//--------------------------------------------------------------------------
//!
//!\brief   Initialize the Evaluation Engine given a STIL object
//!
//!\param   m_pSTILobj Pointer to STIL object requiring evaluations
//!
//!\return  void
//!
//--------------------------------------------------------------------------
void STILEvalEngine::init(STIL* m_pSTILobj)
{

  TRACEID("STILEvalEngine::init",SEV_4);

  STILSignalList* p_sl;
  LONG fi, li;             // Signal first/last index
  char sym_name[1024];
  LONG find_idx, id_add;
  STILSignal tmp_sig;
  BOOLEAN increasing; // TRUE if indexed Signals are in increasing order

  //! Init new symbol tables
  //m_signalSymtabs[0].clear();
  //m_signalSymtabs[1].clear();
  // for both signallist tables
  for (LONG t = 0; t < 2; ++t) {
    map<sstring, STILSignalList*>::const_iterator  siglistIter = m_signalSymtabs[t].begin();
    map<sstring, STILSignalList*>::const_iterator  siglistIterEnd = m_signalSymtabs[t].end();
    // clean out any current entries
    while (siglistIter != siglistIterEnd) {
      delete (*siglistIter).second;
      ++siglistIter;
    }
    m_signalSymtabs[t].clear();
  }

  m_parmsTab.init(STILEntityTable::ALLOC);
  m_macSymTab.init();
  m_proSymTab.init();

  // Reset variables-
  m_currSymtabIdx = -1;
  m_pTiming = NULL;
  m_wfArraySize = 0;
  m_pCurrWFEval = NULL;
  m_WFEvalMap.clear();
  if (m_clocksArray != NULL)  delete[] m_clocksArray;
  m_clocksArray = NULL;
  if (m_scansArray != NULL) delete[] m_scansArray;
  m_scansArray = NULL;
  m_scanlenArray = NULL;
  m_findScanClkFlag = FALSE;

  //! Init the event list
  m_eventList.init();

  //! Blank out the current WFT/timing names
  m_currWFTName = "";
  m_currTimName = "";

  //! Clear the wft stack
  //m_WFTStack.clear();
  // no clear() function so loop through with while loop
  while (m_WFTStack.size()) { m_WFTStack.pop(); }

  //! Init the scan matrix
  m_scanMatrix.init();

  //! Set the ptr to the STIL object
  m_pSTIL = m_pSTILobj;

  //! Create/reset the scan pins array
  LONG num_pins = m_pSTIL->getSignals()->getCount();
  if (m_scansArray == NULL)  m_scansArray = new UCHAR[num_pins];
  if (m_scanlenArray == NULL)  m_scanlenArray = new LONG[num_pins];
  for (LONG idx = 0; idx < num_pins; ++idx)  {
    m_scansArray[idx] = NOT_A_SCAN;
    m_scanlenArray[idx] = -1;
  }

  //! Get a pointer to the list of signals
  STILSignals      *p_signals;
  p_signals = (STILSignals*)m_pSTIL->getSignals();

  //! Setup the event buffer
  m_currWFCBuffer = "";
  m_currWFCBuffer.resize(p_signals->getCount(), '-');

  //! Setup the signal name list
  m_signalNameList.clear();
  m_signalNameList.resize(p_signals->getCount(), "");

  //! Get an iterator for the list of signals
  STILSignals::Iterator signals_iter;
  signals_iter = p_signals->iterator();

  LONG scan_idx;
  //! Get information for each of the signals
  while (signals_iter.isValid()) {
    //! The iter could point to an ann, a userstatement, userkeyword or a signal-
    //! We only want the signal.
    if ((*signals_iter).getType() == STIL::Signal) {
      //! Get the index values
      fi = MIN( ((STILSignal*)(&(*signals_iter)))->getFirstIndex(), ((STILSignal*)(&(*signals_iter)))->getLastIndex() );
      li = MAX( ((STILSignal*)(&(*signals_iter)))->getFirstIndex(), ((STILSignal*)(&(*signals_iter)))->getLastIndex() );

      STILSignal*  p_tmp_sig = (STILSignal*)(&(*signals_iter));
      for (scan_idx = 0; scan_idx <= (fi-li); ++scan_idx)  {
        if ( p_tmp_sig->getScanIn() > -1)  {
          m_scansArray[p_tmp_sig->getID()+scan_idx] = SCAN_IN;
          m_scanlenArray[p_tmp_sig->getID()+scan_idx] = p_tmp_sig->getScanIn();
        }
        if ( p_tmp_sig->getScanOut() > -1)  {
          m_scansArray[p_tmp_sig->getID()+scan_idx] = SCAN_OUT;
          m_scanlenArray[p_tmp_sig->getID()+scan_idx] = p_tmp_sig->getScanOut();
        }
      }

      //! Determine if the values are increasing or decreasing (to get new
      //!  Signal ID's)
      if ( ((STILSignal*)(&(*signals_iter)))->getFirstIndex() < ((STILSignal*)(&(*signals_iter)))->getLastIndex() )  {
        id_add = 0;
        increasing = TRUE;
      }
      else {
        id_add = li - fi;
        increasing = FALSE;
      }

      //! For all Signals:
      while (fi <= li)  {
        if ( (fi == -1) && (li == -1) ) {
          // no index:
          strcpy(sym_name, (*signals_iter).getName().c_str() );
          tmp_sig = *((STILSignal*)(&(*signals_iter)));
        }
        //! Derive the Signal name (if the signal is indexed)
        //! Create a sstring with the current index number
        else {
          // indexed signal:
          // copy the signal
          tmp_sig = *((STILSignal*)(&(*signals_iter)));
          // create a new name
          sprintf(sym_name,"%s[%d]",(*signals_iter).getName().c_str(), fi);

          //! Create a new unique signal, based on previous signal array
          tmp_sig.setName(sym_name);
          tmp_sig.setFirstIndex(fi);
          tmp_sig.setLastIndex(fi);
          tmp_sig.setID( ((STILSignal*)(&(*signals_iter)))->getID() + id_add);
        }

        //! Save the Signal name in a list of Signal names, referenced by ID.
        m_signalNameList[tmp_sig.getID()] = tmp_sig.getName();

        //! Create new SignalList & add the signal to a signal list
        p_sl = new STILSignalList;
        p_sl->setSigRefText(sym_name);
        p_sl->addSignal(tmp_sig);

        //! Add the Signal list to the symbol table
        m_signalSymtabs[0][sym_name] = p_sl;

        fi++;
        //! Set for the next ID
        if (increasing) id_add++;
        else id_add--;
      }
    }
    signals_iter++;
  }

  // Temporary constructors seeing that "assign()" in not here yet for
  // this version of STL
  vector<char> vc(m_pSTIL->getSignals()->getCount(),' ');
  vector<bool> vb(m_pSTIL->getSignals()->getCount(),false);

  //! Initialize the m_padWFC vectors (used to save WFC's to use for padding)
  m_padWFC = vc;
  m_padWFCSaved = vb;

  //! Get the globally defined symbols
  loadSignalGroups("");  // This will load m_signalSymtabs[0]
  loadProcedures("");
  loadMacroDefs("");
  loadTiming("");

}

//--------------------------------------------------------------------------
//!
//!\brief   Evaluate a signal reference expression
//!
//!\param   sre  STILSigRefExpr & to evaluate
//!
//!\return  (const STILSignalList *) Pointer to eval'd list of STILSignal objects
//!
//--------------------------------------------------------------------------
const STILSignalList*    STILEvalEngine::evalSigRefExpr(const STILSigRefExpr& sre)
{

  TRACEID("STILEvalEngine::evalSigRefExpr",SEV_4);

  STILSignalList     *siglist(NULL);        // ptr to siglist to return
  STILSigRefExpr     sre_copy(sre);         // local copy, can manipulate

  //for debug
  //MSG(SEV_S,("Evaluating SRE: '%s'",sre.getText().c_str()));

  //! Get the location of the SigRef on the symbol table
  LONG idx = getSymtabStackIdx(sre.getText());

  //! If the symbol is on the table, get it's corresponding SignalList and
  //!  return a ptr to it
  if (idx != -1)  {
    map<sstring, STILSignalList*>::const_iterator slIter = m_signalSymtabs[idx].find(sre.getText());
    map<sstring, STILSignalList*>::const_iterator slIterEnd = m_signalSymtabs[idx].end();
    if (slIter != slIterEnd) {
      return (*slIter).second;
    } else {
      MSG(SEV_S,("Could not find symbol"));
    }
  }

  //! Else if the symbol isnt on the table,
  else {
    //! Create a new SignalList
    siglist = new STILSignalList;
    //! Evaluate the current SRE
    (*siglist) = sre_copy.eval(this);

    //! And put the newly evaluated signal list on the hash table
    m_signalSymtabs[1][sre.getText()] = siglist;
  }

  return siglist;

}

//--------------------------------------------------------------------------
//!
//!\brief   Evaluate a waveform character
//!
//!\param   wfcs_obj  The WFCS to evaluate
//!\param   siglist   The siglist to match against the wfcs object
//!\param   no_audits Whether or not to perform some auditing functions (may affect performance/output log size)
//!
//!\return  (const STILVectorEventList *) Pointer to evaluated list of STILVectorEvents
//!
//--------------------------------------------------------------------------
const STILVectorEventList*  STILEvalEngine::evalWFCS(const STILWFCS& wfcs_obj,
                                                  const STILSignalList& siglist,
                                                  bool no_audits)
{

  TRACEID("STILEvalEngine::evalWFCS",SEV_4);

  //! OK: Should anyone try and figure this out in the future (including myself),
  //! here's some handy pseudocode for what this function does:
  //!
  //! WFC(S) = waveform character (string), WI = WaveformItem, WE = WaveformEvent
  //! SRE=SigRefExpr
  //! Purpose: To translate each WFC of a vector WFCS into it's corresponding
  //!  Timing definition, and put each translated WFC into a list (STILVectorEventList)
  //!
  //! For example: if we have defined Waveform (and it is loaded into the environment)
  //!  sigs { 01 { '5ns' P; '15ns' D/U; '35ns' D; '50ns' Z; } }
  //! and a vector statement
  //! V { sigs=10; }, the first VectorEvent should contain the events:
  //!       P/U/D/Z
  //!  and the second VectorEvent should contain the events:
  //!       P/D/D/Z
  //!  And the resultant VectorEventList would contain
  //!       P/U/D/Z    = [0]
  //!       P/D/D/Z    = [1]
  //!  So, VectorEventList[0] = VectorEvent = EventList[0..3]
  //!  And the timings get stored with all of this, too, in a TimeList which
  //!   matches up 1:1 with the EventList.
  //!
  //!  Oh yeah, pseudocode :
  //!
  //!  Actually, I dont want to put down the pseudocode until this is more
  //!   complete (evaluate escape characters, hex/dec bases, etc). There
  //!   should be plenty here to get started.
  //!  Basic idea:
  //!   -flatten out the SRE in the vector into a list of signals
  //!   -for each of these signals,
  //!     -get its corresponding vector WFC
  //!     -get a VectorEvent for this Signal and WFC (for the current WFT)
  //!          from WaveformEval
  //!     -add the VectorEvent to the VectorEventList
  //!   -return the vectoreventlist

  m_eventList.init();                                // clear the old list
  STILVectorEventList  * p_eventlist = &m_eventList; // get ptr to new list

  char            wfc(' ');      // The WFC sitting on front of the WFCS
  char            wfc_real(' '); // The real WFC to replace a % or #
  char            wfctr(' ');    // The WFC after translation
  const STILVectorEvent* p_ve;            // Pointer to current VectorEvent (added to VectorEventList)
  LONG            count;         // Counter- for each of Signals on siglist
  sstring          wfc_list;      // WFC sstring (WFC or WFC List) from WI
  LONG            wfc_select;    // The position in the WFC list of the vector-selected WFC
  LONG            id;            // Signal ID
  LONG            pos;           // Counter

  const STILEventList* el;     // List of Events, set from WE (ie. el = D/U/Z/X)

  STILWaveformItem* p_wfi;     // Ptr to WaveformItem (in Waveform)

  STILWaveform::Iterator wf_iter;      // Waveform Block iter
  STILWaveformItem::Iterator wfi_iter; // WaveformItem Block iter

  sstring  wfcs("");            // plain sstring version of WFCS
  //STILSignalBlock::STILBase    base;  // Signal base (Hex, Dec or Undefined(==WFC) )
  //LONG numbits;

  bool wfcs_is_scan(false);    // flag indicating if wfcs is scan data
  bool wfc_special(false);     // is the current wfc special ('#' or '%')

  const STILEntity* p_matching_parm(NULL);
  sstring matching_parm_wfcs("");

  long sigListCnt = siglist.getCount(); // Save the # of signals in the list- this gets used a lot

  BOOLEAN scan_eval = FALSE;  // whether or not we're evaluating a scan

  //! expand the text and repeats from the STILWFCS object
  wfcs = wfcs_obj.expand();

  //! Audit for a \l value which does not equal the wfcs length
  //! When this happens, we'll need to deal with it but for now, when
  //! the \l N value is identical to wfcs.size(), then things work
  //! properly
  if (wfcs_obj.getBackSlashLCount() != STILWFCS::UndefinedBackSlashL) {
    if (wfcs_obj.getBackSlashLCount() != wfcs.size()) {
      //MSG(SEV_T,("Unsupported \\l specification. Mismatch in length values: "
      //           "WFCS(%s) WFCS.size(%d) \\l.size(%d) %s",wfcs.c_str(),wfcs.size(),
      //           wfcs_obj.getBackSlashLCount(), wfcs_obj.getParseInfo().c_str()));
      MSG(SEV_W,("mismatch in \\l specification."));
    }
  }


  //! Verify that a WaveformTable has been loaded
  if (m_currWFTName == "")  {
    MSG(SEV_T,("No WaveformTable has been loaded: WFCS cannot be evaluated: %s", wfcs_obj.getParseInfo().c_str() ));
  }

  //debug code
  //MSG(SEV_S,("SigRefText: %s {%s}",siglist.getSigRefText().c_str(),wfcs_obj.getParseInfo().c_str()));

  //! attempt to locate the associated signal or signal group
  //! in the list of parms passed into this procedure/macro. If a match
  //! was found then this will need to be used to get values for
  //! subsequent # and % characters in the WFCS sstrings.
  p_matching_parm = m_parmsTab.locateTableEntity(siglist.getSigRefText());

  //! If we did find a match, be sure that the same number of signals
  //! exists in the matching parm as in the siglist passed into this
  //! function.
  if (p_matching_parm) {
    matching_parm_wfcs = ((STILWFCS *)p_matching_parm)->expand();
    MSG(SEV_1,("Matching parm: %s = %s",siglist.getSigRefText().c_str(),
                matching_parm_wfcs.c_str()));
    if (matching_parm_wfcs.size() != sigListCnt) {
      MSG(SEV_T,("Count of signals mismatch (%d != %d) for parm: %s",
                matching_parm_wfcs.size(),sigListCnt,
                siglist.getSigRefText().c_str()));

    }
  }

  //debug info
  //MSG(SEV_I,("wfcs.size() : %d  wfcs : '\n%s'",wfcs.size(),wfcs.c_str()));

  //! If we need to expand a single # or % to fit the number of signals
  if (wfcs == "#" || wfcs == "%") {
    //! expand the WFCS based on the count of signals
    for (count=1; count < sigListCnt; count++) { wfcs += wfcs[0]; }
  }

  //! Evaluate the WFC for each of the Signals on the list
  count = 0;
  while (wfcs.size()) {

    scan_eval = FALSE;

    //! Pick off the first WFC
    wfc = wfcs[0];

    //! Get the ID of the signal associated with this WFC
    id = siglist[count].getID();


    //! If this is a special % or # WFC
    if (wfc == '%' || wfc == '#') {

      //! Default real WFC to unknown ('?')
      wfc_real = '?';

      //! Indicate that we have now saved the pad WFC for this signal
      m_padWFCSaved[id] = true;

      // NOTE: Direct matches take precidence over scan or component matches
      //! if we found a parm passed into this proc/macro which has the
      //! same signal or signalgroup name as the signallist passed
      //! into this function

      //! If we have a direct name match with the parms passed in
      if (p_matching_parm) {
        //! Grab the matching WFC from the passed parm and save as the real WFC
        wfc_real = matching_parm_wfcs[count];
      }
      //! Else no explicit parm matching this sigref so if the WFC is a #
      else if (wfc == '#') {

        //! If there is no scan data available
        if (m_scanMatrix.getScanStringType(id)
            == ScanDisabled) {

          //! Ensure we got a pad WFC for this signal
          if (   (m_padWFC[id] == ' ')
              && (!no_audits) ) {
            //! If we're processing a macro-
            if (m_inMacro)  {
              //! Macro pads happen differently than proc's. Use saved previous
              //!  state (from before Macro call).
              m_padWFC[id] = m_currWFCBuffer[id];
              MSG(SEV_I,("No pad WFC specified for filling unspecified Macro scan data %s",
                         wfcs_obj.getParseInfo().c_str()));
              MSG(NOID ,("  Signal: %s,  ID: %d ; Using last WFC=%c.",
                         siglist[count].getName().c_str(), id, m_currWFCBuffer[id]));
            }
            else { //!m_inMacro
              //! Not necessarily a terminal error- spec leaves behavior for
              //!  this case in procedures undefined/unspecified (we'll Terminate)
              MSG(SEV_S,("No pad WFC specified for filling unspecified scan data %s",
                         wfcs_obj.getParseInfo().c_str()));
              MSG(NOID ,("  Signal: %s    ID: %d",
                         siglist[count].getName().c_str(), id));
              MSG(NOID ,("MacroDef or Procedure must be modified to specify a pad WFC."));
              MSG(NOID ,("See STIL spec 1450 clause 24.5 for details"));
              MSG(SEV_T,("Unable to continue processing without pad WFC data."));
            }
          }

          //! Indicate that the current event list has scan events
          p_eventlist->setHasScanEvents(true);

          //! Extract real WFC from this signals pad WFC vector entry
          wfc_real = m_padWFC[id];

        }
        //! Else grab the scan data for this signal/latch
        else {

          //! Indicate that the current event list has scan events
          p_eventlist->setHasScanEvents(true);


          ///////////////intercept here for previous eval.......//////////
          // Something Im testing to potentially speed up processing-
          //  please dont delete!!
          //if (m_scanMatrix.hasCurrentEventList(id))  {
          //  p_ve = m_scanMatrix.getCurrentEventList(id);
          //
          //
          //} else {
          //  // Set flag indicating we're evaluating a scan state so the evantlist
          //  // can be set into the scan matrix once evaluated:
          //  scan_eval = TRUE;
          //}



          //! Get the real WFC from the current scan data for this signal
          wfc_real = m_scanMatrix.getCurrentScanWFC(id);

          //! If this is a padded scan state ('.') from the scan matrix
          if (wfc_real == '.') {

            //! Ensure we got a pad WFC for this signal
            if (   (m_padWFC[id] == ' ')
                && (!no_audits) ) {
              MSG(SEV_S,("No pad WFC specified for padding scan data %s",
                         wfcs_obj.getParseInfo().c_str()));
              MSG(NOID ,("  Signal: %s    ID: %d",
                         siglist[count].getName().c_str(), id));
              MSG(NOID ,("MacroDef or Procedure must be modified to specify a pad WFC."));
              MSG(NOID ,("See STIL spec 1450 clause 24.5 for details"));
              MSG(SEV_T,("Unable to continue processing without pad WFC data."));
            }

            //! Extract the appropriate pad WFC from the pad WFC vector
            wfc_real = m_padWFC[id];
          }

          //! Ensure we got some scan data
          if (   (wfc_real == '\0')
              && (!no_audits) ) {
            MSG(SEV_T,("No more scan data avaliable for signal ID: %d  %s",
                       id,wfcs_obj.getParseInfo().c_str()));
          }

          //! Move to the next available scan event for this signal
          m_scanMatrix.moveToNextScanEvent(id);

        } // end else grab scan data

      } // end else if wfc == #

      //! Else no parm patch and not a # then must be a component based % match
      else {
        //! For now issue terminal error message about unsupported component
        //!   based parameter matching
        MSG(SEV_S,("Only name-based parameter matching currently support."));
        MSG(SEV_T,("Component-based parameter matching unsupported at this time. \n   Must add support for component-based matching of parms. %s",
                  wfcs_obj.getParseInfo().c_str()));
        wfc_real = '?';

      }

      //! Place the real WFC value over top of the special WFC for evaluation
      wfcs[0] = wfc_real;

    } // end if a special % or # WFC

    //! Else ... a normal WFC
    else {
      //! if this signal does not have a pad WFC saved yet
      if (!m_padWFCSaved[id]) {
        //! Store the current defined WFC for this signal
        m_padWFC[id] = wfc;
      }
    }



    //! Get the Signal base, and the number of bits for the base
    //base = siglist[count].getBase();
    //numbits = siglist[count].getBaseNumBits();
    //if (numbits == 0) numbits = 1; //default is 0- for UndefinedBase(WFC)


    //! Translate the current WFC representation(wfc/hex/dec) to a wfc
    //!  and take that peice off of the sstring (wfcs)
    wfctr = siglist[count].evalTrans(wfcs, wfcs_obj.getLineNumber());

    //! Save this WFC in the WFC buffer
    m_currWFCBuffer[id] = wfctr;

    //! Report any problems encountered in evalTrans
    if (wfctr == '!') {
      MSG(SEV_S,("Problems evaluating WFC \"%s\" for Signal ID %d : %s",
                wfcs_obj.getValue().c_str(),
                id, wfcs_obj.getParseInfo().c_str() ));
    }

    //! Convert the WFC into a vector event
    p_ve = &(m_pCurrWFEval->getVectorEvent(id, wfctr, (!no_audits) ));

    //! If a vector event was programmed for this character
    if (p_ve->getCount() )  {
      //! Add the vector event to the vector event list
      p_eventlist->addVectorEvent(*p_ve);
    }
    //else:
    //  no need to print any warning here- there will be plenty of
    //  errors/warnings printed already at this point if there is no VecEvent.

    //! Bump to the next signal for evaluation of the next WFC
    count++;

//-------------------------------------------------------------------
// Following no longer needed now that we don't call evalWFCS on
// Macro/Procedure invocation parameters
//-------------------------------------------------------------------
//  //! If we have a single signal in the signal list (per STIL spec)
//  //!  & there still remains WFCs to interpret
//  if (   (sigListCnt == 1)
//      && (wfcs.size()) )  {
//
//    //! If the single signal is a ScanIn or ScanOut
//    if (   (siglist[0].getScanIn() >= 0)
//        || (siglist[0].getScanOut() >= 0) ) {
//
//      //! Reset the signal count back to 0 to use that signal to
//      //!  interpret the subsequent WFC's
//      count = 0;
//    }
//  } // if single signal and remaining WFCs

    //! Ensure that we have more signals to associate WFC's with
    if ( wfcs.size() && (count >= sigListCnt) )
    {
      // Only audit when base is undefined, not when base is hex or dec-
      //  with hex/dec there can typically be a lot of padding bits that get
      //  dropped that will not be evaluated. That is not an error.
      //if (siglist[count].getBase() == STILSignalBlock::UndefinedBase) {
      // INSTEAD: This should perform the same check, but presumably faster:
      if (count < sigListCnt) {
        MSG(SEV_S,("There are remaining WFC's which weren't evaluated: %s  %s",
                  wfcs.c_str(),wfcs_obj.getParseInfo().c_str() ));
        MSG(NOID ,("Current signallist index: %d of %d",
                  count, sigListCnt ));
      }
      wfcs = "";  // cause while loop to stop
    }

  } // end of while loop until wfcs is empty

  //! Ensure the have matching # of events and # of signals
  if (   (sigListCnt != p_eventlist->getCount())
      && (!no_audits) ) {

    MSG(SEV_S,("Evaluation resulted in a mismatch in #signals(%d) and #events(%d).",
              sigListCnt, p_eventlist->getCount()))
    MSG(NOID ,("WFCS: '%s'  %s",wfcs_obj.getValue().c_str(),wfcs_obj.getParseInfo().c_str()))

  }

  return p_eventlist;

}

//--------------------------------------------------------------------------
//!
//!\brief   Locate the Procedure being called and setup for processing it
//!
//!\param   call STIL Call block with parms
//!
//!\return  (const STILProcedure *) Pointer to STILProcedure being called
//!
//--------------------------------------------------------------------------
const STILProcedure *  STILEvalEngine::callProcedure(const STILCall & call)  {

  TRACEID("STILEvalEngine::callProcedure",SEV_4);

  const STILEntity* pSym;

  STILProcedure * p_pro(NULL);
  sstring          name(call.getName());

  //! Attempt to locate the Procedure in the current symbol table
  pSym = m_proSymTab.locateTableEntity(name);

  //! If we did not find it
  if (!pSym) {
    //! Severe Error
    MSG(SEV_S,("Failed to locate Procedure: %s",name.c_str()));
  }
  //! Else
  else {
    //! Save the buffer of current WFC states, so that they may be restored
    //!  after returning from this procedure.
    m_WFCBufferStack.push(m_currWFCBuffer);

    //! Call "saveWaveformTable()" to save the current WFT name on the stack
    saveWaveformTable();

    //! Ensure the located symbol is a Procedure
    if (pSym->getType() != STIL::Procedure)  {
      MSG(SEV_T,("Internal Error locating Procedure: %s",name.c_str()));
    }

    //! Set return pointer to Procedure
    p_pro = (STILProcedure *)pSym;

    //! Do any setup processing of the procedure with called parameters
    setupProcedure(*p_pro,call);

  }

  //! Return ptr to procedure
  return p_pro;
}

//--------------------------------------------------------------------------
//!
//!\brief   Return from a procedure related to most recent "callProcedure"
//!
//!\param
//!
//!\return  A STILCondition statement, that restores the pin states to
//!          the state that they were in before the procedure was called.
//!         (a procedure call does not carry over any pin data from the call,
//!          unlike a macro which retains pin data after the return)
//!
//--------------------------------------------------------------------------
const STILCondition* STILEvalEngine::returnProcedure() {

  TRACEID("STILEvalEngine::returnProcedure",SEV_4);

  //! Call "restoreWaveformTable()" to restore to the WFT that was active
  //!    prior to entering into this procedure
  restoreWaveformTable();

  //! Initialize the parms symbol table
  m_parmsTab.init(STILEntityTable::ALLOC);


  //! Restore the states from before the procedure call
  m_currWFCBuffer = m_WFCBufferStack.top();
  m_WFCBufferStack.pop();

  //! Create and init the Condition if needed
  if (m_pProcReturnCondition == NULL) m_pProcReturnCondition = new STILCondition;
  m_pProcReturnCondition->init();

  //! Create the peices used to construct a Condition
  STILVectorItem    vi;
  STILWFCS          wfcs_obj;
  STILSigRefExpr    sre;
  sstring            buff_val;
  STILWFCSItem     wfcsItem;

  //! For each Signal in the current WFC buffer,
  for (LONG i = 0; i < m_currWFCBuffer.size(); ++i)  {
    //! If there was a restorable state,
    if (m_currWFCBuffer[i] != '-') {
      //! init the peices of a STILCondition
      vi.init();
      wfcs_obj.init();
      wfcsItem.init();
      sre.init();
      buff_val = "";

      //! and assemble them
      sre.setName(m_signalNameList[i]); // unimportant
      sre.addId(m_signalNameList[i]);   // important
      vi.setSigRefExpr(sre);

      buff_val += m_currWFCBuffer[i];
      wfcsItem.setValue(buff_val);
      wfcs_obj.setValue(buff_val);      // original straight text- unimportant for eval purposes, but it is printed in various places.
      wfcs_obj.addWFCSItem(wfcsItem); // Needed if it is to be eval'd
      vi.setWFCS(wfcs_obj);

      m_pProcReturnCondition->addVectorItem(vi);
    }
  }

  // for debug :
  //m_pProcReturnCondition->write(stdout);


  //! Return the freshy new STLCondition
  return m_pProcReturnCondition;

}

//--------------------------------------------------------------------------
//!
//!\brief   Do setup processing for the called macrodef with calling parms
//!
//!\param   pro  STILProcedure &  - Procedure to be setup
//!\param   call const STILCall & - Calling Call block parms
//!
//!\return  void
//!
//--------------------------------------------------------------------------
void STILEvalEngine::setupProcedure(STILProcedure & pro,
                                   const STILCall & call) {

  TRACEID("STILEvalEngine::setupProcedure",SEV_4);

  STILProcedure::Iterator           pro_iter(pro.iterator());
  STILCall::ConstIterator           call_iter(call.constIterator());

  const STILSignalList            * p_sl;
  const STILWFCS                  * p_wfcs;
        STILWFCS                  * p_wfcs_new;

  STILVectorItem                  * p_vi;
  STILShift                       * p_shift(NULL);
  STILVectorBlock                 * p_vb;

  const STILEntity* pSym;

  LONG num_pre_shift_scans(0);
  LONG num_post_shift_scans(0);
  LONG arg_count(0);

  LONG i;
  LONG pin_idx;

  sstring parm_name;
  sstring wfcs;

  // Temporary constructors seeing that "assign()" in not here yet for
  // this version of STL
  vector<char> vc(m_pSTIL->getSignals()->getCount(),' ');
  vector<bool> vb(m_pSTIL->getSignals()->getCount(),false);

  //! Initialize the m_padWFC vector (used to save WFC's to use for padding)
  m_padWFC = vc;
  m_padWFCSaved = vb;

  //! Init the scan matrix
  m_scanMatrix.init();

  //! Ensure that we don't have the situation of nested procedures with
  //! parameters...if we get there then we need to make this a stack of
  //! symbol tables.

  //! If there are entries in the current parms symbol table
  if (m_parmsTab.size()) {
    MSG(SEV_T,("Unsupported STIL file: Nested procedures with parameters. %s",
              call.getParseInfo().c_str()));
  }


  //! Loop through all parameters (vector items) in this call instance
  while (call_iter.isValid()) {
    //! If this entry is a VectorItem
    if ((*call_iter).getType() == STIL::VectorItem) {

      //! Increment the argument count
      arg_count++;

      //! Get a pointer to the vector item
      p_vi = (STILVectorItem *) &(*call_iter);

      //! Call evalSigRefExpr to evaluate the signal reference expression
      p_sl = evalSigRefExpr(*(p_vi->getSigRefExpr()) );

      //! Get a pointer to the WFCS
      p_wfcs = p_vi->getWFCS();

      MSG(SEV_2,("Call arg #%d  SignalList-count: %d  WFCS-count: %d",
                 arg_count,p_sl->getCount(),p_wfcs->expand().length()));

      //! If this parameter is scan data
      if (   (p_sl->getCount() == 1)
          && (    (*p_sl)[0].getScanIn()  != -1
              ||  (*p_sl)[0].getScanOut() != -1
             )
         ) {

        //! Save the pin index
        pin_idx = (*p_sl)[0].getID();

        //! Initialize this pin's scan sstring to the appropriate scan type
        if ((*p_sl)[0].getScanIn()  != -1) {
          m_scanMatrix.setScanStringType(pin_idx,ScanIn);
        }
        else {
          m_scanMatrix.setScanStringType(pin_idx,ScanOut);
        }

        //! Expand out and \r constructs and get it to a pure
        wfcs = p_wfcs->expand();

        //! Audit for a \l value which does not equal the wfcs length
        //! When this happens, we'll need to deal with it but for now, when
        //! the \l N value is identical to wfcs.size(), then things work
        //! properly
        if (p_wfcs->getBackSlashLCount() != STILWFCS::UndefinedBackSlashL) {
          if (p_wfcs->getBackSlashLCount() != wfcs.size()) {
            //MSG(SEV_T,("Unsupported \\l specification. Mismatch in length values: "
            //           "WFCS(%s) WFCS.size(%d) \\l.size(%d) %s", wfcs.c_str(), wfcs.size(),
            //           p_wfcs->getBackSlashLCount(), p_wfcs->getParseInfo().c_str()));
            MSG(SEV_W,("mismatch in \\l specification."));
          }
        }

        //! For all scan data events associated with this signal
        for (i=0; i<wfcs.size(); i++) {

// Severe error no longer valid now that we are storing STILVectorEvents
// in the scan matrix instead of just single STILEvents
//        // Ensure that this vector event has only one STILEvent
//        if ( (*p_el)[i].getCount() > 1) {
//          MSG(SEV_S,("Scan data WFC maps to multiple STIL Events. %s",
//              (*call_iter).getParseInfo().c_str()));
//          MSG(NOID, ("  All event other than the first are ignored."));
//          MSG(NOID, ("  Pin index: %d", pin_idx));
//        }

          //! Add this scan data event to the scan matrix
          //m_scanMatrix[pin_idx].addVectorEvent((*p_el)[i]);
          m_scanMatrix[pin_idx].addWFC(wfcs[i]);



        } // end for all scan data events
      } // end if scan data
      //! Else not scan data so save it as normal paramaterized data
      else {

        //! Get the text of the parameter name passed in
        parm_name = p_vi->getSigRefExpr()->getText();

        //! Attempt to locate the parameter in the current symbol table
        pSym = m_parmsTab.locateTableEntity(parm_name);

        //! If we did not find it
        if (!pSym) {

          //! Allocate a copy of the event list from the evaluation above
          p_wfcs_new = new STILWFCS(*p_wfcs);
          p_wfcs_new->setName(parm_name);

          // Add this parm/wfcs to the parameter table
          m_parmsTab.addTableEntity(p_wfcs_new);

        }
        //! Else parmeter already specified
        else {
          //! Severe error
            MSG(SEV_S,("Duplicate parameter ignored: %s  %s",parm_name.c_str(),
                      p_vi->getSigRefExpr()->getParseInfo().c_str()));
        }

      }

    }

    //! iterate to next parameter
    call_iter++;


  }

  //! If the scan matrix has any data to process
  if (m_scanMatrix.getMaxScanLength() > 0) {

    //MSG(SEV_I,("Scan Matrix before normalize()..."));
    //m_scanMatrix.print();

    //! Normalize the scan matrix
    m_scanMatrix.normalize();

    //MSG(SEV_I,("Scan Matrix after normalize()..."));
    //m_scanMatrix.print();
  }

  //! Now prepare the procedure based on new scan matrix above

  //! While there are STIL entities within this procedure
  while (pro_iter.isValid()) {

    //! Determine processing based on the entity type
    switch ((*pro_iter).getType()) {

      //! When the entity type is a Vector
      case STIL::Vector:
        p_vb = (STILVectorBlock *) &(*pro_iter);
        //! If this vector has a #
        if (p_vb->getHasPoundSign()) {
          //! Incement the number of pre or post shift scan vectors
          if (p_shift == NULL) { num_pre_shift_scans++; }
          else                 { num_post_shift_scans++; }
        }
        break;

      case STIL::Shift:
        if (p_shift == NULL) {
          p_shift = (STILShift *) &(*pro_iter);
        }
        else {
          MSG(SEV_T,("Multiple Shift blocks within a procedure %s",
                    pro.getParseInfo().c_str()));
        }
        break;


    } // end switch

    pro_iter++;

  } // end while

  //! If we encountered a shift block
  if (p_shift) {
    //! Patch the shift block count based on this scan matrix instance
    p_shift->setCount(m_scanMatrix.getMaxScanLength() - (num_pre_shift_scans +
                                                        num_post_shift_scans));
  }

}

//--------------------------------------------------------------------------
//!
//!\brief   Locate the MacroDef being called and setup for processing it
//!
//!\param   macro STIL Macro block with parms
//!
//!\return  const STILMacro * - pointer to list of STILMacro being called
//!
//--------------------------------------------------------------------------
const STILMacroDef *  STILEvalEngine::callMacroDef(const STILMacro & macro)  {

  TRACEID("STILEvalEngine::callMacroDef",SEV_4);

  const STILEntity* pSym;

  STILMacroDef * p_mac(NULL);
  sstring         name(macro.getName());

  //! Attempt to locate the MacroDef in the current symbol table
  pSym = m_macSymTab.locateTableEntity(name);

  //! If we did not find it
  if (!pSym) {
    //! Severe Error
    MSG(SEV_S,("Failed to locate MacroDef: %s",name.c_str()));
  }
  //! Else
  else {
    //! Ensure the located symbol is a MacroDef
    if (pSym->getType() != STIL::MacroDef)  {
      MSG(SEV_T,("Internal Error locating MacroDef: %s",name.c_str()));
    }
    //! Set return pointer to MacroDef
    p_mac = (STILMacroDef *)pSym;

    //! Do any setup processing of the macrodef with called parameters
    setupMacroDef(*p_mac,macro);

    //! Set flag indicating that we're currently processing a macro
    m_inMacro = TRUE;

  }

  //! Return ptr to macrodef
  return p_mac;
}

//--------------------------------------------------------------------------
//!
//!\brief   Return from a macro related to most recent "callMacroDef"
//!
//!\param    none
//!
//!\return  void - unlike a procedure, the state set in the macro data carries
//!                   over into the active pattern block
//!
//--------------------------------------------------------------------------
void STILEvalEngine::returnMacroDef() {

  TRACEID("STILEvalEngine::returnMacroDef",SEV_4);

  //! Initialize the parms symbol table
  m_parmsTab.init(STILEntityTable::ALLOC);

  //! Set flag indicating that we're done processing a macro
  m_inMacro = FALSE;

}

//--------------------------------------------------------------------------
//!
//!\brief   Do setup processing for the called macrodef with calling parms
//!
//!\param    md    Macrodef to be setup
//!\param    macro Calling Macro block parms
//!
//!\return  void
//!
//--------------------------------------------------------------------------
void STILEvalEngine::setupMacroDef(const STILMacroDef & md,
                                   const STILMacro & macro) {

  TRACEID("STILEvalEngine::setupMacroDef",SEV_4);

  STILMacroDef::ConstIterator       macdef_iter(md.constIterator());
  STILMacro::ConstIterator          macro_iter(macro.constIterator());

  const STILSignalList            * p_sl;
  const STILWFCS                  * p_wfcs;
        STILWFCS                  * p_wfcs_new;

  STILVectorItem                  * p_vi;
  STILShift                       * p_shift(NULL);
  STILVectorBlock                 * p_vb;
  STILVectorEventList             * p_vel;

  const STILEntity* pSym;

  LONG num_pre_shift_scans(0);
  LONG num_post_shift_scans(0);
  LONG arg_count(0);

  LONG i;
  LONG pin_idx;

  sstring parm_name;
  sstring wfcs;

  // Temporary constructors seeing that "assign()" in not here yet for
  // this version of STL
  vector<char> vc(m_pSTIL->getSignals()->getCount(),' ');
  vector<bool> vb(m_pSTIL->getSignals()->getCount(),false);

  //! Initialize the m_padWFC vector (used to save WFC's to use for padding)
  m_padWFC = vc;
  m_padWFCSaved = vb;

  //! Init the scan matrix
  m_scanMatrix.init();

  //! Ensure that we don't have the situation of nested procedures with
  //! parameters...if we get there then we need to make this a stack of
  //! symbol tables.

  //! If there are entries in the current parms symbol table
  if (m_parmsTab.size()) {
    MSG(SEV_T,("Unsupported STIL file: Nested procedures with parameters. %s",
              macro.getParseInfo().c_str()));
  }


  //! Loop through all parameters (vector items) in this macro instance
  while (macro_iter.isValid()) {
    //! If this entry is a VectorItem
    if ((*macro_iter).getType() == STIL::VectorItem) {

      //! Increment the argument count
      arg_count++;

      //! Get a pointer to the vector item
      p_vi = (STILVectorItem *) &(*macro_iter);

      //! Call evalSigRefExpr to evaluate the signal reference expression
      p_sl = evalSigRefExpr(*(p_vi->getSigRefExpr()) );

      //! Get a pointer to the WFCS
      p_wfcs = p_vi->getWFCS();

      MSG(SEV_2,("Macro arg #%d  SignalList-count: %d  WFCS-count: %d",
                 arg_count,p_sl->getCount(),p_wfcs->expand().length()));

      //! If this parameter is scan data
      if (   (p_sl->getCount() == 1)
          && (    (*p_sl)[0].getScanIn()  != -1
              ||  (*p_sl)[0].getScanOut() != -1
             )
         ) {

        //! Save the pin index
        pin_idx = (*p_sl)[0].getID();

        //! Initialize this pin's scan sstring to the appropriate scan type
        if ((*p_sl)[0].getScanIn()  != -1) {
          m_scanMatrix.setScanStringType(pin_idx,ScanIn);
        }
        else {
          m_scanMatrix.setScanStringType(pin_idx,ScanOut);
        }

        //! Expand out and \r constructs and get it to a pure
        wfcs = p_wfcs->expand();

        //! Audit for a \l value which does not equal the wfcs length
        //! When this happens, we'll need to deal with it but for now, when
        //! the \l N value is identical to wfcs.size(), then things work
        //! properly
        if (p_wfcs->getBackSlashLCount() != STILWFCS::UndefinedBackSlashL) {
          if (p_wfcs->getBackSlashLCount() != wfcs.size()) {
            //MSG(SEV_T,("Unsupported \\l specification. Mismatch in length values: "
            //           "WFCS(%s) WFCS.size(%d) \\l.size(%d) %s", wfcs.c_str(), wfcs.size(),
            //           p_wfcs->getBackSlashLCount(), p_wfcs->getParseInfo().c_str()));
            MSG(SEV_W,("mismatch in \\l specification."));
          }
        }

        //! For all scan data events associated with this signal
        for (i=0; i<wfcs.size(); i++) {

// Severe error no longer valid now that we are storing STILVectorEvents
// in the scan matrix instead of just single STILEvents
//        // Ensure that this vector event has only one STILEvent
//        if ( (*p_el)[i].getCount() > 1) {
//          MSG(SEV_S,("Scan data WFC maps to multiple STIL Events. %s",
//              (*macro_iter).getParseInfo().c_str()));
//          MSG(NOID, ("  All event other than the first are ignored."));
//          MSG(NOID, ("  Pin index: %d", pin_idx));
//        }

          //! Add this scan data event to the scan matrix
          m_scanMatrix[pin_idx].addWFC(wfcs[i]);



        } // end for all scan data events
      } // end if scan data
      //! Else not scan data so save it as normal paramaterized data
      else {

        //! Get the text of the parameter name passed in
        parm_name = p_vi->getSigRefExpr()->getText();

        //! Attempt to locate the parameter in the current symbol table
        pSym = m_parmsTab.locateTableEntity(parm_name);

        //! If we did not find it
        if (!pSym) {

          //! Allocate a copy of the event list from the evaluation above
          p_wfcs_new = new STILWFCS(*p_wfcs);
          p_wfcs_new->setName(parm_name);

          // Add this parm/wfcs to the parameter table
          m_parmsTab.addTableEntity(p_wfcs_new);

        }
        //! Else parmeter already specified
        else {
          //! Severe error
            MSG(SEV_S,("Duplicate parameter ignored: %s  %s",parm_name.c_str(),
                      p_vi->getSigRefExpr()->getParseInfo().c_str()));
        }

      }

    }

    //! iterate to next parameter
    macro_iter++;

  }

  //! If the scan matrix has any data to process
  if (m_scanMatrix.getMaxScanLength() > 0) {

    //MSG(SEV_I,("Scan Matrix before normalize()..."));
    //m_scanMatrix.print();

    //! Normalize the scan matrix
    m_scanMatrix.normalize();

    //MSG(SEV_I,("Scan Matrix after normalize()..."));
    //m_scanMatrix.print();
  }

  //! Now prepare the procedure based on new scan matrix above

  //! While there are STIL entities within this procedure
  while (macdef_iter.isValid()) {

    //! Determine processing based on the entity type
    switch ((*macdef_iter).getType()) {

      //! When the entity type is a Vector
      case STIL::Vector:
        p_vb = (STILVectorBlock *) &(*macdef_iter);
        //! If this vector has a #
        if (p_vb->getHasPoundSign()) {
          //! Incement the number of pre or post shift scan vectors
          if (p_shift == NULL) { num_pre_shift_scans++; }
          else                 { num_post_shift_scans++; }
        }
        break;

      case STIL::Shift:
        if (p_shift == NULL) {
          p_shift = (STILShift *) &(*macdef_iter);
        }
        else {
          MSG(SEV_T,("Multiple Shift blocks within a procedure %s",
                    md.getParseInfo().c_str()));
        }
        break;


    } // end switch

    macdef_iter++;

  } // end while

  //! If we encountered a shift block
  if (p_shift) {
    //! Patch the shift block count based on this scan matrix instance
    p_shift->setCount(m_scanMatrix.getMaxScanLength() - (num_pre_shift_scans +
                                                        num_post_shift_scans));
  }

}

//--------------------------------------------------------------------------
//!
//!\brief   Locate the symbol on a symbol table and return the index
//!           of that symbol table (also used by evalSigRefExpr)
//!
//!\param   symbol The symbol to look up
//!
//!\return  LONG - The symbol table stack index
//!
//--------------------------------------------------------------------------
LONG STILEvalEngine::getSymtabStackIdx(const sstring & symbol) const {

  TRACEID("STILEvalEngine::getSymtabStackIdx-private",SEV_4);

  //! Stack consists of 2 layers of symbol tables:
  //! First level  [0] : Global Signals and SignalGroups (can't redefine each other)
  //! Second level [1] : Named SignalGroups- definition can override a global
  //!        definition, but cannot override another loaded named SignalGroup

  LONG       curr_stack_idx = 1;                    // Start at top of stack
  BOOLEAN    found          = FALSE;
  //! Search down the stack until the symbol is found
  while ( (curr_stack_idx >= 0) && (!found) ) {
    map<sstring, STILSignalList*>::const_iterator slIter = m_signalSymtabs[curr_stack_idx].find(symbol);
    map<sstring, STILSignalList*>::const_iterator slIterEnd = m_signalSymtabs[curr_stack_idx].end();
    if (slIter == slIterEnd) --curr_stack_idx;
    else   {
      found = TRUE;
    }
  }

  //! If not found, return -1, Otherwise return the stack index of the symbol
  if (!found) return -1;
  else        return curr_stack_idx;

}


//--------------------------------------------------------------------------
//!
//!\brief   Save the current Waveform Table for future restore
//!
//!\param
//!
//!\return  void
//!
//--------------------------------------------------------------------------
void STILEvalEngine::saveWaveformTable() {

  TRACEID("STILEvalEngine::saveWaveformTable",SEV_4);

  //! Ensure there is currently a WFT loaded
  if (m_currWFTName == "") {
    MSG(SEV_T,("Attempt to save current WaveformTable failed.  No WaveformTable active."));
  }

  MSG(SEV_2,("Saving WaveformTable for subsequent restore. WFT name is '%s'",
            m_currWFTName.c_str()));

  //! Push the current WFT name on to the stack
  m_WFTStack.push(m_currWFTName);

}

//--------------------------------------------------------------------------
//!
//!\brief   Restore to the most recently saved Waveform Table
//!
//!\param
//!
//!\return  void
//!
//--------------------------------------------------------------------------
void STILEvalEngine::restoreWaveformTable() {

  TRACEID("STILEvalEngine::restoreWaveformTable",SEV_4);

  sstring popped_wft_name;

  //! Ensure there is currently a WFT loaded
  if (m_WFTStack.size() == 0) {
    MSG(SEV_T,("Attempt to restore previous WaveformTable failed.  No previous WaveformTables."));
  }

  //! Pop the previous WFT name off of the stack
  popped_wft_name = m_WFTStack.top();
  m_WFTStack.pop();

  MSG(SEV_2,("Restoring Waveform Table... was: '%s'  now: '%s'",
            m_currWFTName.c_str(), popped_wft_name.c_str()));

  //! If the newly restored WFT name has changed
  if (popped_wft_name != m_currWFTName) {
    //! Call "loadWaveformTable to load the new WFT and make it current
    loadWaveformTable(popped_wft_name);
  }

}

//--------------------------------------------------------------------------
//!
//!\brief   Determine which Signals (by Signal ID) are clocks
//!
//!\param
//!
//!\return  void
//!
//--------------------------------------------------------------------------
void STILEvalEngine::findClocks() {

  TRACEID("STILEvalEngine::findClocks",SEV_4);

  //!* NOTE:
  //! This function goes through all Waveforms in each of the WaveformTables
  //!  of the currently loaded Timing block.
  //! Any Signal that has a clock waveform defined for it
  //!  will be set as a CLK. This differs from the findScanClocks function,
  //!  which searches the loaded Procedures/Macros for shift blocks, and finds
  //!  pins assigned a clock pulse in a vector statement.
  //! Here the pin has a clock Waveform that MAY be used, in findScanClocks the
  //!  clock Waveform IS ACTUALLY used.

  BOOLEAN   clk_found;
  STILWaveform* p_wf;             // ptr to current waveform
  STILWaveform::Iterator wf_iter; // Waveform block iterator
  const STILSignalList* p_sl;
  sstring         wfcs;
  LONG           i, id;
  STILWFCSItem  wfcsItem;
  STILWFCS       wfcs_obj;
  const STILVectorEventList* p_vel;
  sstring         wfcs_i;
  LONG           vel_num;         // index on the vector event list
  LONG           el_num;          // index on the event list
  LONG           sl_num;          // index on the signal list
  LONG           sl_id;           // The Signal ID of sl[sl_num]
  STILEvent      event1 = Unknown,
                 event2 = Unknown,
                 event3 = Unknown;
  BOOLEAN pos_clk = FALSE;
  STILWaveformItem* p_wfitem;
  STILWaveforms* p_wfs;
  STILTiming::Iterator tim_iter = m_pTiming->iterator();  // Iterator for the current Timing block
  STILWaveformTable::Iterator wft_iter; // Iterator for the WaveformTable block
  STILWaveforms::Iterator     wfs_iter; // Iterator for the Waveforms block

  BOOLEAN firstLoad = TRUE;


  //! ITerate through the currently loaded Timings block
  while (tim_iter.isValid())  {


    //! Look for WaveformTable blocks
    if ( (*tim_iter).getType() == STIL::WaveformTable)  {

      //! Load the WFT for evalWFCS
      loadWaveformTable( (*tim_iter).getName() );

      // Once the waveformtable is loaded the number of signals in the
      //  waveformtable is saved in m_wfArraySize. We can now create a
      //  clocks array of the same size and initialize all clocks to unknowns.
      // We cant do it earlier because m_wfArraySize isnt set until the first
      //  wft is loaded.
      if (firstLoad == TRUE) {
        //! If the clk array has not yet been initialized, create it
        if (m_clocksArray == NULL)  {
          m_clocksArray = new UCHAR[m_wfArraySize];
        }
        //! Initialize the array
        for (i = 0; i < m_wfArraySize; i++)  {
          m_clocksArray[i] = NOT_A_CLOCK;
        }
        firstLoad = FALSE;
      }


      wft_iter =  ((STILWaveformTable*)(&(*tim_iter)))->iterator();
      //! And iterate through each of them
      while (wft_iter.isValid())  {
        //! Look for Waveforms blocks
        if ( (*wft_iter).getType() == STIL::Waveforms )  {
          p_wfs = (STILWaveforms*)(&(*wft_iter));

          //! Assign a Waveforms block iterator.
          wfs_iter = p_wfs->iterator();

          //! For all the Waveform objects inside the Waveforms block:
          while (wfs_iter.isValid())  {

            if ((*wfs_iter).getType() == STIL::Waveform)  {
              clk_found = FALSE;

              p_wf = (STILWaveform*)(&(*wfs_iter));
              //! Get a Signal list
              //sl = p_wf->getSigRefExpr()->eval(this);
              p_sl = (evalSigRefExpr(  (*(p_wf->getSigRefExpr())) ));

              //! For each waveform item in the Waveform block, and while CLK not found
              wf_iter = p_wf->iterator();
              while ( (wf_iter.isValid()) && (!clk_found) )  {
                if ( (*wf_iter).getType() == STIL::WaveformItem)  {
                  p_wfitem = (STILWaveformItem*)(&(*wf_iter));

                  //! Get the WaveformItem's WFC list
                  wfcs = p_wfitem->getWFCList().getValue();
                  //! For each WFC on the list
                  for (i = 0; ((i < wfcs.size()) && (!clk_found)); ++i)  {
                    //! Set the wfcs objects value= wfcs[i],
                    wfcsItem.init();
                    wfcs_i = wfcs.substr(i,1);
                    wfcsItem.setValue(wfcs_i);
                    //!  and the repeat count=size of SignalList
                    wfcsItem.setRepeatCount(p_sl->getCount());
                    //!  so that there are as many Waveforms as there are Signals
                    wfcs_obj.init();
                    wfcs_obj.addWFCSItem(wfcsItem);
                    //! Evaluate the WFC, to get a vector event list
                    p_vel = evalWFCS(wfcs_obj, *p_sl, true);

                    //! For each of the vector events on the vector event list
                    for (vel_num = 0; ( (vel_num < p_vel->getCount()) && (!clk_found) ); ++vel_num)  {
                      //! For each of the events of the vector event
                      event1 = Unknown;
                      event2 = Unknown;
                      event3 = Unknown;
                      //! If the events take the form Up/Down or Down/Up  (in some
                      //!  order) then the pin has a Waveform that defines a clock.
                      for (el_num = 1; el_num <= (*p_vel)[vel_num].getCount(); ++el_num)  {
                        event3 = event2;
                        event2 = event1;
                        event1 = ((*p_vel)[vel_num]).getEvent(el_num);
                        if  ((event1 == ForceUp) &&
                             (event2 == ForceDown) &&
                             (event3 == ForceUp))  {
                          clk_found = TRUE;
                          pos_clk = FALSE;
                        }
                        else if  ((event1 == ForceDown) &&
                             (event2 == ForceUp) &&
                             (event3 == ForceDown))  {
                          clk_found = TRUE;
                          pos_clk = TRUE;
                        }
                      }
                    }
                  }

                  //! If a clock has been found:
                  if (clk_found)  {

                    //! Take each ID of each signal on the SignalList, and set the
                    //!  ID'th element of the clocks array to the CLK type (GENERIC)
                    for (sl_num = 0; sl_num < p_sl->getCount(); ++sl_num)  {
                      if (pos_clk)  {
                        m_clocksArray[ (*p_sl)[sl_num].getID() ] |= GENERIC_CLK;
                        m_clocksArray[ (*p_sl)[sl_num].getID() ] |= POSITIVE_CLK;
                      } else {
                        m_clocksArray[ (*p_sl)[sl_num].getID() ] |= GENERIC_CLK;
                        m_clocksArray[ (*p_sl)[sl_num].getID() ] |= NEGATIVE_CLK;
                      }
                    }
                  }

                } // end if type == waveformitem
                wf_iter++;
              } // end while waveform_iter is valid

            } // end while waveforms iter type== waveform

            wfs_iter++;
          } // end while waveforms iter is valid

        } // end if wft_iter type==Waveforms

        wft_iter++;
      } // end while wft_iter isvalid

    } // end if tim_iter type==WaveformTable

    tim_iter++;
  } // end while tim_iter is valid

  //Print out the clocks:
  MSG(SEV_I,("Clocks:"));
  for (i = 0; i < m_wfArraySize; ++i)  {
    if (isClock(i)) {
      if (getClockActiveState(i)) { MSG(NOID,("       %d(-)", i)); }
      else { MSG(NOID,("       %d(+)", i)); }
    }
  }
  MSG(NOID,(""));
  MSG(NOID,(""));

  //! Reset the current waveformtable name (in case one is not loaded in the
  //!  Pattern block, an error will be issued)
  m_currWFTName = "";

}

//--------------------------------------------------------------------------
//!
//!\brief   Determine which Signals (by Signal ID) are scan clocks
//!
//!\param
//!
//!\return  void
//!
//--------------------------------------------------------------------------
void STILEvalEngine::findScanClocks() {

  TRACEID("STILEvalEngine::findScanClocks",SEV_4);

  //! NOTE: I dont handle the case where a procedure/macro calls another
  //!  procedure/macro. Eventually this could(should?) be done, but it should
  //!  get picked up in the initial shift block (I would think)

  //!* NOTE:
  //! This function searches through the loaded Procedures/Macros for shift
  //!  blocks, and finds  pins assigned a clock pulse in a vector statement.
  //!  This differs from the findClocks  function, which
  //!  goes through the Waveforms in the currently defined
  //!  WaveformTable and sets any Signal that has a clock waveform defined for
  //!  it as a GENERIC_CLK.
  //! Here the pin has a clock Waveform that IS ACTUALLY be used, in findClocks
  //!  the clock Waveform MAY used, but is not necessarily.


  //STILEntityTable::Iterator st_iter = m_proSymTab.iterator();
  //STILEntityTable::Iterator st_end  = m_proSymTab.end();
  const STILEntity* st_iter; // = m_proSymTab[0];

  const STILProcedure*            p_proc;
  STILProcedure::ConstIterator   proc_iter;

  STILShift::Iterator       shift_iter;

  STILVector::Iterator      vec_iter;
  STILVectorItem*           p_vi;

  const STILSignalList*           p_sl;
  const STILVectorEventList*      p_vel;

  vector<sstring> wft_list;
  STILTiming::Iterator            tim_iter;

  BOOLEAN clk_fnd;

  LONG i, c, v, pos;

  STILEvent event1 = Unknown,
            event2 = Unknown,
            event3 = Unknown;

  m_findScanClkFlag = TRUE;

  //! Back up the clocks array, so it may be overwritten and restored,
  //!  and setup a new clocks array for scan clocks
  LONG* scan_clks_array = new LONG[m_wfArraySize];
  for (i = 0; i <m_wfArraySize; ++i)  {
    scan_clks_array[i] = NOT_A_CLOCK;
  }

  //! Get a timing block iterator, to iterate over the currently loaded Timing block
  tim_iter = m_pTiming->iterator();

  //! Get the names of all of the WaveformTable blocks in the Timing block
  while(tim_iter.isValid())  {
    if ( (*tim_iter).getType() == STIL::WaveformTable)  {
      wft_list.push_back ( (*tim_iter).getName());
    }
    tim_iter++;
  }

  //! Iterate through the symbol table of loaded Procedures
  //while (st_iter != st_end)  {
  for (LONG st_iter_idx = 0; st_iter_idx < m_proSymTab.size(); ++st_iter_idx)
  {

    st_iter = m_proSymTab[st_iter_idx];

    //! Get the pointer to a loaded Procedure block
    p_proc = (const STILProcedure*)st_iter;

    //! Get an iterator for the Procedure block
    proc_iter = p_proc->constIterator();
    while (proc_iter.isValid())  {
      //! Look for a shift block
      if ( (*proc_iter).getType() == STIL::Shift)  {
        //MSG(SEV_I,("Shift block found in procedure %s", (*st_iter).first.c_str() ));
        //! Get an iterator for the shift block
        shift_iter = ((STILShift*)(&(*proc_iter)))->iterator();
        while (shift_iter.isValid())  {
          //! There is one important type that we need to worry about here:
          //! 1) Vector statements- must interpret the vector statements
          //!    to see if a clock pulse is used anywhere.
          //! (A procedure/macro call could also be used, but i dont think
          //!  its necessary to handle this for now)
          //! Look for 1)a Vector
          if ( (*shift_iter).getType() == STIL::Vector )  {
            //! Iterate through the vector to get the vector items
            vec_iter = ((STILVector*)(&(*shift_iter)))->iterator();
            while (vec_iter.isValid())  {
              if ( (*vec_iter).getType() == STIL::VectorItem)  {
                //! Get a ptr to the vector item
                p_vi = (STILVectorItem*)(&(*vec_iter));
                //! Evaluate the SigRefExpr of the vector item to get a
                //!  SignalList (p_sl)
                p_sl = evalSigRefExpr(*(p_vi->getSigRefExpr()));
                clk_fnd = FALSE;
                //! See if any clks exist on the current signal list
                for (i = 0; i < m_wfArraySize; ++i)  {
                  clk_fnd = (m_clocksArray[i] || clk_fnd);
                }
                //! Load each of the WaveformTable's and see if a clock exists
                pos = 0;
                while (clk_fnd && (pos < wft_list.size() ))  {
                  //! Load a WaveformTable for evalWFCS
                  loadWaveformTable(wft_list[pos]);
                  //! Evaluate the vector expression ( using the currently
                  //!  loaded WaveformTable), sending in the vector item's
                  //!  WFCS and the SignalList(p_sl) to get a vector event list
                  p_vel = evalWFCS(*(p_vi->getWFCS()), (*p_sl), true );
                  //! For each of the Signals on the SignalList
                  for (c=0; c < p_sl->getCount(); ++c)  {
                    //! If the Signal@ID was determined to be a clock
                    //! (by previous call to LoadWaveformTable and getClocks)
                    //! and it hasnt been determined to be a scan clk,
                    //! then check its events to see if this waveform is a
                    //! clock pulse.
                    if ( (m_clocksArray[ (*p_sl)[c].getID() ]) &&
                         (!scan_clks_array[ (*p_sl)[c].getID()]) )  {
                      event1 = Unknown;
                      event2 = Unknown;
                      event3 = Unknown;
                      //! For all of the events,
                      for (v=1; v <= (*p_vel)[c].getCount(); ++v)  {
                        event3 = event2;
                        event2 = event1;
                        event1 = (*p_vel)[c].getEvent(v);
                        //! If we see an Up/Down or a Down/Up,
                        if  ((event1 == ForceUp) &&
                             (event2 == ForceDown) &&
                             (event3 == ForceUp))  {
                          scan_clks_array[ (*p_sl)[c].getID()] |= SCAN_CLOCK;
                          scan_clks_array[ (*p_sl)[c].getID()] |= NEGATIVE_CLK;
                          clk_fnd = FALSE;
                        }
                        else if  ((event1 == ForceDown) &&
                             (event2 == ForceUp) &&
                             (event3 == ForceDown))  {
                          scan_clks_array[ (*p_sl)[c].getID()] |= SCAN_CLOCK;
                          scan_clks_array[ (*p_sl)[c].getID()] |= POSITIVE_CLK;
                          clk_fnd = FALSE;
                        }
                      } // end for all events
                    } // end if m_clocksArray[ID]
                  } // end for each SignalList signal
                  ++pos;
                } // end while clk not found and there are wft's left.

              } // end if vector type==vectoritem

              vec_iter++;
            } // end while vector iter is valid

          } // end else if shift iter type==Vector

          shift_iter++;
        } // end while shift iter is valid

      } // end proc iter type == Shift

      proc_iter++;
    } // end while proc iter is valid

  }


  //! Now iterate through the macros-
  const STILMacroDef*            p_mac;
  STILMacroDef::ConstIterator   mac_iter;

  //st_iter = m_macSymTab.iterator();
  //st_end  = m_macSymTab.end();

  //! Iterate through the symbol table of loaded Macros
  //while (st_iter != st_end)  {
  for (LONG st_iter_idx = 0; st_iter_idx < m_macSymTab.size(); ++st_iter_idx)
  {

    st_iter = m_macSymTab[st_iter_idx];

    //! Get the pointer to a loaded Procedure block
    p_mac = (const STILMacroDef*)st_iter;

    //! Get an iterator for the Macro block
    mac_iter = p_mac->constIterator();
    while (mac_iter.isValid())  {
      //! Look for a shift block
      if ( (*mac_iter).getType() == STIL::Shift)  {
        //MSG(SEV_I,("Shift block found in procedure %s", (*st_iter).first.c_str() ));
        //! Get an iterator for the shift block
        shift_iter = ((STILShift*)(&(*mac_iter)))->iterator();
        while (shift_iter.isValid())  {
          //! There is one important type that we need to worry about here:
          //! 1) Vector statements- must interpret the vector statements
          //!    to see if a clock pulse is used anywhere.
          //! 2)A procedure/macro call could also be used, but i dont think
          //!  its necessary to handle this for now
          //! Look for 1)Vectors
          if ( (*shift_iter).getType() == STIL::Vector )  {
            //! Iterate through the vector to get the vector items
            vec_iter = ((STILVector*)(&(*shift_iter)))->iterator();
            while (vec_iter.isValid())  {
              if ( (*vec_iter).getType() == STIL::VectorItem)  {
                //! Get a ptr to the vector item
                p_vi = (STILVectorItem*)(&(*vec_iter));
                //! Evaluate the SigRefExpr of the vector item to get a
                //!  SignalList (p_sl)
                p_sl = evalSigRefExpr(*(p_vi->getSigRefExpr()));

                //((STILSignalList*)(p_sl))->print();
                //MSG(SEV_I,("VectorItem for above SignalList: %s",p_vi->getWFCS()->getValue().c_str() ));
                //MSG(SEV_I,("VectorItem for above SignalList: %s",p_vi->getWFCS()->expand().c_str() ));

                clk_fnd = FALSE;
                //! See if any clks exist on the current signal list
                for (i = 0; i < m_wfArraySize; ++i)  {
                  clk_fnd = (m_clocksArray[i] || clk_fnd);
                }
                //! Load each of the WaveformTable's and see if a clock exists
                pos = 0;
                while (clk_fnd && (pos < wft_list.size() ))  {
                  //! Load a WaveformTable for evalWFCS
                  loadWaveformTable(wft_list[pos]);
                  //! Evaluate the vector expression ( using the currently
                  //!  loaded WaveformTable), sending in the vector item's
                  //!  WFCS and the SignalList(p_sl) to get a vector event list
                  p_vel = evalWFCS(*(p_vi->getWFCS()), (*p_sl), true );
                  //! For each of the Signals on the SignalList
                  for (c=0; c < p_sl->getCount(); ++c)  {
                    //! If the Signal@ID was determined to be a clock
                    //! (by previous call to LoadWaveformTable and getClocks)
                    //! and it hasnt been determined to be a scan clk,
                    //! then check its events to see if this waveform is a
                    //! clock pulse.
                    if ( (m_clocksArray[ (*p_sl)[c].getID() ]) &&
                         (!scan_clks_array[ (*p_sl)[c].getID()]) )  {
                      event1 = Unknown;
                      event2 = Unknown;
                      event3 = Unknown;
                      //! For all of the events,
                      for (v=1; v <= (*p_vel)[c].getCount(); ++v)  {
                        event3 = event2;
                        event2 = event1;
                        event1 = (*p_vel)[c].getEvent(v);
                        //! If we see an Up/Down or a Down/Up,
                        if  ((event1 == ForceUp) &&
                             (event2 == ForceDown) &&
                             (event3 == ForceUp))  {
                          scan_clks_array[ (*p_sl)[c].getID()] |= SCAN_CLOCK;
                          scan_clks_array[ (*p_sl)[c].getID()] |= NEGATIVE_CLK;
                          clk_fnd = FALSE;
                        }
                        else if  ((event1 == ForceDown) &&
                             (event2 == ForceUp) &&
                             (event3 == ForceDown))  {
                          scan_clks_array[ (*p_sl)[c].getID()] |= SCAN_CLOCK;
                          scan_clks_array[ (*p_sl)[c].getID()] |= POSITIVE_CLK;
                          clk_fnd = FALSE;
                        }
                      } // end for all events
                    } // end if m_clocksArray[ID]
                  } // end for each SignalList signal
                  ++pos;
                } // end while clk not found and there are wft's left.

              } // end if vector type==vectoritem

              vec_iter++;
            } // end while vector iter is valid

          } // end else if shift iter type==Vector

          shift_iter++;
        } // end while shift iter is valid

      } // end proc iter type == Shift

      mac_iter++;
    } // end while proc iter is valid

  }

  //! Set the new clocks array values
  for (i = 0; i <m_wfArraySize; ++i)  {
//    if ( (scan_clks_array[i]) && (!m_clocksArray[i]) ) m_clocksArray[i] = scan_clks_array[i];
    if (scan_clks_array[i]) m_clocksArray[i] = scan_clks_array[i];
  }

  delete[] scan_clks_array;

  //Print out the clocks:
  MSG(SEV_I,("Clocks:"));
  for (i = 0; i < m_wfArraySize; ++i)  {
    if (isScanClock(i)) {
      if (getClockActiveState(i)) { MSG(NOID,("       %d(-)", i)); }
      else { MSG(NOID,("       %d(+)", i)); }
    }
  }
  MSG(NOID,(""));
  MSG(NOID,(""));

  m_findScanClkFlag = FALSE;

  //! Reset the current waveformtable name (in case one is not loaded in the
  //!  Pattern block, an error will be issued)
  m_currWFTName = "";
}

//--------------------------------------------------------------------------
//!
//!\brief   Whether or not a clock pulse state exists on a particular
//!              signal index (held over from a previous vector)
//!
//!\param   idx The ID of the Signal
//!
//!\return  BOOLEAN - TRUE is pulse exists on that signal
//!
//--------------------------------------------------------------------------
BOOLEAN STILEvalEngine::hasPulse(LONG idx)  {

  TRACEID("STILEvalEngine::hasPulse",SEV_4);

  //! If its not a clock, it wont be pulsing.
  if (!isClock(idx)) return FALSE;

  STILWFCSItem   wfcsItem;
  STILWFCS        wfcs_obj;
  const STILSignalList* p_sl;
  STILSigRefExpr  sre;
  const STILVectorEventList* p_vel;
  LONG event_count;
  LONG event_num;
  STILEvent                 single_event;
  STILEvent                 event[3];
  SHORT                     curr_event;

  //! Set up a WFC based on the current buffered state for this pin
  wfcsItem.setValue(m_currWFCBuffer.substr(idx,1) );
  wfcs_obj.addWFCSItem(wfcsItem);
  sre.addId(m_signalNameList[idx]);

  //! Create a SignalList with this pin, and get a vector event list for this pin
  p_sl = evalSigRefExpr(sre);
  p_vel = evalWFCS(wfcs_obj, *p_sl);

  //! Get the number of events on this pin
  event_count = (*p_vel)[0].getCount(); // p_vel should only have 1 event, for the 1 clock signal

  event[0] = UndefinedEvent;
  event[1] = UndefinedEvent;
  event[2] = UndefinedEvent;
  curr_event = 0;

  //! For the number of events in the eventlist
  for (event_num=1; event_num<event_count+1; event_num++) {

    //! Get the next event for this signal
    single_event = (*p_vel)[0].getEvent(event_num);
    switch (single_event) {
               case ForceDown     :
               case ForceUp       : event[curr_event] = single_event;
                                    ++curr_event;
                                    break;
    } // end switch
  } // end for all events

  //! If we see an up/down/up or down/up/down sequence, its a clock
  if ( ((event[0] == ForceUp) && (event[1] == ForceDown) && (event[2] == ForceUp)) ||
       ((event[0] == ForceDown) && (event[1] == ForceUp) && (event[2] == ForceDown)) )
  {
    //MSG(SEV_I,("signal idx=%d is pulsing.", idx));
    return TRUE;
  }
  //! Otherwise, its not a clock
  else {
    //MSG(SEV_I,("signal idx=%d is NOT pulsing.", idx));
    return FALSE;
  }

}

//--------------------------------------------------------------------------
//!
//!\brief   Return the type of clock @ Signal ID=idx
//!
//!\param   idx The ID of the Signal
//!
//!\return  (LONG) The clock type
//!
//------------------------------------------------------------------------
LONG STILEvalEngine::clockType(LONG idx)  {

  TRACEID("STILEvalEngine::clockType",SEV_4);

#ifdef STIL_DEBUG
  //! If out of range, or no waveform table loaded then return FALSE
  if (idx >= m_wfArraySize)  {
    MSG(SEV_S,("Out of range. Desired element[%d], acceptable range[0..%d] (findClocks/findScanClocks not called?)", idx, m_wfArraySize));
    return NOT_A_CLOCK;
  }
  else {
    return m_clocksArray[idx];
  }
#else
  return m_clocksArray[idx];
#endif

}

