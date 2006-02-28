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
 *     Revision 1.2  2006/02/28 21:05:00  joel1234567
 *     Fixed problem evaluating signals arrays arranged in decreasing order
 *
 *     Revision 1.1.1.1  2006/01/10 18:53:41  joel1234567
 *     Initial checkin
 *
 *
 *****************************************************************************/

#include "stilwaveformeval.h"
#include "stilwaveform.h"
#include "stileventlist.h"
#include "stilvectorevent.h"

#include "stilcomstr.h"


//--------------------------------------------------------------------------
//!
//!\brief  Default constructor
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILWaveformEval::STILWaveformEval()
: m_VEMArraySize(0),
  m_VEMArray(NULL)
{
  TRACEID("STILWaveformEval::STILWaveformEval",SEV_4);
}

//--------------------------------------------------------------------------
//!
//!\brief  Construct a STILWaveformEval using an array of Waveforms
//!                 (indexed by SignalID) and an array size (==# of signals)
//!
//!\param  size        # of signals
//!\param  wf_array    Array (#elements=size) of Waveform's
//!                    Each element corresponds to all defined Waveform's for
//!                      a corresponding Signal ID (for a given WFT)
//!
//!\return
//!
//--------------------------------------------------------------------------
STILWaveformEval::STILWaveformEval(const LONG size, const STILWaveform* wf_array)
:  m_VEMArraySize(size)
{

  TRACEID("STILWaveformEval::STILWaveformEval(LONG, STILWaveform*)",SEV_4);

  //! Create a new array of vector events
  m_VEMArray = new STIL_VEM[size];

  // STILBlock iterators:
  STILWaveform::ConstIterator wf_iter;
  STILWaveformItem::ConstIterator wfi_iter;

  //! STILBlock ptrs:
  const STILWaveform* p_wf;
  STILWaveformItem* p_wfi;

  const STILEventList* p_el;
  STILVectorEvent ve;

  LONG i, wfc_idx;
  sstring wfc_list;
  char wfc;

  //! For every Signals defined Waveforms:
  for (i = 0; i < m_VEMArraySize; ++i)  {
    //! Get a list of defined waveform's
    p_wf = &(wf_array[i]);
    wf_iter = p_wf->constIterator();

    //! Iterate through the Waveform for that Signal
    while (wf_iter.isValid())  {
      if ((*wf_iter).getType() == STILEntity::WaveformItem) {

        p_wfi =  (STILWaveformItem*)(&(*wf_iter));
        wfc_list = p_wfi->getWFCList().getValue();

        for (wfc_idx = 0; wfc_idx < wfc_list.size(); ++wfc_idx)  {
        //! Iterate through all of the WaveformEvents for that Waveform
          wfc = (wfc_list.substr(wfc_idx,1))[0]; // taking 0th element turns the 1 char sstring into a char
          ve.init();
          wfi_iter = p_wfi->constIterator();
          while (wfi_iter.isValid())  {
            if ((*wfi_iter).getType() == STILEntity::WaveformEvent)  {
              p_el = ((STILWaveformEvent*)(&(*wfi_iter)))->getEventList();

              //! If only one event is defined for a list of WFC's, use that event
              if ( (wfc_idx > 0) && (p_el->getCount() == 1) ) {
                ve.addEvent((*p_el)[0]);
              }
              //! Otherwise use the corresponding event to match the position of
              //!  the WFC with the position of the event.
              //! For example: if we have defined Waveform (and it is loaded into the environment)
              //!  sigs { 01 { '5ns' P; '15ns' D/U; '35ns' D; '50ns' Z; } }
              //! and a vector statement
              //! V { sigs=1; }, the VectorEvent should contain the events:
              //!       P/U/D/Z
              //! If we have a vector statement
              //! V { sigs=0; }, the VectorEvent should contain the events:
              //!       P/D/D/Z
              else {
                ve.addEvent((*p_el)[wfc_idx]);
              }
              ve.addTime( *(((STILWaveformEvent*)(&(*wfi_iter)))->getTimeExpr()) );

            } // end type=WaveformEvent

            wfi_iter++;
          } // end while wfi_iter is valid
          ve.setWFC(wfc); // Save the original WFC
          (m_VEMArray[i])[wfc] = ve;
        }
        wf_iter++;
      }
    }
 }

 //print();

}

//--------------------------------------------------------------------------
//!
//!\brief  Copy constructor
//!
//!\param  wfe  The waveformeval to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILWaveformEval::STILWaveformEval(const STILWaveformEval& wfe)  {
  (*this) = wfe;
}

//--------------------------------------------------------------------------
//!
//!\brief  Destructor
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILWaveformEval::~STILWaveformEval() {

  delete[] m_VEMArray;

}

//--------------------------------------------------------------------------
//!
//!\brief  The assignment operator
//!
//!\param  wfe The source object to copy from
//!
//!\return  (STILWaveformEval&)
//!
//--------------------------------------------------------------------------
STILWaveformEval & STILWaveformEval::operator=(const STILWaveformEval& wfe)
{

  m_VEMArraySize = wfe.m_VEMArraySize;

  STIL_VEM* new_m_VEMArray = new STIL_VEM[m_VEMArraySize];
  for (LONG i = 0; i < m_VEMArraySize; ++i)  {
    new_m_VEMArray[i] = wfe.m_VEMArray[i];
  }
  m_VEMArray = new_m_VEMArray;

  return *this;
}

//--------------------------------------------------------------------------
//!
//!\brief  Return a VectorEvent for a given SignalID and wfc
//!
//!\param  id     The Signal ID
//!\param  wfc    The WFC to get a VectorEvent for
//!\param  audit  Whether or not to perform audits (performance related)
//!
//!\return  (const STILVectorEvent &)
//!
//--------------------------------------------------------------------------
const STILVectorEvent& STILWaveformEval::getVectorEvent(const LONG id, const char wfc, bool audit) {

  TRACEID("STILWaveformEval::getVectorEvent",SEV_4);

  VEMIterator  vem_iter;
  const static STILVectorEvent empty_ve;

  //! Get the VectorEvent from the vector event map
  vem_iter = m_VEMArray[id].find(wfc);
  if (vem_iter == m_VEMArray[id].end()) {
    if (audit)  {
      MSG(SEV_E,("WFC \"%c\" is not defined in the current WaveformTable for SignalID=%d", wfc, id));
      // debug...
      //MSG(NOID, ("  Valid WFCS:"));
      //for (vem_iter = m_VEMArray[id].begin(); vem_iter != m_VEMArray[id].end(); ++vem_iter) {
      //  MSG(NOID,("    %c", (*vem_iter).first));
      //}
      // ...end debug
    }
    return empty_ve;
  }

  return ((*vem_iter).second);
}

//--------------------------------------------------------------------------
//!
//!\brief  Print out the object (for debugging)
//!
//!\param
//!
//!\return  (void)
//!
//------------------------------------------------------------------------
void STILWaveformEval::print()  {


  TRACEID("STILWaveformEval::print",SEV_4);

 //! Test it out:
 VEMIterator vem_iter;
 for (LONG i = 0; i < m_VEMArraySize; ++i)  {
   MSG(NOID,(""));
   MSG(NOID,("SignalID=[%d]",i));
   for(vem_iter = m_VEMArray[i].begin(); vem_iter != m_VEMArray[i].end(); ++vem_iter)
   {
     MSG(NOID,("  WFC=%c:", (*vem_iter).first));
     MSG(NOID,("    Vector events->"));
     ((*vem_iter).second).print();
   }
 }
 MSG(NOID,(""));

}
