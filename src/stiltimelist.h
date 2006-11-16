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

#ifndef STILTimeList_H
#define STILTimeList_H


#include "stilcom.h"               // Common library
#include "stiltimeexpr.h"

#include <vector>

//---------------------------------------------------------------------------
//!\brief  STILTimeList (Standard Test Interface Language)
//!
//!
//!
//!
//---------------------------------------------------------------------------
class STILTimeList  {

  // - Public members
  public:
  // - Default constructor
    STILTimeList();

    // - Copy Constructor
    STILTimeList(const STILTimeList &);

    // - Destructor
    ~STILTimeList();

    // - Assignment operator
    STILTimeList & operator=(const STILTimeList &);

    // - Initialize/reset this object
    void  init();

    // - Get the number of events in the list
    LONG getCount() const ;

    // - Reference a specific event in the list
    const STILTimeExpr& operator[](const LONG&) const;

    // - Add an event to the list
    void addTime(const STILTimeExpr&);

  // - Private members
  private:

    std::vector<STILTimeExpr> m_timeList;

};

//////////////////////////// INLINES //////////////////////////////////////
//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
inline void STILTimeList::init()           { m_timeList.clear(); }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline LONG STILTimeList::getCount() const { return m_timeList.size(); }

#endif
