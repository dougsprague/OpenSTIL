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

#ifndef STILVectorEventList_H
#define STILVectorEventList_H

#include "stilcom.h"
#include "stilvectorevent.h"

#include <list>
#include <vector>

//---------------------------------------------------------------------------
//!\brief STILVectorEventList
//!
//!
//!
//!
//---------------------------------------------------------------------------
class STILVectorEventList {

 public:
  // - Default Constructor to create and initialize a STILVectorEventList object
  STILVectorEventList();

  // - Copy Constructor
  STILVectorEventList(const STILVectorEventList &);

  // - Destructor which frees storage associated with the STILVectorEventList
  virtual ~STILVectorEventList();

  // - The assignment operator
  STILVectorEventList&  operator=(const STILVectorEventList &);

  // - Return values off of the list by subscripting
  const STILVectorEvent & operator[](const LONG&) const;
  const STILVectorEvent & getVectorEvent(const LONG) const;

  // - Initialize this object
  void  init();

  // - Get the number of items on the list
  LONG getCount() const;

  // - Get/Set HasScanEvents attribute
  void setHasScanEvents(bool hse);
  bool getHasScanEvents() const;

  // - Add a vector event to the list
  void addVectorEvent(const STILVectorEvent&);

  // - Print the list of vectors
  void print() const;

  protected:
    bool                         m_hasScanEvents;
    std::vector<const STILVectorEvent*> m_VEList;
};

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline LONG STILVectorEventList::getCount() const { return m_VEList.size(); }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline bool STILVectorEventList::getHasScanEvents() const { return m_hasScanEvents; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
inline void STILVectorEventList::setHasScanEvents(bool hse) { m_hasScanEvents = hse; }

#endif
