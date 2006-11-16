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
 *     $Log: stilscanmatrix.cpp,v $
 *     Revision 1.1.1.1  2006/01/10 18:53:40  joel1234567
 *     Initial checkin
 *
 *
 *****************************************************************************/

#include <string>
#include <vector>

#include "stilscanmatrix.h"        // STIL Scan String Matrix interface

#include "stilcomstr.h"

using namespace std;


//-----------------------------------------------------------------------------
//!
//!\brief    Default constructor
//!
//!\param
//!
//!\return
//!
//-----------------------------------------------------------------------------
STILScanMatrix::STILScanMatrix()
:            m_maxScanLength(-1),
             m_ssVector()
{
  TRACEID("STILScanMatrix::STILScanMatrix(default)",SEV_4);
}

//-----------------------------------------------------------------------------
//!
//!\brief  Construct a STILScanMatrix object from another ScanMatrix obj
//!
//!\param  sm ScanMatrix source to construct from
//!
//!\return
//!
//-----------------------------------------------------------------------------
STILScanMatrix::STILScanMatrix(const STILScanMatrix & sm)
:            m_maxScanLength(sm.m_maxScanLength),
             m_ssVector(sm.m_ssVector)
{
  TRACEID("STILScanMatrix::STILScanMatrix(copy ctor)",SEV_4);
}

//-----------------------------------------------------------------------------
//!
//!\brief  Destructor
//!
//!\param
//!
//!\return
//!
//-----------------------------------------------------------------------------
STILScanMatrix::~STILScanMatrix() {

  TRACEID("STILScanMatrix::~STILScanMatrix",SEV_4);

  LONG i;

  //! Loop through the vector of scan sstrings and delete any non-NULL entries
  for (i = 0; i < m_ssVector.size(); i++) {
    if (m_ssVector[i] != NULL) {
      delete m_ssVector[i];
    }
  } // end for loop


}

//-----------------------------------------------------------------------------
//!
//!\brief  Equals operator
//!
//!\param  arg (STILScanMatrix&)
//!
//!\return  (STILScanMatrix&)
//!
//-----------------------------------------------------------------------------
STILScanMatrix & STILScanMatrix::operator=(const STILScanMatrix & arg) {

  TRACEID("STILScanMatrix::operator=",SEV_4);

  LONG i;

  m_maxScanLength = arg.m_maxScanLength;
  m_ssVector = arg.m_ssVector;

  //! Do a "deep" copy of all scan sstrings
  for (i = 0; i < m_ssVector.size(); i++) {
    if (m_ssVector[i] != NULL) {
      m_ssVector[i] = new STILScanString(*m_ssVector[i]);
    }
  } // end for loop

  return *this;
}

//-----------------------------------------------------------------------------
//!
//!\brief  Index operator (returns scan string for specified signal ID)
//!
//!\param  id  STIL signal ID of interest
//!
//!\return  (STILScanString &) - Reference to the underlying scan
//!
//-----------------------------------------------------------------------------
STILScanString & STILScanMatrix::operator[](LONG id) {

  TRACEID("STILScanMatrix::operator[]",SEV_4);

  //! Ensure ID is in proper range
  if (   m_ssVector.size() == 0
      || !INRANGE(id,0, m_ssVector.size()-1) )  {
    //! If so return terminal error
    MSG(SEV_T,("Operator[] out of range (idx value: [%d]).", id));
  }

  //! Ensure that the specified scan sstring is active
  if (   m_ssVector[id] == NULL
      || (m_ssVector[id]->getScanType() == ScanDisabled) )  {
    //! If so return terminal error
    MSG(SEV_T,("Requested scan sstring for pin %d is not active.", id));
  }

  //! About to give away the keys to the shop so max length could change
  //! Set it to -1 ensure that we recalculate it the next time it is asked for
  m_maxScanLength = -1;

  //! Return the reference to the requested scan
  return *(m_ssVector[id]);
}

//--------------------------------------------------------------------------
//!
//!\brief   Initialize this STILScanMatrix object
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
void STILScanMatrix::init()  {

  TRACEID("STILScanMatrix::init",SEV_4);

  LONG i;

  //! Init the max length to -1
  m_maxScanLength = -1;

  //! Loop through the vector of scan sstrings and delete any non-NULL entries
  for (i = 0; i < m_ssVector.size(); i++) {
    if (m_ssVector[i] != NULL) {
      delete m_ssVector[i];
    }
  } // end for loop

  m_ssVector.clear();

}

