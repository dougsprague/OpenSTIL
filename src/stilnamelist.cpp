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

#include "stilnamelist.h"

#include "stilcomstr.h"


//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILNameList object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILNameList::STILNameList()
:  //inversion(FALSE),
   //inv_list(),
   m_nameList()
{
}

//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILNameList object from another STILNameList
//!
//!\param   nl  STILNameList object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILNameList::STILNameList(const STILNameList& nl)
:  //inversion(nl.inversion),
   //inv_list(nl.inv_list),
   m_nameList(nl.m_nameList)
{
}

//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILNameList object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILNameList::~STILNameList()
{
}

//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator for a STILNameList object.
//!
//!\param   nl Source object to assign into this target object
//!
//!\return  (STILNameList &)
//!
//--------------------------------------------------------------------------
STILNameList& STILNameList::operator=(const STILNameList& nl)
{
  //inversion = nl.inversion;
  //inv_list  = nl.inv_list;
  m_nameList = nl.m_nameList;

  return *this;
}

//--------------------------------------------------------------------------
//!
//!\brief   Get a text representation of this name list
//!
//!\param
//!
//!\return  (sstring)
//!
//--------------------------------------------------------------------------
sstring STILNameList::getText() const
{
  sstring txt = "";

  if (m_nameList.size())  {
    for (LONG i = 0; i < m_nameList.size(); ++i)  {
      txt += (" " + m_nameList[i]);
    }
  }

  return txt;
}

//--------------------------------------------------------------------------
//!
//!\brief   Write the STILNameList object to a FILE
//!
//!\param   pOutFile       FILE * of output file
//!\param   indentation    Current block indent in the output file
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILNameList::write(FILE* pOutFile, LONG indentation) const
{
  fprintf(pOutFile,"%s", getText().c_str() );
}

//--------------------------------------------------------------------------
//!
//!\brief   Add a name to the list
//!
//!\param   n The name to add
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILNameList::addName(const sstring& n)
{
  m_nameList.push_back(n);
  //inv_list.push_back(inversion);
}

//--------------------------------------------------------------------------
//!
//!\brief   Initialize/reset this object
//!
//!\param
//!
//!\return  (void)
//!
//------------------------------------------------------------------------
void  STILNameList::init(void)
{
  m_nameList.clear();
  //inv_list.clear();
}
