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


//#includes ...
#include "stileventlist.h"

#include "stilcomstr.h"


//----------------------------------------------------------------------------
//!
//!\brief  Default constructor
//!
//!\param
//!
//!\return
//!
//----------------------------------------------------------------------------
STILEventList::STILEventList()
                        : m_eventList()
{
  TRACEID("STILEventList::STILEventList(default)",SEV_4);
}

//----------------------------------------------------------------------------
//!
//!\brief  Construct a STILEventList object from another EventList obj
//!
//!\param
//!
//!\return
//!
//----------------------------------------------------------------------------
STILEventList::STILEventList(const STILEventList & el)
                        : m_eventList(el.m_eventList)
{
  TRACEID("STILEventList::STILEventList(copy ctor)",SEV_4);
}

//----------------------------------------------------------------------------
//!
//!\brief  Destructor
//!
//!\param
//!
//!\return
//!
//----------------------------------------------------------------------------
STILEventList::~STILEventList()
{
  TRACEID("STILEventList::~STILEventList",SEV_4);
}

//----------------------------------------------------------------------------
//!
//!\brief  Equals operator
//!
//!\param  arg The STILEventList to copy
//!
//!\return (STILEventList&)
//!
//----------------------------------------------------------------------------
STILEventList & STILEventList::operator=(const STILEventList & arg)
{
  TRACEID("STILEventList::operator=",SEV_4);

  m_eventList    = arg.m_eventList;

  return *this;
}

//----------------------------------------------------------------------------
//!
//!\brief  Index operator
//!
//!\param  index Index of STILEvent element within the STILEventList
//!
//!\return (const STILEvent&) Event in list at indexed position
//!
//----------------------------------------------------------------------------
const STILEvent& STILEventList::operator[](const LONG& index) const {

  TRACEID("STILEventList::operator[]",SEV_4);

  //! Check to see if indexing outside the range
  if (index >= m_eventList.size())  {
    //! If so return terminal error
    MSG (SEV_T,("STILEvent index ([%d]) is out of the lists range!!", index));
  }

  //! If not, return the event
  return m_eventList[index];

}

//----------------------------------------------------------------------------
//!
//!\brief  Same functionality as the index operator
//!
//!\param  index Index of STILEvent element within the STILEventList
//!
//!\return (const STILEvent&) Event in list at indexed position
//!
//----------------------------------------------------------------------------
const STILEvent& STILEventList::getEvent(const LONG index) const {

  TRACEID("STILEventList::getEvent",SEV_4);

  return (operator[](index));

}

//--------------------------------------------------------------------------
//!
//!\brief   Add an event to the list of events
//!
//!\param   event STILEvent object to be added to the list
//!
//!\return
//!
//--------------------------------------------------------------------------
void STILEventList::addEvent(const STILEvent& event)  {

  TRACEID("STILEventList::addEvent",SEV_4);

  m_eventList.push_back (event);
}