//--------------------------------------------------------------------------
//!
//!\brief   Normalize this scan matrix to the maximum chain length
//!             pre-pad scanin's and post-pad scanout's
//!
//!\param
//!
//!\return  LONG  The shift length
//!
//! NOTE: This data substitution scheme was pulled from the description in
//!       1450.0, Section 24.5 - outlined in Table 14.
//--------------------------------------------------------------------------
LONG STILScanMatrix::normalize()  {

  TRACEID("STILScanMatrix::normalize",SEV_4);

  LONG   i,j;


  const char       PAD_CHAR('.');

  //! get max scan length (force recalculation by setting to -1)
  m_maxScanLength = -1;
  getMaxScanLength(); // need to always call getmaxlen here, even if lhs is not set

  LONG maxPreShiftVecs = 0;
  LONG maxPostShiftVecs = 0;
  LONG scanLen = 0;
  LONG maxShifts = 0;

  //! For each scan, find max number of vectors to be shifted
  for (i = 0; i < m_ssVector.size(); i++) {

    //! If this scan sstring is active
    if ( m_ssVector[i] != NULL &&
         (m_ssVector[i]->getScanType() == ScanIn ||
          m_ssVector[i]->getScanType() == ScanOut) )
    {
      // This formula comes from 1450.0, section 24.5
      maxShifts = MAX(maxShifts,
                      m_ssVector[i]->getCount() -
                       (m_ssVector[i]->getNumPreShiftVecs() + m_ssVector[i]->getNumPostShiftVecs()) );

    } // end if scan sstring is active
  } // end for loop


  //! For each scan, do some padding
  for (i = 0; i < m_ssVector.size(); i++) {

    //! If this scan sstring is active
    if ( m_ssVector[i] != NULL &&
         (m_ssVector[i]->getScanType() == ScanIn ||
          m_ssVector[i]->getScanType() == ScanOut) )
    {

      // This formula comes from 1450.0, section 24.5
      LONG numShiftPads = maxShifts -
                          ( m_ssVector[i]->getCount() -
                            (m_ssVector[i]->getNumPreShiftVecs() + m_ssVector[i]->getNumPostShiftVecs()) );

      if ( (m_ssVector[i]->getScanType() == ScanIn) && (numShiftPads > 0) ) {
        //! Pad front of scanins
        m_ssVector[i]->padFront(numShiftPads,
                                 PAD_CHAR);
      }
      else if ( (m_ssVector[i]->getScanType() == ScanOut) && (numShiftPads > 0) ) {
        //! Pad back of scanins
        m_ssVector[i]->padBack(numShiftPads,
                                 PAD_CHAR);
      } // end scanout padding

    } // end if scan sstring is active

  } // end for each scan

  return maxShifts;
}

