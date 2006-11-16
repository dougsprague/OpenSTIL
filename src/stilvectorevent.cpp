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
 *     Revision 1.2  2006/04/28 05:24:56  dsprague
 *     * Finish off support for backslash L functionality
 *
 *     Revision 1.1.1.1  2006/01/10 18:53:41  joel1234567
 *     Initial checkin
 *
 *
 *****************************************************************************/


#include "stilvectorevent.h"

#include "stilcomstr.h"


//-----------------------------------------------------------------------------
//!
//!\brief default constructor for STILVectorEvent class
//!
//!\param
//!
//!\return
//!
//-----------------------------------------------------------------------------
STILVectorEvent::STILVectorEvent()
{
  m_eventList.init();
  m_timeList.init();
  m_WFC = '?';
  TRACEID("STILVectorEvent::STILVectorEvent_ctor",SEV_4);
}

//--------------------------------------------------------------------------
//!
//!\brief Copy constructor for STILVectorEvent class
//!
//!\param ve (STILVectorEvent&) ve
//!
//!\return
//!
//--------------------------------------------------------------------------
STILVectorEvent::STILVectorEvent(const STILVectorEvent & ve)
:  m_eventList(ve.m_eventList), m_timeList(ve.m_timeList), m_WFC(ve.m_WFC)
{
  TRACEID("STILVectorEvent::STILVectorEvent_copyctor",SEV_4);

  if (ve.m_eventList.getCount() != ve.m_timeList.getCount()) {
    MSG(SEV_T,("Internal count mismatch: #events: %d  #times: %d ",
              ve.m_eventList.getCount(), ve.m_timeList.getCount() ));
  }

}

//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILVectorEvent object
//!
//!\param
//!
//!\return
//--------------------------------------------------------------------------
STILVectorEvent::~STILVectorEvent()
{
  TRACEID("STILVectorEvent::~STILVectorEvent",SEV_4);
}

//--------------------------------------------------------------------------
//!
//!\brief Initialize(reset) this object
//!
//!\param
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
void STILVectorEvent::init()
{
  TRACEID("STILVectorEvent::init",SEV_4);
  m_WFC = '?';
  m_eventList.init();
  m_timeList.init();
}

//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator.
//!
//!\param   ve  Source object to assign this object from
//!
//!\return  (STILVectorEvent &)
//!
//--------------------------------------------------------------------------
STILVectorEvent& STILVectorEvent::operator=(const STILVectorEvent & ve) {

  TRACEID("STILVectorEvent::operator=",SEV_4);

  if (ve.m_eventList.getCount() != ve.m_timeList.getCount()) {
    MSG(SEV_T,("Internal count mismatch: #events: %d  #times: %d ",
              ve.m_eventList.getCount(), ve.m_timeList.getCount() ));
  }

  //! Copy the members
  m_eventList = ve.m_eventList;
  m_timeList  = ve.m_timeList;
  m_WFC       = ve.m_WFC;

  return *this;

} // end STILVectorEvent::operator=

//--------------------------------------------------------------------------
//!
//!\brief   Equality operator. - implemented only for STL build
//!
//!\param   vel  Source object to check for equality
//!
//!\return  false
//!
//--------------------------------------------------------------------------
bool STILVectorEvent::operator==(const STILVectorEvent& vel) const  {
  TRACEID("STILVectorEvent::operator==",SEV_4);

  return false;
}

//--------------------------------------------------------------------------
//!
//!\brief   Less than operator.
//!
//!\param   vel  Source object to check
//!
//!\return  bool, true if <, false if >
//!
//!  NOTE: This really doesnt check anything useful for now. If the time units
//!   also get stored with the vector event object, we can sort and print and
//!   check < or > by comparing time of event.
//--------------------------------------------------------------------------
bool STILVectorEvent::operator<(const STILVectorEvent& vel ) const {

  TRACEID("STILVectorEvent::operator<",SEV_4);

  return false;
}

