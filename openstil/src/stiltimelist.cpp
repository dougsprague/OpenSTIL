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


//#includes ...
#include "stiltimelist.h"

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
STILTimeList::STILTimeList()
:            m_timeList()
{
  TRACEID("STILTimeList::STILTimeList(default)",SEV_4);
}

//-----------------------------------------------------------------------------
//!
//!\brief  Construct a STILTimeList object from another TimeList obj
//!
//!\param  tl The source timelist to construct from
//!
//!\return
//!
//-----------------------------------------------------------------------------
STILTimeList::STILTimeList(const STILTimeList & tl)
:            m_timeList(tl.m_timeList)
{
  TRACEID("STILTimeList::STILTimeList(copy ctor)",SEV_4);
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
STILTimeList::~STILTimeList()
{
  TRACEID("STILTimeList::~STILTimeList",SEV_4);
}

//-----------------------------------------------------------------------------
//!
//!\brief  Equals operator
//!
//!\param  arg
//!
//!\return  (STILTimeList&)
//!
//-----------------------------------------------------------------------------
STILTimeList & STILTimeList::operator=(const STILTimeList & arg)
{
  TRACEID("STILTimeList::operator=",SEV_4);

  m_timeList = arg.m_timeList;

  return *this;
}

//-----------------------------------------------------------------------------
//!
//!\brief  Index operator
//!
//!\param  index Index of element
//!
//!\return  (const STILTimeExpr&) - TimeExpr  in list at indexed position
//!
//-----------------------------------------------------------------------------
const STILTimeExpr& STILTimeList::operator[](const LONG& index) const {

  TRACEID("STILTimeList::operator[]",SEV_4);

  //! Check to see if indexing outside the range
  if (index >= m_timeList.size())  {
    //! If so return terminal error
    MSG (SEV_T,("STILTimeList index ([%d]) is out of the lists range!!", index));
  }

  //! If not, return the event
  return m_timeList[index];
}

//--------------------------------------------------------------------------
//!
//!\brief   Add a Time to the list of Times
//!
//!\param   time STILTimeExpr object to be added to the list
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILTimeList::addTime(const STILTimeExpr& time)  {

  TRACEID("STILTimeList::addTime",SEV_4);

  m_timeList.push_back (time);
}

