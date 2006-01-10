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
 *     Revision 1.1  2006/01/10 18:53:40  joel1234567
 *     Initial revision
 *
 *
 *****************************************************************************/


#include "stilscanmatrix.h"        // STIL Scan String Matrix interface

#include "stilcomstr.h"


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

  LONG i;

  //! Loop through the vector of scan sstrings and delete any non-NULL entries
  for (i = 0; i < m_ssVector.size(); i++) {
    if (m_ssVector[i] != NULL) {
      delete m_ssVector[i];
    }
  } // end for loop


  TRACEID("STILScanMatrix::~STILScanMatrix",SEV_4);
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
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILScanMatrix::normalize()  {

  TRACEID("STILScanMatrix::normalize",SEV_4);

  LONG   i,j;


  const char       PAD_CHAR('.');

  //! get max scan length (force recalculation by setting to -1)
  m_maxScanLength = -1;
  getMaxScanLength();


  //! For each scan
  for (i = 0; i < m_ssVector.size(); i++) {

    //! If this scan sstring is active
    if (   m_ssVector[i] != NULL
        && (   m_ssVector[i]->getScanType() == ScanIn
            || m_ssVector[i]->getScanType() == ScanOut)

       ) {

      //! If padding is required for this scan
      if (m_maxScanLength > m_ssVector[i]->getCount()) {

        //! Pad the scan
        if (m_ssVector[i]->getScanType() == ScanIn) {
          m_ssVector[i]->padFront(m_maxScanLength - m_ssVector[i]->getCount(),
                                 PAD_CHAR);
        }
        else {
          m_ssVector[i]->padBack(m_maxScanLength - m_ssVector[i]->getCount(),
                                 PAD_CHAR);
        }
      } // end if padding required
    } // end if scan sstring is active
  } // end for loop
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
      //! For all events in this scan
      for (j=0; j< m_ssVector[i]->getCount(); j++) {

        //! Append a char equivilant to an event
        tmp2 += (*m_ssVector[i])[j];
        if (j%10 == 9) { tmp2 += " "; } // output in blocks of 10 for readability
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
