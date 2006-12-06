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
#include "stilloop.h"          // STIL Loop Interface

#include "stilcomstr.h"



//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILLoop object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILLoop::STILLoop() :
               STILPatternBlock(Loop),
               m_count(0)
             {

  TRACEID("STILLoop::STILLoop",SEV_4);

} // end STILLoop::STILLoop


//--------------------------------------------------------------------------
//!
//!\brief   Constructor from some given entity type
//!
//!\param   t STILType of loop entity
//!
//!\return
//!
//--------------------------------------------------------------------------
STILLoop::STILLoop(Type t) :
               STILPatternBlock(t),
               m_count (0)
               {

  TRACEID("STILLoop::STILLoop(Type)",SEV_4);

} // end STILLoop::STILLoop


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILLoop object from another STILLoop
//!
//!\param   l STILLoop object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILLoop::STILLoop(const STILLoop & l) :
                                   STILPatternBlock(l),
                                   m_count(l.m_count)
                                  {

  TRACEID("STILLoop::STILLoop",SEV_4);

} // end STILLoop::STILLoop

//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILLoop object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILLoop::~STILLoop() {

  TRACEID("STILLoop::~STILLoop",SEV_4);

  //need a delete for the STILLoop

} // end STILLoop::~STILLoop

//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator.
//!
//!\param   s Source object to assign this object from
//!
//!\return  (STILLoop &)
//!
//--------------------------------------------------------------------------
STILLoop &  STILLoop::operator=(const STILLoop & s) {

  TRACEID("STILLoop::operator=",SEV_4);

  //! Copy the base class
  STILPatternBlock::operator=(s);

  //! Assign members
  m_count = s.m_count;

  return *this;

} // end STILLoop::operator=

//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILLoop object
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILLoop::init() {

  TRACEID("STILLoop::init()",SEV_4);

  setType(Loop);
  //! Init the base class
  STILPatternBlock::init();

} // end STILLoop::init

//--------------------------------------------------------------------------
//!
//!\brief   Write the STILLoop object to a FILE
//!
//!\param   pOutFile      FILE * of output file
//!\param   indentation   Indent of current STIL block in output file
//!
//!\return  (void)
//!
//------------------------------------------------------------------------
void  STILLoop::write(FILE * pOutFile, LONG indentation) const {

  TRACEID("STILLoop::write()",SEV_4);

  static char         whitespace[] = "";

  //! Write a label if it exists
  fprintf(pOutFile,"%*s%s",indentation,whitespace,getLabel().c_str());

  //! If label exists then output the colon
  if ( (getLabel().length()) > 0)  {
    fprintf(pOutFile, ": ");
  }

  //! Write top of Loop constuct
  fprintf(pOutFile, "Loop %d {\n",m_count);

  //! Write out common pattern block contents
  STILBlock::write(pOutFile,indentation);

} // end STILLoop::write

