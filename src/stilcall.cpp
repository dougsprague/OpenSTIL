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


#include "stilcom.h"           // Common macros, typedefs
#include "stilcall.h"      // STIL Call Interface

#include "stilcomstr.h"


//--------------------------------------------------------------------------
//!
//!\brief  Default Constructor for a STILCall object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILCall::STILCall() :
               STILVectorBlock(Call)
             {

  TRACEID("STILCall::STILCall",SEV_4);

} // end STILCall::STILCall


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILCall object from another STILCall
//!
//!\param   s STILCall object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILCall::STILCall(const STILCall & s) :
                             STILVectorBlock(s)
                        {

  TRACEID("STILCall::STILCall",SEV_4);

} // end STILCall::STILCall


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILCall object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILCall::~STILCall() {

  TRACEID("STILCall::~STILCall",SEV_4);

} // end STILCall::~STILCall


//--------------------------------------------------------------------------
//!
//!\brief  Assignment operator.
//!
//!\param  s Source object to assign this object from
//!
//!\return (STILCall &)
//!
//--------------------------------------------------------------------------
STILCall &  STILCall::operator=(const STILCall & s) {

  TRACEID("STILCall::operator=",SEV_4);

  //! Copy the base class
  STILVectorBlock::operator=(s);

  return *this;

} // end STILCall::operator=


//--------------------------------------------------------------------------
//!
//!\brief  Initialize the STILCall object
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
void  STILCall::init() {

  TRACEID("STILCall::init()",SEV_4);

  //! Init the base class
  STILVectorBlock::init();

} // end STILCall::init

//--------------------------------------------------------------------------
//!
//!\brief  Write the STILCall object to a FILE
//!
//!\param  pOutFile    FILE * to the output file
//!\param  indentation The indent for the block to write out
//!
//!\return  (void)
//!
//----------------------------------------------------------------------
void  STILCall::write(FILE * pOutFile, LONG indentation) const {

  TRACEID("STILCall::write()",SEV_4);

  static char         whitespace[] = "";

  //! If we wrote out a label then write out a colon
  if ( (getLabel().length()) > 0)  {
    //! Write a label if it exists
    fprintf(pOutFile,"%*s%s: Call %s",indentation,whitespace,getLabel().c_str(), getName().c_str() );
  }
  else {
    //! Just write out the "Call" keyword
    fprintf(pOutFile,"%*sCall %s", indentation, " ", getName().c_str());
  }

  //! Call common code to write out block contents
  STILVectorBlock::write(pOutFile, indentation);


} // end STILCall::write

