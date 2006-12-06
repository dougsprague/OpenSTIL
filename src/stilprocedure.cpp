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


#include "stilcom.h"             // Common macros, typedefs
#include "stilprocedure.h"   // STIL Procedure Interface

#include "stilcomstr.h"



//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILProcedure object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILProcedure::STILProcedure() :
               STILPatternBlock(Procedure)
             {

  TRACEID("STILProcedure::STILProcedure",SEV_4);

} // end STILProcedure::STILProcedure


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILProcedure object from another STILProcedure
//!
//!\param   s STILProcedure object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILProcedure::STILProcedure(const STILProcedure & s) :
                            STILPatternBlock(s)
                        {

  TRACEID("STILProcedure::STILProcedure",SEV_4);

} // end STILProcedure::STILProcedure


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILProcedure object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILProcedure::~STILProcedure() {

  TRACEID("STILProcedure::~STILProcedure",SEV_4);

} // end STILProcedure::~STILProcedure


//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator.
//!
//!\param   s Source object to assign this object from
//!
//!\return  (STILProcedure &)
//!
//--------------------------------------------------------------------------
STILProcedure &  STILProcedure::operator=(const STILProcedure & s) {

  TRACEID("STILProcedure::operator=",SEV_4);

  //! Assign the base class
  STILPatternBlock::operator=(s);

  return *this;

} // end STILProcedure::operator=


//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILProcedure object
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILProcedure::init() {

  TRACEID("STILProcedure::init()",SEV_4);

  //! Init the base class
  STILPatternBlock::init();

} // end STILProcedure::init


//--------------------------------------------------------------------------
//!
//!\brief   Write the STILProcedure object to a FILE
//!
//!\param   pOutFile       FILE * of output file
//!
//!\return  (void)
//!
//----------------------------------------------------------------------
void  STILProcedure::write(FILE * pOutFile, LONG indentation) const {

  TRACEID("STILProcedure::write()",SEV_4);

  //! Write top of Procedure block
  fprintf(pOutFile, "%*s%s ",indentation," ",m_name.c_str());

  //! Write out common pattern block contents
  STILBlock::write(pOutFile,indentation);

} // end STILProcedure::write

