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

#ifndef STILSignalList_H
#define STILSignalList_H

#include "stilcom.h"
#include "stilsignal.h"
#include "stilcomstr.h"

//---------------------------------------------------------------------------
//!\brief  STILSignalList
//!
//!
//---------------------------------------------------------------------------
class STILSignalList {

 public:
  // - Default Constructor to create and initialize a STILSignalList object
  STILSignalList();

  // - Copy Constructor
  STILSignalList(const STILSignalList &);

  // - Destructor which frees storage associated with the STILSignalList
  virtual ~STILSignalList();

  // - The assignment operator
  STILSignalList &  operator=(const STILSignalList &);

  // - Return values off of the list by subscripting
  const STILSignal & operator[](const LONG&) const;
  const STILSignal & getSignal(const LONG) const;

  // - Put two lists together
  STILSignalList operator+(const STILSignalList &);

  // - Concatenate a list
  STILSignalList & operator+=(const STILSignalList &);

  // - Take a list of items out of another list
  STILSignalList operator-(const STILSignalList &);

  // - Take a list of items out of current list
  STILSignalList & operator-=(const STILSignalList &);

  // - Initialize this object
  void  init();

  // - Get the number of items on the list
  LONG getCount() const;

  // - Get the text of the original sigref expression this list came from
  void           setSigRefText(const sstring & srt);
  const sstring & getSigRefText() const;

  // - Add a Signal to the list
  bool addSignal(const STILSignal&);

  // - print the list
  void print(void);

  // - Set the base attributes of each signal on the list to those pointed to
  // - by the SignalBlock pointer
  void  resetBaseAttr (const STILSignalBlock*);

 private:
 // - Remove a signal from the list
  bool removeSignal(const STILSignal&);

  std::vector<STILSignal> m_sigList;
  sstring                 m_sigRefText;    // text of original sig-ref-expr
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
inline LONG STILSignalList::getCount() const { return m_sigList.size(); }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
inline void STILSignalList::setSigRefText(const sstring & srt) { m_sigRefText = srt; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline const sstring & STILSignalList::getSigRefText() const { return m_sigRefText; }
#endif
