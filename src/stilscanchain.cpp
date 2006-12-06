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
//!\param   pOutFile       FILE * of output file
//!
//!\return  (void)
//!
//------------------------------------------------------------------------
void STILScanChain::write(FILE * pOutFile, LONG indentation) const
{
  TRACEID("STILScanChain::write",SEV_4);

  // * Implementation note:
  // We may want to make a call to addEntity() when each of the values below is
  //  set. Then, we could use an iterator here to preserve
  //  the order of the statements in the output as they appeared in the input.
  //  (check the grammar- is the order fixed??)
  // For now, just keep it this way unless the change is needed.

  fprintf(pOutFile,"%*sScanChain %s {\n",indentation, " ", m_name.c_str());

  fprintf(pOutFile,"%*sScanLength %d;\n",indentation+2," ",m_scanLen);
  if (m_scanOutLen != -1)      fprintf(pOutFile,"%*sScanOutLength %d;\n",indentation+2," ",m_scanOutLen);
  if (m_scanCells.getText() != "")        fprintf(pOutFile,"%*sScanCells %s;\n",indentation+2," ",m_scanCells.getText().c_str());
  if (m_scanIn != "")           fprintf(pOutFile,"%*sScanIn %s;\n",indentation+2," ",m_scanIn.c_str());
  if (m_scanOut != "")          fprintf(pOutFile,"%*sScanOut %s;\n",indentation+2," ",m_scanOut.c_str());
  if (m_scanMasterClk.getText() != "")   fprintf(pOutFile,"%*sScanMasterClock %s;\n",indentation+2," ",m_scanMasterClk.getText().c_str());
  if (m_scanSlaveClk.getText() != "")    fprintf(pOutFile,"%*sScanSlaveClock %s;\n",indentation+2," ",m_scanSlaveClk.getText().c_str());
  if (m_scanInv != -1)           fprintf(pOutFile,"%*sScanInversion %d;\n",indentation+2," ",m_scanInv);

  fprintf(pOutFile,"%*s} // End ScanChain\n", indentation, " ");

}


