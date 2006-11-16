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
 *     $Log: stilvectorevent.h,v $
 *     Revision 1.1.1.1  2006/01/10 18:53:41  joel1234567
 *     Initial checkin
 *
 *
 *****************************************************************************/

#ifndef STILVectorEvent_H
#define STILVectorEvent_H

#include "stilcom.h"
#include "stilcomstr.h"

#include "stilevent.h"
#include "stiltimeexpr.h"
#include "stileventlist.h"
#include "stiltimelist.h"

#define MAX_EVENT_LENGTH 100

//---------------------------------------------------------------------------
//!\brief  STILVectorEvent
//!
//!
//!
//!
//---------------------------------------------------------------------------
class STILVectorEvent {

 public:
  // - Default Constructor to create and initialize a STILVectorEvent object
  STILVectorEvent();

  // - Copy Constructor
  STILVectorEvent(const STILVectorEvent &);

  // - Destructor which frees storage associated with the STILVectorEvent
  ~STILVectorEvent();

  // - The assignment operator
  STILVectorEvent&  operator=(const STILVectorEvent &);

  // - The equality operator
  bool operator==(const STILVectorEvent& ) const;
  // - The less than operator
    // This will need to be changed (in .cpp) if the event times are also
    // supposed to be stored with this object- for now assume that they aren't
  bool operator<(const STILVectorEvent& ) const;

  // - Initialize this object
  void init();

  // - Get the number of events
  LONG getCount() const;

  // - Get the specified vector event or time value (indexing starts at 1, not 0)
  STILEvent              getEvent(LONG) const;
  const STILTimeExpr    getTime(LONG) const;

  // - Set the specified vector event or time value
  void addEvent(STILEvent);
  void addTime(const STILTimeExpr&);

  // - Set/Get the base WFC for where this vector event originated
  void setWFC(const char c);
  const char  getWFC() const;

  // For testing: print the vector events
  void print() const;

 private:

   // - There can be a list of events and times corresponding to
   //    one vector event
   // For example, P could translate to U/D/X
   STILEventList      m_eventList;
   STILTimeList       m_timeList;

   char               m_WFC;     // The original WFC, before it is mapped to events and times

};

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
// - Set/Get the base WFC for where this vector event originated
inline  void STILVectorEvent::setWFC(const char c)   { m_WFC = c;    }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline  const char  STILVectorEvent::getWFC() const  { return m_WFC; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline STILEvent STILVectorEvent::getEvent(LONG en) const { return m_eventList[en-1]; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline const STILTimeExpr STILVectorEvent::getTime(LONG t) const { return m_timeList[t-1]; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline LONG STILVectorEvent::getCount() const { return m_eventList.getCount(); }

#endif
