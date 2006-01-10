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

#include "stilcom.h"                  // Common macros, typedefs

#include "stilscanchain.h"   // ScanChain dcls & defs

#include "stilcomstr.h"



//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILScanChain object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILScanChain::STILScanChain()
: STILBlock(ScanChain),
  m_scanLen(-1),
  m_scanOutLen(-1),
  m_scanCells(),
  m_scanIn(""),
  m_scanOut(""),
  m_scanMasterClk(),
  m_scanSlaveClk(),
  m_scanInv(-1)
{
  TRACEID("STILScanChain::STILScanChain",SEV_4);

}

//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILScanChain object from another STILScanChain
//!
//!\param   ss  STILScanChain object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILScanChain::STILScanChain(const   STILScanChain &ss)
: STILBlock(ss),   // base class
  m_scanLen(ss.m_scanLen),
  m_scanOutLen(ss.m_scanOutLen),
  m_scanCells(ss.m_scanCells),
  m_scanIn(ss.m_scanIn),
  m_scanOut(ss.m_scanOut),
  m_scanMasterClk(ss.m_scanMasterClk),
  m_scanSlaveClk(ss.m_scanSlaveClk),
  m_scanInv(ss.m_scanInv)
{
  TRACEID("STILScanChain::STILScanChain(copy ctor)",SEV_4);

}

//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILScanChain object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILScanChain::~STILScanChain()
{
  TRACEID("STILScanChain::~STILScanChain",SEV_4);

}

//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator for a STILScanChain object.
//!
//!\param   ss Source object to assign into this target object
//!
//!\return  (STILScanChain &)
//!
//--------------------------------------------------------------------------
STILScanChain & STILScanChain::operator=(const STILScanChain &ss)
{
  TRACEID("STILScanChain::operator=",SEV_4);

  //! Copy the base class
  STILBlock::operator=(ss);

  //! Copy the members
  m_scanLen = ss.m_scanLen;
  m_scanOutLen = ss.m_scanOutLen;
  m_scanCells = ss.m_scanCells;
  m_scanIn = ss.m_scanIn;
  m_scanOut = ss.m_scanOut;
  m_scanMasterClk = ss.m_scanMasterClk;
  m_scanSlaveClk = ss.m_scanSlaveClk;
  m_scanInv = ss.m_scanInv;

  return *this;

}

//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILScanChain object
//!
//!\param   domain The name of the item
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILScanChain::init(const sstring& domain)
{
  TRACEID("STILScanChain::init",SEV_4);

  STILBlock::init(m_type); // Init base class

  // Store the ScanChain domain name in this entity block
  STILEntity::setName(domain);

  m_scanLen = -1;
  m_scanOutLen = -1;
  m_scanCells.init();
  m_scanIn = "";
  m_scanOut = "";
  m_scanMasterClk.init();
  m_scanSlaveClk.init();
  m_scanInv = -1;
}

//--------------------------------------------------------------------------
//!
//!\brief   Write the STILScanChain object to a FILE
//!
//!\param   p_fout       FILE * of output file
//!
//!\return  (void)
//!
//------------------------------------------------------------------------
void STILScanChain::write(FILE * p_fout) const
{
  TRACEID("STILScanChain::write",SEV_4);

  fprintf(p_fout,"  ScanChain %s {\n",m_name.c_str());

  fprintf(p_fout,"    ScanLength %d;\n",m_scanLen);
  if (m_scanOutLen != -1)      fprintf(p_fout,"    ScanOutLength %d;\n",m_scanOutLen);
  if (m_scanCells.getText() != "")        fprintf(p_fout,"    ScanCells %s;\n",m_scanCells.getText().c_str());
  if (m_scanIn != "")           fprintf(p_fout,"    ScanIn %s;\n",m_scanIn.c_str());
  if (m_scanOut != "")          fprintf(p_fout,"    ScanOut %s;\n",m_scanOut.c_str());
  if (m_scanMasterClk.getText() != "")   fprintf(p_fout,"    ScanMasterClock %s;\n",m_scanMasterClk.getText().c_str());
  if (m_scanSlaveClk.getText() != "")    fprintf(p_fout,"    ScanSlaveClock %s;\n",m_scanSlaveClk.getText().c_str());
  if (m_scanInv != -1)           fprintf(p_fout,"    ScanInversion %d;\n",m_scanInv);

  fprintf(p_fout,"   } // End ScanChain\n");

}


