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
 *     Revision 1.1  2006/01/10 18:53:41  joel1234567
 *     Initial revision
 *
 *
 *****************************************************************************/


#include "stilvectoreventlist.h"

#include "stilcomstr.h"
#include <vector>

using std::vector;

//-----------------------------------------------------------------------------
//!
//!\brief Default constructor for STILVectorEventList class
//!
//!\param
//!
//!\return
//!
//-----------------------------------------------------------------------------
STILVectorEventList::STILVectorEventList()
:                           m_hasScanEvents(false),
                            m_VEList()
{
  TRACEID("STILVectorEvent::STILVectorEvent_ctor",SEV_4);
}

//-----------------------------------------------------------------------------
//!
//!\brief   Copy constructor for STILVectorEventList class
//!
//!\param   vel (STILVectorEventList&) vel
//!
//!\return
//!
//-----------------------------------------------------------------------------
STILVectorEventList::STILVectorEventList(const STILVectorEventList & vel)
:                           m_hasScanEvents(vel.m_hasScanEvents),
                            m_VEList(vel.m_VEList)
{
  TRACEID("STILVectorEvent::STILVectorEvent_copyctor",SEV_4);
}

//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILVectorEventList object
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILVectorEventList::~STILVectorEventList()
{
  TRACEID("STILVectorEventList::~STILVectorEventList",SEV_4);
}

//--------------------------------------------------------------------------
//!
//!\brief   Initialize a STILVectorEventList object
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILVectorEventList::init()
{
  TRACEID("STILVectorEventList::init",SEV_4);

  m_hasScanEvents = false;
  m_VEList.clear();
}

//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator.
//!
//!\param   vel  Source object to assign this object from
//!
//!\return  (STILVectorEventList &)
//!
//--------------------------------------------------------------------------
STILVectorEventList&  STILVectorEventList::operator=(const STILVectorEventList & vel)
{

  TRACEID("STILVectorEventList::operator=",SEV_4);

  //! Copy the members
  m_hasScanEvents = vel.m_hasScanEvents;
  m_VEList         = vel.m_VEList;

  return *this;

} // end STILVectorEventList::operator=

//--------------------------------------------------------------------------
//!
//!\brief   Indexing operator.
//!
//!\param   index  Index of STILEvent in the vector
//!
//!\return  (STILVectorEvent &)
//!
//--------------------------------------------------------------------------
const STILVectorEvent & STILVectorEventList::operator[](const LONG& index) const  {

  TRACEID("STILVectorEventList::operator[]",SEV_4);

  const STILVectorEvent * p_ve(NULL);

  if (index < m_VEList.size())  {
    p_ve = m_VEList[index];
  } else  {
    MSG (SEV_T,("List index (%d) is out of Range!! Range: 0..%d ",
               index,m_VEList.size()-1));
    //return m_VEList[m_VEList.size()-1]; //return last item if out of range
  }

  return *p_ve;
}

//--------------------------------------------------------------------------
//!
//!\brief   Same functionality as the indexing operator.
//!
//!\param   index  Index of STILEvent in the vector
//!
//!\return  (STILVectorEvent &)
//!
//--------------------------------------------------------------------------
const STILVectorEvent & STILVectorEventList::getVectorEvent(const LONG index) const
{
  return (operator[](index));
}

//--------------------------------------------------------------------------
//!
//!\brief   Add a vector event to the list of vector events
//!
//!\param   ve STILVectorEvent object to be added to the list
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILVectorEventList::addVectorEvent(const STILVectorEvent& ve)  {

  TRACEID("STILVectorEventList::addVectorEvent",SEV_4);

  m_VEList.push_back (&ve);
}


//--------------------------------------------------------------------------
//!
//!\brief   Print the list of vector events (for testing the API)
//!
//!\param
//!
//!\return  (void)
//!
//----------------------------------------------------------------------
void STILVectorEventList::print(void) const {
  TRACEID("STILVECTOREVENTLIST::PRINT",SEV_4);
  MSG(SEV_I,("VECTOR EVENT LIST CONTENTS:"));
  LONG i = 0;
  while (i < m_VEList.size())  {
    MSG(NOID,("EVENT #%d",i));
    (*m_VEList[i]).print();
    ++i;
  }
}

