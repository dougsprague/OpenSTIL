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
#include "stilpattern.h"   // STIL Pattern Interface

#include "stilcomstr.h"



//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILPattern object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILPattern::STILPattern() :
               STILPatternBlock(Pattern),
               m_timeUnit(""),
               m_parserBlocked(false),
               m_flush(false)
             {

  TRACEID("STILPattern::STILPattern",SEV_4);

} // end STILPattern::STILPattern


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILPattern object from another STILPattern
//!
//!\param   s STILPattern object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILPattern::STILPattern(const STILPattern & s) :
                            STILPatternBlock(s),
                            m_timeUnit(s.m_timeUnit),
                            m_parserBlocked(s.m_parserBlocked),
                            m_flush(s.m_flush)
                        {

  TRACEID("STILPattern::STILPattern",SEV_4);

} // end STILPattern::STILPattern


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILPattern object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILPattern::~STILPattern() {

  TRACEID("STILPattern::~STILPattern",SEV_4);

} // end STILPattern::~STILPattern


//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator.
//!
//!\param   s Source object to assign this object from
//!
//!\return  (STILPattern &)
//!
//--------------------------------------------------------------------------
STILPattern &  STILPattern::operator=(const STILPattern & s) {

  TRACEID("STILPattern::operator=",SEV_4);

  //! Assign the base class
  STILPatternBlock::operator=(s);

  //! Assign members
  m_timeUnit       = s.m_timeUnit;
  m_parserBlocked = s.m_parserBlocked;
  m_flush          = s.m_flush;

  return *this;

} // end STILPattern::operator=


//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILPattern object
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILPattern::init() {

  TRACEID("STILPattern::init()",SEV_4);

  //! Init the base class
  STILPatternBlock::init();

  //! Init the members
  m_timeUnit       = "";
  m_parserBlocked = false;
  m_flush          = false;

} // end STILPattern::init


//--------------------------------------------------------------------------
//!
//!\brief   Write the STILPattern object to a FILE
//!
//!\param   pOutFile       FILE * of output file
//!\param   indentation  Current block indent in the output file
//!
//!\return  (void)
//!
//----------------------------------------------------------------------
void  STILPattern::write(FILE * pOutFile, LONG indentation) const {

  TRACEID("STILPattern::write()",SEV_4);

  static char whitespace[] = "";
  fprintf(pOutFile, "%*sPattern  %s ", indentation, whitespace, m_name.c_str());

  STILBlock::write(pOutFile,indentation);

} // end STILPattern::write

