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


#include "stilcom.h"            // Common macros, typedefs
#include "stilmacrodef.h"   // STIL MacroDef Interface

#include "stilcomstr.h"



//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILMacroDef object.
//!
//!\param     None
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
STILMacroDef::STILMacroDef() :
               STILPatternBlock(MacroDef)
             {

  TRACEID("STILMacroDef::STILMacroDef",SEV_4);

} // end STILMacroDef::STILMacroDef


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILMacroDef object from another STILMacroDef
//!
//!\param     1. (const STILMacroDef &) - STILMacroDef object to construct from
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
STILMacroDef::STILMacroDef(const STILMacroDef & s) :
                            STILPatternBlock(s)
                        {

  TRACEID("STILMacroDef::STILMacroDef",SEV_4);

} // end STILMacroDef::STILMacroDef


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILMacroDef object.
//!
//!\param     None
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
STILMacroDef::~STILMacroDef() {

  TRACEID("STILMacroDef::~STILMacroDef",SEV_4);

} // end STILMacroDef::~STILMacroDef


//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator.
//!
//!\param     1 - Source object to assign this object from
//!
//!\return  (STILMacroDef &)
//!
//--------------------------------------------------------------------------
STILMacroDef &  STILMacroDef::operator=(const STILMacroDef & s) {

  TRACEID("STILMacroDef::operator=",SEV_4);

  //! Assign the base class
  STILPatternBlock::operator=(s);

  return *this;

} // end STILMacroDef::operator=


//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILMacroDef object
//!
//!\param     None
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILMacroDef::init() {

  TRACEID("STILMacroDef::init()",SEV_4);

  //! Init the base class
  STILPatternBlock::init();

} // end STILMacroDef::init


//--------------------------------------------------------------------------
//!
//!\brief   Write the STILMacroDef object to a FILE
//!
//!\param   p_fout       FILE * of output file
//!\param   indentation  Current block indent in the output file
//!
//!\return  (void)
//!
//----------------------------------------------------------------------
void  STILMacroDef::write(FILE * p_fout, LONG indentation) const {

  TRACEID("STILMacroDef::write()",SEV_4);

  //! Write top of MacroDef block
  fprintf(p_fout, "%*s%s",indentation, " ", m_name.c_str());

  //! Write out common pattern block contents
  STILPatternBlock::write(p_fout,indentation+2);

} // end STILMacroDef::write

