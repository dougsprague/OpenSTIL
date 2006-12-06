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
#include "stilmacro.h"     // STIL Macro Interface

#include "stilcomstr.h"



//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILMacro object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILMacro::STILMacro() :
               STILVectorBlock(Macro)
             {

  TRACEID("STILMacro::STILMacro",SEV_4);

} // end STILMacro::STILMacro


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILMacro object from another STILMacro
//!
//!\param   s STILMacro object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILMacro::STILMacro(const STILMacro & s) :
                             STILVectorBlock(s)
                        {

  TRACEID("STILMacro::STILMacro",SEV_4);

} // end STILMacro::STILMacro


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILMacro object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILMacro::~STILMacro() {

  TRACEID("STILMacro::~STILMacro",SEV_4);

} // end STILMacro::~STILMacro


//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator.
//!
//!\param   s Source object to assign this object from
//!
//!\return  (STILMacro &)
//!
//--------------------------------------------------------------------------
STILMacro &  STILMacro::operator=(const STILMacro & s) {

  TRACEID("STILMacro::operator=",SEV_4);

  //! Copy the base class
  STILVectorBlock::operator=(s);

  return *this;

} // end STILMacro::operator=


//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILMacro object
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
void  STILMacro::init() {

  TRACEID("STILMacro::init()",SEV_4);

  //! Init the base class
  STILVectorBlock::init();

} // end STILMacro::init

//--------------------------------------------------------------------------
//!
//!\brief   Write the STILMacro object to a FILE
//!
//!\param   pOutFile       FILE * of output file
//!\param   indentation    Current block indent in the output file
//!
//!\return  (void)
//!
//----------------------------------------------------------------------
void  STILMacro::write(FILE * pOutFile, LONG indentation) const {

  TRACEID("STILMacro::write()",SEV_4);

  static char         whitespace[] = "";

  //! If we wrote out a label then write out a colon
  if ( (getLabel().length()) > 0)  {
    //! Write a label if it exists
    fprintf(pOutFile,"%*s%s: Macro %s",indentation,whitespace,getLabel().c_str(), getName().c_str() );
  }
  else {
    //! Just write out the "Call" keyword
    fprintf(pOutFile,"%*sMacro %s", indentation, " ", getName().c_str());
  }

  //! Macro common code to write out block contents
  STILVectorBlock::write(pOutFile, indentation);


} // end STILMacro::write

