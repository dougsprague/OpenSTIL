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


#include "stilsignallist.h"

#include "stilcomstr.h"
#include <vector>

using std::vector;

//-----------------------------------------------------------------------------
//!
//!\brief default constructor for STILSignalList class
//!
//!\param
//!
//!\return
//!
//-----------------------------------------------------------------------------
STILSignalList::STILSignalList()
: m_sigList(),
  m_sigRefText()
{
  TRACEID("STILSignalList::STILSignalList_ctor",SEV_4);
}

//-----------------------------------------------------------------------------
//!
//!\brief Copy constructor for STILSignalList class
//!
//!\param sl  (STILSignalList&) vel
//!
//!\return
//!
//-----------------------------------------------------------------------------
STILSignalList::STILSignalList(const STILSignalList & sl)
: m_sigList(sl.m_sigList),
  m_sigRefText(sl.m_sigRefText)
{
  TRACEID("STILSignalList::STILSignalList_copyctor",SEV_4);
}

//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILSignalList object
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSignalList::~STILSignalList()
{
  TRACEID("STILSignalList::~STILSignalList",SEV_4);
}

//--------------------------------------------------------------------------
//!
//!\brief   Initialize a STILSignalList object
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
void STILSignalList::init()
{
  TRACEID("STILSignalList::init",SEV_4);

  m_sigList.clear();
  m_sigRefText = "";
}

//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator.
//!
//!\param   sl   Source object to assign this object from
//!
//!\return  (STILSignalList &)
//!
//--------------------------------------------------------------------------
STILSignalList&  STILSignalList::operator=(const STILSignalList & sl)
{

  TRACEID("STILSignalList::operator=",SEV_4);

  //! Copy the members
  m_sigList = sl.m_sigList;

  m_sigRefText = sl.m_sigRefText;

  return *this;

} // end STILSignalList::operator=

//--------------------------------------------------------------------------
//!
//!\brief   Indexing operator.
//!
//!\param   index Index of STILSignal in the list
//!
//!\return  (const STILSignal &)
//!
//--------------------------------------------------------------------------
const STILSignal & STILSignalList::operator[](const LONG& index) const  {

  TRACEID("STILSignalList::operator[]",SEV_4);

  const STILSignal * p_sig(NULL);

  if (index < m_sigList.size())  {
    p_sig = &(m_sigList[index]);
  } else  {
    MSG (SEV_T,("List index (%d) is out of Range!! Range: 0..%d ",
               index,m_sigList.size()-1));
    //return m_sigList[m_sigList.size()-1]; //return last item if out of range
  }

  return *p_sig;
}

//--------------------------------------------------------------------------
//!
//!\brief   Same functionality as the indexing operator.
//!
//!\param   index Index of STILSignal in the list
//!
//!\return  (const STILSignal &)
//!
//--------------------------------------------------------------------------
const STILSignal & STILSignalList::getSignal(const LONG index) const
{
  return (operator[](index));
}

//--------------------------------------------------------------------------
//!
//!\brief   Append a list to another list-
//!             list1 + list2 returns list2 appended to end of list1
//!
//!\param   sl   The list to add from
//!
//!\return  (STILSignalList )
//!
//--------------------------------------------------------------------------
STILSignalList STILSignalList::operator+(const STILSignalList &sl)  {

  TRACEID("STILSignalList::operator+",SEV_4);
  LONG i;
  STILSignalList new_list = (*this);

  i = 0;
  while (i < sl.getCount())  {
    //! If the signal already existed a duplicate is added, give error msg
    if(new_list.addSignal(sl[i]))  {
//  Don't really need this message: (it is misleading)
//      MSG(SEV_S,("Signal %s is already on a Signal list- Signal has been added "
//                 "to this list again!", sl[i].getName().c_str()));
    }
    i++;
  }
  return new_list;
}

//--------------------------------------------------------------------------
//!
//!\brief   Remove a list of elements from another list-
//!             list1 - list2 returns a list with all elements of list2
//!              taken out of list1
//!
//!\param   sl  The list to subtract
//!
//!\return  (STILSignalList )
//!
//--------------------------------------------------------------------------
STILSignalList STILSignalList::operator-(const STILSignalList &sl)  {

  TRACEID("STILSignalList::operator-",SEV_4);

  LONG i, curr_sub_element;
  STILSignalList new_list = (*this);

  i = 0;
  curr_sub_element = 0;
  while (i < sl.getCount())  {
    if (new_list.removeSignal(sl[i]))  {
      ;
    }
    else  {
      //! Per STIL spec, in order to remove a signal from a group with the -
      //! operator, the signal MUST be on the list
      MSG(SEV_S,("Attempt to remove Signal %s from list- this Signal does not"
                 " exist on the list.",sl[i].getName().c_str()));
    }
    i++;
  }
  return new_list;
}

//--------------------------------------------------------------------------
//!
//!\brief   Add a signal to the list of signals
//!
//!\param   sig  STILSignal object to be added to the list
//!
//!\return  bool - true if Signal existed
//!                false if Signal did not exist
//--------------------------------------------------------------------------
bool STILSignalList::addSignal(const STILSignal& sig)  {

  TRACEID("STILSignalList::addSignal",SEV_4);

  vector<STILSignal>::iterator siglist_iter(m_sigList.begin());

  bool exists = false;
  //! See if the Signal already exists
  while (siglist_iter != m_sigList.end())  {
    if ( (*siglist_iter) == sig )  {
      exists = true;
      break;
    }
    else { siglist_iter++; }
  }

  m_sigList.push_back (sig);
  return exists;
}

//--------------------------------------------------------------------------
//!
//!\brief   Remove a signal from the list of signals
//!
//!\param   sig  STILSignal object to be removed to the list
//!
//!\return  bool - true if Signal existed
//!                false if Signal did not exist
//--------------------------------------------------------------------------
bool STILSignalList::removeSignal(const STILSignal& sig)  {

  TRACEID("STILSignalList::removeSignal",SEV_4);

  vector<STILSignal>::iterator siglist_iter(m_sigList.begin());

  while (siglist_iter != m_sigList.end())  {
    if ( (*siglist_iter) == sig )  {
      m_sigList.erase(siglist_iter);
      return true;
    }
    else { siglist_iter++; }
  }
  return false;

}

//--------------------------------------------------------------------------
//!
//!\brief
//!      Set the base attributes of each signal on the list to those pointed to
//!      by the SignalBlock pointer
//!
//!\param  p_sb Pointer to a SignalBlock containing the desired base attributes
//!
//!\return  void
//!
//--------------------------------------------------------------------------
void STILSignalList::resetBaseAttr(const STILSignalBlock * p_sb)  {

  TRACEID("STILSignalList::resetBaseAttr",SEV_4);

  for (LONG i = 0; i < m_sigList.size(); ++i)  {
    m_sigList[i].resetBaseValues(p_sb);
  }
}

//--------------------------------------------------------------------------
//!
//!\brief   Print the list of signals (for testing the API)
//!
//!\param
//!
//!\return
//!
//----------------------------------------------------------------------
void STILSignalList::print(void)  {
  TRACEID("STILSignalList::print",SEV_4);
  LONG i = 0;
  MSG(NOID,("Sigref Expr: %s ",m_sigRefText.c_str()));
  while (i < m_sigList.size())  {
    MSG(NOID,("SIGNAL NAME: %s  (Base:%s, numbits:%d)",m_sigList[i].getName().c_str(), m_sigList[i].convertBase(m_sigList[i].getBase()).c_str(), m_sigList[i].getBaseNumBits() ));
    ++i;
  }
}
