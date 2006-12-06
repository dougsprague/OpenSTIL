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


#include "stilcom.h"                // Common macros, typedefs
#include "stilfixed.h"          // STIL Fixed Interface

#include "stilcomstr.h"



//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILFixed object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILFixed::STILFixed() :
               STILVectorBlock(Fixed)
             {

  TRACEID("STILFixed::STILFixed",SEV_4);

} // end STILFixed::STILFixed


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILFixed object from another STILFixed
//!
//!\param   s STILFixed object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILFixed::STILFixed(const STILFixed & s) :
                             STILVectorBlock(s)
                        {

  TRACEID("STILFixed::STILFixed",SEV_4);

} // end STILFixed::STILFixed


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILFixed object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILFixed::~STILFixed() {

  TRACEID("STILFixed::~STILFixed",SEV_4);

} // end STILFixed::~STILFixed


//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator.
//!
//!\param   s Source object to assign this object from
//!
//!\return  (STILFixed &)
//!
//--------------------------------------------------------------------------
STILFixed &  STILFixed::operator=(const STILFixed & s) {

  TRACEID("STILFixed::operator=",SEV_4);

  //! Copy the base class
  STILVectorBlock::operator=(s);

  return *this;

} // end STILFixed::operator=


//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILFixed object
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
void  STILFixed::init() {

  TRACEID("STILFixed::init()",SEV_4);

  //! Init the base class
  STILVectorBlock::init();

} // end STILFixed::init

//--------------------------------------------------------------------------
//!
//!\brief   Write the STILFixed object to a FILE
//!
//!\param   pOutFile       FILE * of output file
//!\param   indentation    Current block indentation
//!
//!\return
//!
//------------------------------------------------------------------------
void  STILFixed::write(FILE * pOutFile, LONG indentation) const {

  TRACEID("STILFixed::write()",SEV_4);

  static char         whitespace[] = "";

  //! Write a label if it exists
  fprintf(pOutFile,"%*s%s",indentation,whitespace,getLabel().c_str());

  //! If we wrote out a label then write out a colon
  if ( (getLabel().length()) > 0)  {
    fprintf(pOutFile,": ");
  }

  //! Write out the "F" keyword
  fprintf(pOutFile,"F ");

  //! Fixed common code to write out block contents
  STILVectorBlock::write(pOutFile);


} // end STILFixed::write

