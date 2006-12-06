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


#include "stilcom.h"               // Common macros, typedefs
#include "stilshift.h"         // STIL Shift Interface

#include "stilcomstr.h"



//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILShift object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILShift::STILShift() :
               STILPatternBlock(Shift),
               m_count(0)
             {

  TRACEID("STILShift::STILShift",SEV_4);

} // end STILShift::STILShift


//--------------------------------------------------------------------------
//!
//!\brief   Constructor from some given entity type
//!
//!\param   t STILType
//!
//!\return
//!
//--------------------------------------------------------------------------
STILShift::STILShift(Type t) :
               STILPatternBlock(t),
               m_count (0)
               {

  TRACEID("STILShift::STILShift(Type)",SEV_4);

} // end STILShift::STILShift


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILShift object from another STILShift
//!
//!\param   s  STILShift object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILShift::STILShift(const STILShift & s) :
                                   STILPatternBlock(s),
                                   m_count(s.m_count)
                                  {

  TRACEID("STILShift::STILShift",SEV_4);

} // end STILShift::STILShift

//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILShift object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILShift::~STILShift() {

  TRACEID("STILShift::~STILShift",SEV_4);

  //need a delete for the STILShift

} // end STILShift::~STILShift

//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator.
//!
//!\param   s Source object to assign this object from
//!
//!\return  (STILShift &)
//!
//--------------------------------------------------------------------------
STILShift &  STILShift::operator=(const STILShift & s) {

  TRACEID("STILShift::operator=",SEV_4);

  //! Copy the base class
  STILPatternBlock::operator=(s);

  //! Assign members
  m_count = s.m_count;

  return *this;

} // end STILShift::operator=

//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILShift object
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILShift::init() {

  TRACEID("STILShift::init()",SEV_4);

  setType(Shift);
  //! Init the base class
  STILPatternBlock::init();

} // end STILShift::init

//--------------------------------------------------------------------------
//!
//!\brief  Write the STILShift object to a FILE
//!
//!\param   pOutFile       FILE * of output file
//!\param   indentation  Current block indent in the output file
//!
//!\return  (void)
//!
//----------------------------------------------------------------------
void  STILShift::write(FILE * pOutFile, LONG indentation) const {

  TRACEID("STILShift::write()",SEV_4);

  static char         whitespace[] = "";

  //! Write a label if it exists
  fprintf(pOutFile,"%*s%s",indentation,whitespace,getLabel().c_str());

  //! If label exists then output the colon
  if ( (getLabel().length()) > 0)  {
    fprintf(pOutFile, ": ");
  }

  //! Write top of Shift constuct
  fprintf(pOutFile, "Shift ");

  //! Write out common pattern block contents
  STILBlock::write(pOutFile,indentation);

} // end STILShift::write

