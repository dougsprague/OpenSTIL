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


#include "stilcom.h"           // Common macros, typedefs
#include "stilhistory.h"   // STIL History Interface

#include "stilcomstr.h"



//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILHistory object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILHistory::STILHistory() :
               STILBlock(History)
             {

  TRACEID("STILHistory::STILHistory",SEV_4);

} // end STILHistory::STILHistory


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILHistory object from another STILHistory
//!
//!\param   h  STILHistory object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILHistory::STILHistory(const STILHistory & h) :
                         STILBlock(h) {

  TRACEID("STILHistory::STILHistory",SEV_4);

} // end STILHistory::STILHistory


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILHistory object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILHistory::~STILHistory() {

  TRACEID("STILHistory::~STILHistory",SEV_4);

} // end STILHistory::~STILHistory


//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator for a STILHistory object.
//!
//!\param   h Source object to assign into this target object
//!
//!\return  (StilHistory &)
//!
//--------------------------------------------------------------------------
STILHistory &  STILHistory::operator=(const STILHistory & h) {

  TRACEID("STILHistory::operator=(const STILHistory &)",SEV_4);

  //! Copy the base class
  STILBlock::operator=(h);

  return *this;

} // end STILHistory::operator=


//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILHistory object
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILHistory::init() {

  TRACEID("STILHistory::init()",SEV_4);

  STILBlock::init(m_type);  // Init the base class

} // end STILHistory::init


//--------------------------------------------------------------------------
//!
//!\brief   Write the STILHistory object to a FILE
//!
//!\param   p_fout FILE * of output file
//!
//!\return  (void)
//!
//------------------------------------------------------------------------
void  STILHistory::write(FILE * p_fout) const {

  TRACEID("STILHistory::write()",SEV_4);

  ConstIterator entity_iter;

  entity_iter = constIterator();  // get an entity iterator for this block

  bool printed_first_entry(false);

  //! Write "History" data
  while (entity_iter.isValid()) {

    if (!printed_first_entry) {
      fprintf(p_fout,"  History {\n");
      printed_first_entry = true;
    }

    (*entity_iter).write(p_fout,4);

    entity_iter++;   // iterate to next entry
  }

  if (printed_first_entry) {
    fprintf(p_fout,"  } // End History\n");
  }

} // end STILHistory::write