//--------------------------------------------------------------------------
//!
//!\brief   Flatten this scan matrix so that it only contains 'unique' states
//!
//!\param
//!
//!\return  void
//!
//! In the case of validation, we dont need to evaluate the same WFC data
//!  over and over again, so flatten the scan chain to a chain of only the
//!  unique WFC states (plus the pre-shift & post-shift WFC data)
//!
//--------------------------------------------------------------------------
LONG STILScanMatrix::flatten()  {

  TRACEID("STILScanMatrix::flatten",SEV_4);

  // Process:
  // 1. create string of unique wfc's per pin
  // 2. pad those strings out to the longest unique string
  // 3. pre-shift state copy
  // 4. copy strings of unique wfc's
  // 5. post-shift state copy
  // 6. copy over new scan string, delete old string

  vector<string> uniqueShiftWFCS;  // an array of strings containing unique shift WFC's per signal
  uniqueShiftWFCS.resize(m_ssVector.size(), "");

  // step1
  char wfcsUsed[256];   // "mask" of unique WFC's that are shifted for the current signal
  LONG maxShiftLen = 0; // maximum shift vector length (after flattening) (== the # of unique shifted states)

  // For all signals
  for (LONG i = 0; i < m_ssVector.size(); i++) {

    //! If this scan sstring is active
    if ( m_ssVector[i] != NULL &&
         (m_ssVector[i]->getScanType() == ScanIn ||
          m_ssVector[i]->getScanType() == ScanOut) )
    {
      // Reset the mask of unique states for this signal
      memset(wfcsUsed, 0, 256);

      LONG shiftStartIdx = m_ssVector[i]->getNumPreShiftVecs();
      LONG shiftEndIdx = m_ssVector[i]->getCount() - m_ssVector[i]->getNumPostShiftVecs();
      // For all of the shifted vector states, find the unique values
      for (LONG j = shiftStartIdx; j < shiftEndIdx; ++j) {
        char nextWFC = (*m_ssVector[i])[j];
        if ((nextWFC != '.') && (wfcsUsed[nextWFC] == 0)) {
          uniqueShiftWFCS[i] += nextWFC;  // save this unique value
          wfcsUsed[nextWFC] = 1;          // update the mask of unique values
        }
      }

      maxShiftLen = MAX(maxShiftLen, uniqueShiftWFCS[i].size()); // update the new max shift len to be the # of unique states
    }
  }

  // step2
  for (LONG i = 0; i < m_ssVector.size(); i++) {

    //! If this scan sstring is active
    if ( m_ssVector[i] != NULL &&
         (m_ssVector[i]->getScanType() == ScanIn ||
          m_ssVector[i]->getScanType() == ScanOut) )
    {
      // If the flattened string of unique values is a little short (because it
      //  didnt have as many unique WFC's as another signal) pad it out so
      //  that the shift data is normalized
      uniqueShiftWFCS[i].resize(maxShiftLen, uniqueShiftWFCS[i][0]); // pad with first char on the list
    }
  }



  for (LONG i = 0; i < m_ssVector.size(); i++) {

    //! If this scan sstring is active
    if ( m_ssVector[i] != NULL &&
         (m_ssVector[i]->getScanType() == ScanIn ||
          m_ssVector[i]->getScanType() == ScanOut) )
    {

      STILScanString * pFlatScanString = new STILScanString;

      //! Initialize this new scanstring & set attributes
      pFlatScanString->init();
      pFlatScanString->setNumPreShiftVecs(m_ssVector[i]->getNumPreShiftVecs());
      pFlatScanString->setNumPostShiftVecs(m_ssVector[i]->getNumPostShiftVecs());
      pFlatScanString->setScanType(m_ssVector[i]->getScanType());

      LONG shiftStartIdx = m_ssVector[i]->getNumPreShiftVecs();
      LONG shiftEndIdx = m_ssVector[i]->getCount() - m_ssVector[i]->getNumPostShiftVecs();

      // step3: Copy all of the pre-shift data
      for (LONG j = 0; j < shiftStartIdx; ++j) {
        pFlatScanString->addWFC((*m_ssVector[i])[j]);
      }

      // step4: Copy only the unique scan data
      for (LONG j = 0; j < maxShiftLen; ++j) {
        pFlatScanString->addWFC(uniqueShiftWFCS[i][j]);
      }

      // step5: Copy all of the post-shift data
      for (LONG j = shiftEndIdx; j < m_ssVector[i]->getCount(); ++j) {
        pFlatScanString->addWFC((*m_ssVector[i])[j]);
      }

      // step6: copy over new scan string, delete old string
      delete m_ssVector[i];
      m_ssVector[i] = pFlatScanString;

    }

  }

  // Return the new 'flattened' shift length
  return maxShiftLen;

}

