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

#include "stilvariable.h"         // Variable dcls & defs

#include <list>                   // STL Linked List Interface
#include "stilcomstr.h"

using std::list;



//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILVariable object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILVariable::STILVariable() :
              STILBlock(Variable)
{

  TRACEID("STILVariable::STILVariable",SEV_4);

} // end STILVariable::STILVariable


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILVariable object from another STILVariable
//!
//!\param   arg  STILVariable object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILVariable::STILVariable(const STILVariable & arg) :
              STILBlock(arg)   // base class
{

  TRACEID("STILVariable::STILVariable[copy]",SEV_4);

} // end STILVariable::STILVariable


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILVariable object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILVariable::~STILVariable() {

  TRACEID("STILVariable::~STILVariable",SEV_4);

} // end STILVariable::~STILVariable


//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator for a STILVariable object.
//!
//!\param   arg  Source object to assign into this target object
//!
//!\return  (STILVariable &)
//!
//--------------------------------------------------------------------------
STILVariable &  STILVariable::operator=(const STILVariable & arg) {

  TRACEID("STILVariable::operator=",SEV_4);

  //! Copy the base class
  STILBlock::operator=(arg);

  return *this;

} // end STILVariable::operator=


//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILVariable object
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILVariable::init()  {

  TRACEID("STILVariable::init",SEV_4);

  STILBlock::init(m_type);  // Init base class

} // end STILVariable::init

//--------------------------------------------------------------------------
//!
//!\brief   Write the STILVariable object to a FILE
//!
//!\param   pOutFile       FILE * of output file
//!
//!\return  (void)
//!
//----------------------------------------------------------------------
void  STILVariable::write(FILE * pOutFile, LONG indentation) const {

  TRACEID("STILVariable::write()",SEV_4);

  static char whitespace[] = "";
  fprintf(pOutFile, "%*sVariable  %s ", indentation, whitespace, m_name.c_str());

  STILBlock::write(pOutFile,indentation);

} // end STILVariable::write


