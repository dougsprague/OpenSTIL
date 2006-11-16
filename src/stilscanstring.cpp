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
 *     $Log: stilscanstring.cpp,v $
 *     Revision 1.1.1.1  2006/01/10 18:53:40  joel1234567
 *     Initial checkin
 *
 *
 *****************************************************************************/



#include "stilscanstring.h"        // STIL Scan String String interface

#include "stilcomstr.h"


//-----------------------------------------------------------------------------
//!
//!\brief  Default constructor
//!
//!\param
//!
//!\return
//!
//-----------------------------------------------------------------------------
STILScanString::STILScanString()
{
  TRACEID("STILScanString::STILScanString(default)",SEV_4);

  //! Initialize this object
  init();
}

//-----------------------------------------------------------------------------
//!
//!\brief  Construct a STILScanString object from another ScanString obj
//!
//!\param  ss Source scanstring
//!
//!\return
//!
//-----------------------------------------------------------------------------
STILScanString::STILScanString(const STILScanString & ss)
:            m_scanString(ss.m_scanString),
             m_scanType(ss.m_scanType),
             m_currentShiftPos(ss.m_currentShiftPos),
             m_preShiftVecs(ss.m_preShiftVecs),
             m_postShiftVecs(ss.m_postShiftVecs)
{
  TRACEID("STILScanString::STILScanString(copy ctor)",SEV_4);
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
STILScanString::~STILScanString() {
  TRACEID("STILScanString::~STILScanString",SEV_4);
}

//-----------------------------------------------------------------------------
//!
//!\brief  Equals operator
//!
//!\param  arg (STILScanString)
//!
//!\return  (STILScanString&)
//!
//-----------------------------------------------------------------------------
STILScanString & STILScanString::operator=(const STILScanString & arg) {

  TRACEID("STILScanString::operator=",SEV_4);

  LONG i;

  //! Assign base class components
  //STILEntity::operator=(arg);

  //! Assign this class's elements
  m_scanString       = arg.m_scanString;
  m_scanType         = arg.m_scanType;
  m_currentShiftPos  = arg.m_currentShiftPos;
  m_preShiftVecs     = arg.m_preShiftVecs;
  m_postShiftVecs    = arg.m_postShiftVecs;

  return *this;
}

//--------------------------------------------------------------------------
//!
//!\brief   Index into the scan sstring to modify an element
//!
//!\param   i   Index
//!
//!\return  char &
//!
//--------------------------------------------------------------------------
char & STILScanString::operator[](LONG i)  {

  TRACEID("STILScanString::operator[]",SEV_4);

  return m_scanString[i];

}

//--------------------------------------------------------------------------
//!
//!\brief   Initialize this STILScanString object
//!
//!\param
//!
//!\return  void
//!
//--------------------------------------------------------------------------
void STILScanString::init()  {

  TRACEID("STILScanString::init",SEV_4);

  //! Initialize the base class
  //STILEntity::init();

  //! Initialize this class's elements
  m_scanString.clear();
  m_scanType         = ScanDisabled;
  m_currentShiftPos  = 0;
  m_preShiftVecs     = 0;
  m_postShiftVecs    = 0;

}

//--------------------------------------------------------------------------
//!
//!\brief   Get the count of WFCs in this scan
//!
//!\param
//!
//!\return  LONG - # of WFCs
//!
//--------------------------------------------------------------------------
LONG STILScanString::getCount() const {

  TRACEID("STILScanString::getCount",SEV_4);

  return m_scanString.size();

}

//--------------------------------------------------------------------------
//!
//!\brief   Add a WFC to the end of this scan
//!
//!\param   wfc   WFC to add
//!
//!\return  void
//!
//--------------------------------------------------------------------------
void STILScanString::addWFC(char wfc)  {

  TRACEID("STILScanString::addWFC",SEV_4);

  m_scanString.push_back(wfc);

}

//--------------------------------------------------------------------------
//!
//!\brief   Pad the front of this scan sstring with n events
//!
//!\param   n   Number of events to pad
//!\param   wfc WFC to pad
//!
//!\return  void
//!
//--------------------------------------------------------------------------
void STILScanString::padFront(LONG n, char wfc)  {

  TRACEID("STILScanString::padFront",SEV_4);

  m_scanString.insert(m_scanString.begin(), n, wfc);

}

//--------------------------------------------------------------------------
//!
//!\brief   Pad the back of this scan sstring with n events
//!
//!\param   n   Number of events to pad
//!\param   wfc WFC to pad
//!
//!\return  void
//!
//------------------------------------------------------------------------
void STILScanString::padBack(LONG n, char wfc)  {

  TRACEID("STILScanString::padBack",SEV_4);

  m_scanString.insert(m_scanString.end(), n, wfc);

}