//--------------------------------------------------------------------------
//!
//!\brief   Print this STILScanMatrix object
//!
//!\param
//!
//!\return  void
//!
//--------------------------------------------------------------------------
void STILScanMatrix::print() {

  TRACEID("STILScanMatrix::print",SEV_4);

  LONG   i,j;
  LONG   tot_scans(0);
  sstring tmp,tmp2;
  LONG   event_num;

  LONG maxPreShiftVecs = 0;
  LONG maxPostShiftVecs = 0;
  //! For each scan, find max pre & post shift vector count
  for (i = 0; i < m_ssVector.size(); i++) {

    //! If this scan sstring is active
    if ( m_ssVector[i] != NULL &&
         (m_ssVector[i]->getScanType() == ScanIn ||
          m_ssVector[i]->getScanType() == ScanOut) )
    {

      maxPreShiftVecs = MAX(maxPreShiftVecs, m_ssVector[i]->getNumPreShiftVecs());
      maxPostShiftVecs = MAX(maxPostShiftVecs, m_ssVector[i]->getNumPostShiftVecs());

    } // end if scan sstring is active
  } // end for loop

  MSG(SEV_I,("STIL Scan Matrix:   Total Scans: %d  Max Length: %d",
             tot_scans, getMaxScanLength()));
  //! For each scan
  for (i = 0; i < m_ssVector.size(); i++) {

    //! If this scan sstring is active
    if (   m_ssVector[i] != NULL
        && (   m_ssVector[i]->getScanType() == ScanIn
            || m_ssVector[i]->getScanType() == ScanOut
            || m_ssVector[i]->getScanType() == ScanDisabled)

       ) {


      switch(m_ssVector[i]->getScanType()) {
        case ScanIn:              tmp = "ScanIn  "; break;
        case ScanOut:             tmp = "ScanOut "; break;
        case ScanDisabled:        tmp = "Disabled"; break;
        default:                  tmp = "???     ";
      }

      tmp2 = "";
      LONG stateCnt = 0;

      //! For all pre-shift vectors, pad with '-' chars
      LONG prePads = maxPreShiftVecs - m_ssVector[i]->getNumPreShiftVecs();
      for (j=0; j< prePads; j++) {
        tmp2 += "-";

        ++stateCnt;
        if (stateCnt%10 == 0) { tmp2 += " "; } // output in blocks of 10 for readability
      }


      //! For all events in this scan
      for (j=0; j< m_ssVector[i]->getCount(); j++) {

        //! Append a char equivilant to an event
        tmp2 += (*m_ssVector[i])[j];

        //if (j%10 == 9) { tmp2 += " "; } // output in blocks of 10 for readability
        ++stateCnt;
        if (stateCnt%10 == 0) { tmp2 += " "; } // output in blocks of 10 for readability
      }

      //! For all pre-shift vectors, pad with '-' chars
      LONG postPads = maxPostShiftVecs - m_ssVector[i]->getNumPostShiftVecs();
      for (j=0; j< postPads; j++) {
        tmp2 += "-";

        ++stateCnt;
        if (stateCnt%10 == 0) { tmp2 += " "; } // output in blocks of 10 for readability
      }

      //! Output this scan sstring's data
      MSG(NOID ,("  ID: %04d  Type: %s  Len: %05d ->%s",i,
                tmp.c_str(),m_ssVector[i]->getCount(),tmp2.c_str()))
    }
  } // end for loop


}

//--------------------------------------------------------------------------
//!
//!\brief   Get the maximum scan length of all scan sstrings
//!
//!\param
//!
//!\return  void
//!
//! NOTE: This may be longer than the actual number of shifts that occur on the
//!       data. It returns the longest scan string length.
//!       It doesnt return the shift count, because there may be data in the scan
//!       matrix even if there is a shift count of 0 (due to pre & post-shift
//!       WFC's in the matrix). So, this function is mainly used to query
//!       whether or not there is data in the matrix.
//!       Maybe a rename would be useful (to be something like 'hasData()'),
//!      along with a 'getShiftCount()' func??
//!
//----------------------------------------------------------------------
LONG STILScanMatrix::getMaxScanLength()  {

  TRACEID("STILScanMatrix::getMaxScanLength()",SEV_4);

  LONG   i;

  //! If we need to recalculate it
  if (m_maxScanLength == -1) {
    //! For all potential scan sstrings
    for (i = 0; i < m_ssVector.size(); i++) {
      //! If this is an active scan
      if (   m_ssVector[i] != NULL
          && (   m_ssVector[i]->getScanType() == ScanIn
              || m_ssVector[i]->getScanType() == ScanOut)
         ) {
        //! Maximize the max scan length
        m_maxScanLength = MAX(m_maxScanLength,m_ssVector[i]->getCount());
      }
    }
  }

  //! Return the max scan length
  return m_maxScanLength;
}

