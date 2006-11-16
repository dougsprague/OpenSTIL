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

#ifndef STILEventList_H
#define STILEventList_H


#include "stilcom.h"               // Common library
#include "stilevent.h"
#include <vector>


//---------------------------------------------------------------------------
//!\brief  STILEventList Class Interface
//!
//!
//!
//!
//---------------------------------------------------------------------------
class STILEventList  {

  // - Public members
  public:
  // - Default constructor
    STILEventList();

    // - Copy Constructor
    STILEventList(const STILEventList &);

    // - Destructor
    ~STILEventList();

    // - Assignment operator
    STILEventList & operator=(const STILEventList &);

    // - Initialize/reset this object
    void  init();

    // - Get the number of events in the list
    LONG getCount() const ;

    // - Reference a specific event in the list
    const STILEvent& operator[](const LONG&) const;
    const STILEvent& getEvent(const LONG) const;

    // - Add an event to the list
    void addEvent(const STILEvent&);

  // - Private members
  private:

    std::vector<STILEvent> m_eventList; // list of events (drive, compare, expect,&  unresolved events)

};

//////////////////////////// INLINES //////////////////////////////////////
//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
inline void STILEventList::init()           { m_eventList.clear(); }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline LONG STILEventList::getCount() const { return m_eventList.size(); }

#endif