//--------------------------------------------------------------------------
//!
//!\brief   Print out the vector events (for testing)
//!
//!\param
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
void STILVectorEvent::print() const {

  TRACEID("STILVectorEvent::print",SEV_4);

  LONG i = 1;

  while (i <= getCount() ) {
    switch (getEvent(i) )  {
      case UndefinedEvent:
        MSG(SEV_S,(" VECTOR EVENT IS UNDEFINED."));
        break;
      case ForceDown:
        MSG(NOID,("\tevent[%d]: D (0-ForceDown) @ %s",i,getTime(i).getText().c_str() ));
        break;
      case ForceUp:
        MSG(NOID,("\tevent[%d]: U (1-ForceUp) @ %s",i,getTime(i).getText().c_str() ));
        break;
      case CompareLow:
        MSG(NOID,("\tevent[%d]: L (CompareLow) @ %s",i,getTime(i).getText().c_str() ));
        break;
      case CompareHigh:
        MSG(NOID,("\tevent[%d]: H (CompareHigh) @ %s",i,getTime(i).getText().c_str() ));
        break;
      case CompareUnknown:
        MSG(NOID,("\tevent[%d]: X (CompareUnknown) @ %s",i,getTime(i).getText().c_str() ));
        break;
      case CompareOff:
        MSG(NOID,("\tevent[%d]: T (CompareOff) @ %s",i,getTime(i).getText().c_str() ));
        break;
      case ForcePrior:
        MSG(NOID,("\tevent[%d]: P (ForcePrior) @ %s",i,getTime(i).getText().c_str() ));
        break;
      case CompareValid:
        MSG(NOID,("\tevent[%d]: V (CompareValid) @ %s",i,getTime(i).getText().c_str() ));
        break;
      case ForceOff:
        MSG(NOID,("\tevent[%d]: Z (ForceOff) @ %s",i,getTime(i).getText().c_str() ));
        break;
      case CompareLowWindow:
        MSG(NOID,("\tevent[%d]: l (CompareLowWindow) @ %s",i,getTime(i).getText().c_str() ));
        break;
      case CompareHighWindow:
        MSG(NOID,("\tevent[%d]: h (CompareHighWindow) @ %s",i,getTime(i).getText().c_str() ));
        break;
      case CompareOffWindow:
        MSG(NOID,("\tevent[%d]: t (CompareOffWindow) @ %s",i,getTime(i).getText().c_str() ));
        break;
      case CompareValidWindow:
        MSG(NOID,("\tevent[%d]: v (CompareValidWindow) @ %s",i,getTime(i).getText().c_str() ));
        break;
      case ExpectLow:
        MSG(NOID,("\tevent[%d]: R (ExpectLow) @ %s",i,getTime(i).getText().c_str() ));
        break;
      case ExpectHigh:
        MSG(NOID,("\tevent[%d]: G (ExpectHigh) @ %s",i,getTime(i).getText().c_str() ));
        break;
      case ExpectOff:
        MSG(NOID,("\tevent[%d]: Q (ExpectOff) @ %s",i,getTime(i).getText().c_str() ));
        break;
      case Marker:
        MSG(NOID,("\tevent[%d]: M (Marker) @ %s",i,getTime(i).getText().c_str() ));
        break;
      case LogicLow:
        MSG(NOID,("\tevent[%d]: A (LogicLow) @ %s",i,getTime(i).getText().c_str() ));
        break;
      case LogicHigh:
        MSG(NOID,("\tevent[%d]: B (LogicHigh) @ %s",i,getTime(i).getText().c_str() ));
        break;
      case LogicZ:
        MSG(NOID,("\tevent[%d]: F (LogicZ) @ %s",i,getTime(i).getText().c_str() ));
        break;
      case ForceUnknown:
        MSG(NOID,("\tevent[%d]: N (ForceUnknown) @ %s",i,getTime(i).getText().c_str() ));
        break;
      default:
        MSG(NOID,("\tevent[%d]: --?OTHER?--",i));
    } // end switch
    ++i;
  } // end while events
}


//--------------------------------------------------------------------------
//!
//!\brief   Add an event
//!
//!\param   e  The event to set it to
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILVectorEvent::addEvent(STILEvent e)
{
  m_eventList.addEvent(e);
}

//--------------------------------------------------------------------------
//!
//!\brief   Add a time to correspond with an event
//!
//!\param   t The time to set
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILVectorEvent::addTime(const STILTimeExpr & t)
{
  m_timeList.addTime(t);
}
