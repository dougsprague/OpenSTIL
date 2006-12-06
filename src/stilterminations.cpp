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


#include "stilcom.h"                  // Common macros, typedefs
#include "stilterminations.h"

#include <list>                   // STL Linked List Interface
#include "stilcomstr.h"

using std::list;



//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILTerminations object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILTerminations::STILTerminations() :
              STILBlock(Terminations),   // default block type
              m_termItemList()
{

  TRACEID("STILTerminations::STILTerminations",SEV_4);

} // end STILTerminations::STILTerminations


//--------------------------------------------------------------------------
//!
//!\brief   Constructor for a STILTerminations object which sets the
//!             Entity type
//!
//!\param   t STILType
//!
//!\return
//!
//--------------------------------------------------------------------------
STILTerminations::STILTerminations(STILEntity::Type t) :
              STILBlock(t),  // Explicit block type (Terminations)
              m_termItemList()
{

  TRACEID("STILTerminations::STILTerminations",SEV_4);

} // end STILTerminations::STILTerminations


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILTerminations object from another STILTerminations
//!
//!\param   arg  STILTerminations object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILTerminations::STILTerminations(const STILTerminations & arg) :
              STILBlock(arg),   // base class
              m_termItemList(arg.m_termItemList)
{

  TRACEID("STILTerminations::STILTerminations[copy]",SEV_4);

} // end STILTerminations::STILTerminations


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILTerminations object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILTerminations::~STILTerminations() {

  TRACEID("STILTerminations::~STILTerminations",SEV_4);

  m_termItemList.clear();

} // end STILTerminations::~STILTerminations


//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator for a STILTerminations object.
//!
//!\param   arg  Source object to assign into this target object
//!
//!\return  (STILTerminations &)
//!
//--------------------------------------------------------------------------
STILTerminations &  STILTerminations::operator=(const STILTerminations & arg) {

  TRACEID("STILTerminations::operator=",SEV_4);

  //! Copy the base class
  STILBlock::operator=(arg);
  m_termItemList = arg.m_termItemList;

  return *this;

} // end STILTerminations::operator=

//--------------------------------------------------------------------------
//!
//!\brief   Clear the Terminations object
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILTerminations::init()  {

  TRACEID("STILTerminations::init",SEV_4);

  m_termItemList.clear();
}

//--------------------------------------------------------------------------
//!
//!\brief   Write the STILTerminations object to a FILE
//!
//!\param   pOutFile       FILE * of output file
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILTerminations::write(FILE * pOutFile, LONG indentation) const {

  TRACEID("STILTerminations::write()",SEV_4);

  //! Iterate through list of termination items
  list<STILTerminationItem>::const_iterator  termination_iter(m_termItemList.begin());

  static char whitespace[] = "";
  fprintf(pOutFile, "%*sTermination { ", indentation, whitespace);

  while (termination_iter != m_termItemList.end() )  {
    (*termination_iter).write(pOutFile);
    termination_iter++;
  }

  fprintf(pOutFile," }\n");

} // end STILTerminations::write

//--------------------------------------------------------------------------
//!
//!\brief   add a Termination to the list of Terminations
//!
//!\param   ti   Item to add
//!
//!\return  (void)
//!
//------------------------------------------------------------------------
void  STILTerminations::addTerminationItem(const STILTerminationItem &ti) {

  TRACEID("STILTerminations::addTerminationItem",SEV_4);

  //! Add the new STILTerminationItem object to the end of the list
  m_termItemList.push_back(ti);

  //! Add a pointer to this new termination item object in the entity list
  //addEntity(m_termItemList.back());

} // end STILTerminations::addTerminationItem

