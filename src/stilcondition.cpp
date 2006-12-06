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


#include "stilcom.h"                // Common macros, typedefs
#include "stilcondition.h"      // STIL Condition Interface

#include "stilcomstr.h"



//--------------------------------------------------------------------------
//!
//!\brief  Default Constructor for a STILCondition object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILCondition::STILCondition() :
               STILVectorBlock(Condition)
             {

  TRACEID("STILCondition::STILCondition",SEV_4);

} // end STILCondition::STILCondition


//--------------------------------------------------------------------------
//!
//!\brief  Constructor a STILCondition object from another STILCondition
//!
//!\param  s  STILCondition object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILCondition::STILCondition(const STILCondition & s) :
                             STILVectorBlock(s)
                        {

  TRACEID("STILCondition::STILCondition",SEV_4);

} // end STILCondition::STILCondition


//--------------------------------------------------------------------------
//!
//!\brief  Destructor for a STILCondition object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILCondition::~STILCondition() {

  TRACEID("STILCondition::~STILCondition",SEV_4);

} // end STILCondition::~STILCondition


//--------------------------------------------------------------------------
//!
//!\brief  Assignment operator.
//!
//!\param  s Source object to assign this object from
//!
//!\return  (STILCondition &)
//!
//--------------------------------------------------------------------------
STILCondition &  STILCondition::operator=(const STILCondition & s) {

  TRACEID("STILCondition::operator=",SEV_4);

  //! Copy the base class
  STILVectorBlock::operator=(s);

  return *this;

} // end STILCondition::operator=


//--------------------------------------------------------------------------
//!
//!\brief  Initialize the STILCondition object
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
void  STILCondition::init() {

  TRACEID("STILCondition::init()",SEV_4);

  //! Init the base class
  STILVectorBlock::init();

} // end STILCondition::init

//--------------------------------------------------------------------------
//!
//!\brief  Write the STILCondition object to a FILE
//!
//!\param  pOutFile FILE * of output file
//!
//!\return
//!
//----------------------------------------------------------------------
void  STILCondition::write(FILE * pOutFile, LONG indentation) const {

  TRACEID("STILCondition::write()",SEV_4);

  static char         whitespace[] = "";

  //! Write a label if it exists
  fprintf(pOutFile,"%*s%s",indentation,whitespace,getLabel().c_str());

  //! If we wrote out a label then write out a colon
  if ( (getLabel().length()) > 0)  {
    fprintf(pOutFile,": ");
  }

  //! Write out the "C" keyword
  fprintf(pOutFile,"C ");

  //! Condition common code to write out block contents
  STILVectorBlock::write(pOutFile);


} // end STILCondition::write

