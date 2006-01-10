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
#include "stilsignalgroup.h"   // STIL SignalGroup Interface

#include "stilcomstr.h"


//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILSignalGroup object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSignalGroup::STILSignalGroup() :
               STILSignalBlock(SignalGroup),
               m_sigRefExpr()
             {

  TRACEID("STILSignalGroup::STILSignalGroup",SEV_4);

} // end STILSignalGroup::STILSignalGroup


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILSignalGroup object from another STILSignalGroup
//!
//!\param   s  STILSignalGroup object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSignalGroup::STILSignalGroup(const STILSignalGroup & s) :
                                   STILSignalBlock(s),
                                   m_sigRefExpr(s.m_sigRefExpr)
                               {

  TRACEID("STILSignalGroup::STILSignalGroup",SEV_4);

} // end STILSignalGroup::STILSignalGroup


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILSignalGroup object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSignalGroup::~STILSignalGroup() {

  TRACEID("STILSignalGroup::~STILSignalGroup",SEV_4);

} // end STILSignalGroup::~STILSignalGroup


//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator.
//!
//!\param   s  Source object to assign this object from
//!
//!\return  (STILSignalGroup &)
//!
//--------------------------------------------------------------------------
STILSignalGroup &  STILSignalGroup::operator=(const STILSignalGroup & s) {

  TRACEID("STILSignalGroup::operator=",SEV_4);

  //! Copy the base class
  STILSignalBlock::operator=(s);

  //! Copy data members
  m_sigRefExpr = s.m_sigRefExpr;
  m_base        = s.m_base;

  return *this;

} // end STILSignalGroup::operator=


//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILSignalGroup object
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILSignalGroup::init() {

  TRACEID("STILSignalGroup::init()",SEV_4);

  STILSignalBlock::init(); // Init base class

  m_sigRefExpr.init();
  m_base = UndefinedBase;

} // end STILSignalGroup::init


//--------------------------------------------------------------------------
//!
//!\brief   Write the STILSignalGroup object to a FILE
//!
//!\param   p_fout       FILE * of output file
//!
//!\return  (void)
//!
//--------------------------------------------------------------------
void  STILSignalGroup::write(FILE * p_fout) {

  TRACEID("STILSignalGroup::write()",SEV_4);

  //! Write signalgroup information
  fprintf(p_fout,"  %s = ",m_name.c_str());
  m_sigRefExpr.write(p_fout);

  if (m_base != UndefinedBase) {
    fprintf(p_fout,"  { Base %s %s; } ",convertBase(m_base).c_str(), m_baseWFCS.getValue().c_str() );
  }

  STILSignalBlock::write(p_fout);

} // end STILSignalGroup::write


