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


#include "stilcom.h"           // Common macros, typedefs
#include "stilvector.h"    // STIL Vector Interface

#include "stilcomstr.h"



//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILVector object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILVector::STILVector() :
               STILVectorBlock(Vector)
             {

  TRACEID("STILVector::STILVector",SEV_4);

} // end STILVector::STILVector


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILVector object from another STILVector
//!
//!\param   s  STILVector object to construct from
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
STILVector::STILVector(const STILVector & s) :
                             STILVectorBlock(s)
                        {

  TRACEID("STILVector::STILVector",SEV_4);

} // end STILVector::STILVector


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILVector object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILVector::~STILVector() {

  TRACEID("STILVector::~STILVector",SEV_4);

} // end STILVector::~STILVector


//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator.
//!
//!\param   s  Source object to assign this object from
//!
//!\return  (STILVector &)
//!
//--------------------------------------------------------------------------
STILVector &  STILVector::operator=(const STILVector & s) {

  TRACEID("STILVector::operator=",SEV_4);

  //! Copy the base class
  STILVectorBlock::operator=(s);

  return *this;

} // end STILVector::operator=


//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILVector object
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILVector::init() {

  TRACEID("STILVector::init()",SEV_4);

  //! Init the base class
  STILVectorBlock::init();

} // end STILVector::init

//--------------------------------------------------------------------------
//!
//!\brief   Write the STILVector object to a FILE
//!
//!\param   pOutFile       FILE * of output file
//!\param   indentation  Current block indent in the output file
//!
//!\return  (void)
//!
//----------------------------------------------------------------------
void  STILVector::write(FILE * pOutFile, LONG indentation) const {

  TRACEID("STILVector::write()",SEV_4);

  static char         whitespace[] = "";

  //! Write a label if it exists
  fprintf(pOutFile,"%*s%s",indentation,whitespace,getLabel().c_str());

  //! If we wrote out a label then write out a colon
  if ( (getLabel().length()) > 0)  {
    fprintf(pOutFile,": ");
  }

  //! Write out the "V" keyword
  fprintf(pOutFile,"V ");

  //! Call vectorblock code (rather than plain old stilblock code)
  //!  to write out block contents all on a single line.
  STILVectorBlock::write(pOutFile);


} // end STILVector::write

