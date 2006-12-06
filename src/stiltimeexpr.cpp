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


//#includes ...
#include "stiltimeexpr.h"

#include "stilcomstr.h"



//-----------------------------------------------------------------------------
//!
//!\brief  Default constructor
//!
//!\param
//!
//!\return
//!
//-----------------------------------------------------------------------------
STILTimeExpr::STILTimeExpr()
:        m_snum(),
         m_text("")
{
  TRACEID("STILTimeExpr::STILTimeExpr(default)",SEV_4);

}

//-----------------------------------------------------------------------------
//!
//!\brief  Construct a STILTimeExpr object from another TimeExpr obj
//!
//!\param  te Source timeexpr to construct from
//!
//!\return
//!
//-----------------------------------------------------------------------------
STILTimeExpr::STILTimeExpr(const STILTimeExpr & te)
:        m_snum(te.m_snum),
         m_text(te.m_text)
{
  TRACEID("STILTimeExpr::STILTimeExpr(copy ctor)",SEV_4);

}

//-----------------------------------------------------------------------------
//!
//!\brief  Destructor
//!
//!\param
//!
//!\return
//!
//-----------------------------------------------------------------------------
STILTimeExpr::~STILTimeExpr()
{
  TRACEID("STILTimeExpr::~STILTimeExpr",SEV_4);
}

//-----------------------------------------------------------------------------
//!
//!\brief  Equals operator
//!
//!\param  te (const STILTimeExpr&)
//!
//!\return  (STILTimeExpr&)
//!
//-----------------------------------------------------------------------------
STILTimeExpr & STILTimeExpr::operator=(const STILTimeExpr & te)
{
  TRACEID("STILTimeExpr::operator=",SEV_4);

  //! Copy the number & units & text
  m_snum = te.m_snum;
  m_text = te.m_text;

  return (*this);
}

//-----------------------------------------------------------------------------
//!
//!\brief  Initialize the time expr obj
//!
//!\param
//!
//!\return  (void)
//!
//-----------------------------------------------------------------------------
void STILTimeExpr::init(void)
{
  TRACEID("STILTimeExpr::init",SEV_4);

  m_text = "";
  m_snum.init();
}

//-----------------------------------------------------------------------------
//!
//!\brief  Add an operator to this expression
//!
//!\param  op The op to add
//!
//!\return  (void)
//!
//-----------------------------------------------------------------------------
void STILTimeExpr::addOp(const Operator op)
{
  TRACEID("STILTimeExpr::addOp",SEV_4);

  MSG(SEV_W,("Stubbed- for now time expressions can only handle one STILNumber"));
}

//-----------------------------------------------------------------------------
//!
//!\brief  Add an Id to this expression
//!
//!\param  id  The id to add
//!
//!\return  (void)
//!
//-----------------------------------------------------------------------------
void STILTimeExpr::addId(const sstring id)
{
  TRACEID("STILTimeExpr::addId",SEV_4);

  MSG(SEV_W,("Stubbed- for now time expressions can only handle one STILNumber"));
}

//-----------------------------------------------------------------------------
//!
//!\brief  add a STILNumber (Engineering expression) to this expression|
//!
//!\param  num The number to add (ie "5.0ns" or "6e-7s")
//!
//!\return  (void)
//!
//-----------------------------------------------------------------------------
void STILTimeExpr::addNumber(const STILNumber & num)
{
  TRACEID("STILTimeExpr::addNumber",SEV_4);

  if (m_text.size() == 0) {
    m_snum = num;
    m_text = m_snum.getText();
  }
  else { MSG(SEV_W,("Stubbed- for now time expressions can only handle one STILNumber\n"
           "     Stored number:%s\n"
           "     New number:%s\n",
           m_text.c_str(),
           num.getText().c_str() ));

  }
}

//-----------------------------------------------------------------------------
//!
//!\brief  Output this TimeExpr to a file
//!
//!\param   pOutFile       FILE * of output file
//!
//!\return  (void)
//!
//-----------------------------------------------------------------------------
void STILTimeExpr::write(FILE* pOutFile, LONG indentation) const
{
  TRACEID("STILTimeExpr::write",SEV_4);

  fprintf(pOutFile," %s ",m_text.c_str() );

}
