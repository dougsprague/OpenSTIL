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


#include "stilcom.h"                  // Common macros, typedefs

#include "stilselector.h"      // Selector dcls & defs

#include <list>                   // STL Linked List Interface
#include "stilcomstr.h"

using std::list;



//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILSelector object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSelector::STILSelector() :
              STILBlock(Selector)
{

  TRACEID("STILSelector::STILSelector",SEV_4);

} // end STILSelector::STILSelector


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILSelector object from another STILSelector
//!
//!\param   arg  STILSelector object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSelector::STILSelector(const STILSelector & arg) :
              STILBlock(arg)   // base class
{

  TRACEID("STILSelector::STILSelector[copy]",SEV_4);

} // end STILSelector::STILSelector


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILSelector object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSelector::~STILSelector() {

  TRACEID("STILSelector::~STILSelector",SEV_4);

} // end STILSelector::~STILSelector


//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator for a STILSelector object.
//!
//!\param   arg  Source object to assign into this target object
//!
//!\return  (STILSelector &)
//!
//--------------------------------------------------------------------------
STILSelector &  STILSelector::operator=(const STILSelector & arg) {

  TRACEID("STILSelector::operator=",SEV_4);

  //! Copy the base class
  STILBlock::operator=(arg);

  return *this;

} // end STILSelector::operator=


//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILSelector object
//!
//!\param   name The name of the item
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILSelector::init(const sstring& name) {

  TRACEID("STILSelector::init",SEV_4);

  STILBlock::init(m_type); // Init base class

  // Store the Selector domain name in this entity block
  STILEntity::setName(name);

} // end STILSelector::init


//--------------------------------------------------------------------------
//!
//!\brief   Write the STILSelector object to a FILE
//!
//!\param   p_fout       FILE * of output file
//!
//!\return  (void)
//!
//------------------------------------------------------------------------
void  STILSelector::write(FILE * p_fout) const {

  TRACEID("STILSelector::write()",SEV_4);

  ConstIterator   entity_iter = constIterator();  // get an entity iterator for this block

  fprintf(p_fout,"Selector %s {\n",m_value.c_str());

  while (entity_iter.isValid()) {
    (*entity_iter).write(p_fout,3);
    entity_iter++;   // iterate to next entry
  } // end while loop over all entities

  fprintf(p_fout,"   } // End Selector\n");

} // end STILSelector::write