//-----------------------------------------------------------------------------
//!
//!\brief  Init the specified scan sstring and set the type
//!
//!\param  id     STIL signal ID of interest
//!\param  st     Type of scan (ScanIn/ScanOut/UndefinedScanType)
//!
//!\return  void
//!
//-----------------------------------------------------------------------------
void STILScanMatrix::setScanStringType(LONG id,
                                       STILScanType st) {

  TRACEID("STILScanMatrix::setScanStringType",SEV_4);

  //! If the underlying scan sstring vector is too small for this pin idx
  if (   m_ssVector.size() == 0
      || !INRANGE(id,0, m_ssVector.size()-1) )  {
    //! Grow the vector to the new size to support this pin idx
    m_ssVector.resize(id + 1,NULL);
  }

  //! If the request is to set to "ScanIn" or "ScanOut"
  if (st == ScanIn || st == ScanOut) {

    //! if this pin's scan sstring is not yet allocated then allocate it
    if (m_ssVector[id] == NULL) {
      m_ssVector[id] = new STILScanString;
    }

    //! Initialize this scan
    m_ssVector[id]->init();

    //! Set this pin's scan sstring to be active and the requested type
    m_ssVector[id]->setScanType(st);

  } //end if

  //! Else if request is to set to "ScanDisabled"
  else if (st == ScanDisabled) {
    //! If this pin's scan sting is already allocated
    if (m_ssVector[id] != NULL) {
      //! Set this pin's scan sstring to inactive and "ScanDisabled"
      m_ssVector[id]->setScanType(st);
    }
    //! Else (do nothing seeing that unallocated implies "disabled"

  } // end else if
  //! Else terminal error
  else {
    MSG(SEV_T,("Invalid ScanType encountered."));
  }

  //! Force recalculation of max scan length
  m_maxScanLength = -1;

}


//-----------------------------------------------------------------------------
//!
//!\brief  Get the current scan event for this signal ID
//!
//!\param  id   STIL signal ID of interest
//!
//!\return  char
//!
//-----------------------------------------------------------------------------
char STILScanMatrix::getCurrentScanWFC(LONG id) const {

  TRACEID("STILScanMatrix::setCurrentScanWFC",SEV_4);

  static char wfc('\0');  // WFC initialized to zero (tells caller of problems)

  //! Ensure this is a valid ID which has scan data
  if (   m_ssVector.size() == 0
      || !INRANGE(id,0, m_ssVector.size()-1) )  {
    MSG(SEV_T,("Invalid signal ID: %d",id));
  }

  //! Ensure scan data is available for this signal id
  if (   m_ssVector[id] == NULL
      || m_ssVector[id]->getScanType() == ScanDisabled) {
    MSG(SEV_T,("No Scan Events available for signal ID %d",id));
  }

  //! Ensure we have not exausted all scan data for this signal
  if (m_ssVector[id]->getCurrentShiftPos() >= m_ssVector[id]->getCount()) {
    MSG(SEV_S,("Exausted all scan events (%d) for signal ID %d",
               m_ssVector[id]->getCount(),id));
    MSG(NOID ,("Available: %d  Current Pos: %d",
               m_ssVector[id]->getCount(), m_ssVector[id]->getCurrentShiftPos()));
  }
  else {
    wfc = (*m_ssVector[id])[m_ssVector[id]->getCurrentShiftPos()];
  }

  // message for debugging %d   WFC: '%c'[%02X]  for signal ID %d",
  // MSG(SEV_S,("ShiftPos: %d   WFC: '%c'[%02X]  for signal ID %d",
  //       m_ssVector[id]->getCurrentShiftPos(),wfc,(long)wfc,id));

  //! Return the reference to the vector event
  return wfc;

}

//-----------------------------------------------------------------------------
//!
//!\brief  Move to the next scan event for this signal ID
//!
//!\param  id   STIL signal ID of interest
//!
//!\return  void
//!
//-----------------------------------------------------------------------------
void STILScanMatrix::moveToNextScanEvent(LONG id) {

  TRACEID("STILScanMatrix::moveToNextScanEvent",SEV_4);

  //! Ensure this is a valid ID which has scan data
  if (   m_ssVector.size() == 0
      || !INRANGE(id,0, m_ssVector.size()-1) )  {
    MSG(SEV_T,("Invalid signal ID: %d",id));
  }

  //! Ensure scan data is available for this signal id
  if (   m_ssVector[id] == NULL
      || m_ssVector[id]->getScanType() == ScanDisabled) {
    MSG(SEV_T,("No Scan Events available for signal ID %d",id));
  }

  //! Move to the next shift position for this signal
  m_ssVector[id]->moveToNextShiftPos();

}
