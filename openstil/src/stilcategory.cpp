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
 *     Revision 1.1  2006/01/10 18:53:39  joel1234567
 *     Initial revision
 *
 *
 *****************************************************************************/


#include "stilcom.h"                  // Common macros, typedefs

#include "stilcategory.h"         // Category dcls & defs

#include <list>                   // STL Linked List Interface
#include "stilcomstr.h"

using std::list;



//--------------------------------------------------------------------------
//!
//!\brief  Default Constructor for a STILCategory object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILCategory::STILCategory() :
              STILBlock(Category)
{

  TRACEID("STILCategory::STILCategory",SEV_4);

} // end STILCategory::STILCategory


//--------------------------------------------------------------------------
//!
//!\brief  Constructor a STILCategory object from another STILCategory
//!
//!\param  arg STILCategory object to construct from
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
STILCategory::STILCategory(const STILCategory & arg) :
              STILBlock(arg)   // base class
{

  TRACEID("STILCategory::STILCategory[copy]",SEV_4);

} // end STILCategory::STILCategory


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILCategory object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILCategory::~STILCategory() {

  TRACEID("STILCategory::~STILCategory",SEV_4);

} // end STILCategory::~STILCategory


//--------------------------------------------------------------------------
//!
//!\brief  Assignment operator for a STILCategory object.
//!
//!\param  arg Source object to assign into this target object
//!
//!\return  (STILCategory &)
//!
//--------------------------------------------------------------------------
STILCategory &  STILCategory::operator=(const STILCategory & arg) {

  TRACEID("STILCategory::operator=",SEV_4);

  //! Copy the base class
  STILBlock::operator=(arg);

  return *this;

} // end STILCategory::operator=


void STILCategory::init()  {

  TRACEID("STILCategory::init",SEV_4);

  STILBlock::init(m_type);  // Init base class

} // end STILCategory::init

//--------------------------------------------------------------------------
//!
//!\brief  Write the STILCategory object to a FILE
//!
//!\param  p_fout FILE * of output file
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILCategory::write(FILE * p_fout) const {

  TRACEID("STILCategory::write()",SEV_4);

  ConstIterator   entity_iter = constIterator();  // get an entity iterator for this block

  fprintf(p_fout,"Category %s {\n",m_name.c_str());

  while (entity_iter.isValid()) {
    (*entity_iter).write(p_fout,3);
    entity_iter++;   // iterate to next entry
  } // end while loop over all entities

  fprintf(p_fout,"   } // End Category\n");

} // end STILCategory::write


