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
 *     $Log: stilscanstring.h,v $
 *     Revision 1.1.1.1  2006/01/10 18:53:40  joel1234567
 *     Initial checkin
 *
 *
 *****************************************************************************/

#ifndef STILScanString_H
#define STILScanString_H


#include "stilcom.h"             // Common library
#include "stilscantype.h"        // STIL Scan Type definition
#include "stilvectoreventlist.h" // STIL Vector Event List interface
#include <vector>


//---------------------------------------------------------------------------
//!\brief  STILScanString Class Interface
//!
//!
//!
//!
//---------------------------------------------------------------------------
class STILScanString {

  // - Public members
  public:

    // - Default constructor
    STILScanString();

    // - Copy Constructor
    STILScanString(const STILScanString &);

    // - Destructor
    ~STILScanString();

    // - Assignment operator
    STILScanString & operator=(const STILScanString &);

    // - Index operators
    char operator[](LONG) const;
    char & operator[](LONG);

    // - Initialize/reset this object
    void  init();

    // - Get/Set the type of scan data this is (ScanIn or ScanOut)
    void setScanType(STILScanType st);
    STILScanType getScanType() const;

    // - Get a count of the # of WFCs for this scan
    LONG getCount() const;

    // - Add the given WFC to the end of this scan
    void addWFC(char wfc);

    // - Pad the front of this scan sstring with n WFC's
    void padFront(LONG n, char wfc);

    // - Pad the back of this scan sstring with n STIL events
    void padBack(LONG n, char wfc);

    // - Get the current shift postion for this scan
    LONG getCurrentShiftPos() const;

    // - Move to next shift position for this scan
    void moveToNextShiftPos();

    // - Get/Set the number of states to be applied before scan shifting
    void setNumPreShiftVecs(LONG n);
    LONG getNumPreShiftVecs() const;

    // - Get/Set the number of states to be applied after scan shifting
    void setNumPostShiftVecs(LONG n);
    LONG getNumPostShiftVecs() const;

  // - Private members
  private:

    std::vector<char> m_scanString;       // underlying sstring of WFC's
    STILScanType      m_scanType;         // type of scan sstring (ScanIn/ScanOut)
    LONG              m_currentShiftPos;  // current shift position for this scan

    LONG              m_preShiftVecs;      // number of states that are applied before a shift block
    LONG              m_postShiftVecs;     // number of states that are applied after a shift block

};

//////////////////////////// INLINES //////////////////////////////////////

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline STILScanType STILScanString::getScanType() const {
  return m_scanType;
}

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
inline void STILScanString::setScanType(STILScanType st) {
  m_scanType = st;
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
inline LONG STILScanString::getCurrentShiftPos() const {
  return m_currentShiftPos;
}

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
inline void STILScanString::moveToNextShiftPos() {
  m_currentShiftPos++;
}

//--------------------------------------------------------------------------
//!
//!\brief  Set the number of states to be applied before scan shifting
//!
//!\param  n The # of states applied before a shift block
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
inline void STILScanString::setNumPreShiftVecs(LONG n) { m_preShiftVecs = n; }

//--------------------------------------------------------------------------
//!
//!\brief  Get the number of states to be applied before scan shifting
//!
//!\param
//!
//!\return LONG - the # of states
//!
//--------------------------------------------------------------------------
inline LONG STILScanString::getNumPreShiftVecs() const { return m_preShiftVecs; }

//--------------------------------------------------------------------------
//!
//!\brief  Set the number of states to be applied after scan shifting
//!
//!\param  n The # of states applied before a shift block
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
inline void STILScanString::setNumPostShiftVecs(LONG n) { m_postShiftVecs = n; }

//--------------------------------------------------------------------------
//!
//!\brief  Get the number of states to be applied after scan shifting
//!
//!\param
//!
//!\return LONG - the # of states
//!
//--------------------------------------------------------------------------
inline LONG STILScanString::getNumPostShiftVecs() const { return m_postShiftVecs; }


// Following inline functions will prevent errors when compiling the
// template code for the STL lists of the pointers to these types.
// This is needed because the compiler does not know how to ignore
// delete when called on pointers with one level of indirection too much
// (so says the STILBlock class, anyhow...)
inline void destroy(STILScanString**) { }


#endif
