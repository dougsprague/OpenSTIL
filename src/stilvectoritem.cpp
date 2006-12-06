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
 *     $Log: stilvectoritem.cpp,v $
 *     Revision 1.1.1.1  2006/01/10 18:53:41  joel1234567
 *     Initial checkin
 *
 *
 *****************************************************************************/


#include "stilcom.h"               // Common macros, typedefs
#include "stilvectoritem.h"    // STIL VectorItem Interface

#include "stilcomstr.h"


// The max number of WFC's that we should write in a row before breaking the
//  token up.
#define MAX_VECTOR_WFCS_LEN    1000


//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILVectorItem object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILVectorItem::STILVectorItem() :
               STILBlock(VectorItem),
               m_sigRefExpr()
{

  TRACEID("STILVectorItem::STILVectorItem",SEV_4);

  m_WFCS.setValue("");

} // end STILVectorItem::STILVectorItem


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILVectorItem object from another STILVectorItem
//!
//!\param   s  STILVectorItem object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILVectorItem::STILVectorItem(const STILVectorItem & s) :
                            STILBlock(s),
                            m_sigRefExpr(s.m_sigRefExpr),
                            m_WFCS(s.m_WFCS)
                        {

  TRACEID("STILVectorItem::STILVectorItem",SEV_4);

} // end STILVectorItem::STILVectorItem


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILVectorItem object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILVectorItem::~STILVectorItem() {

  TRACEID("STILVectorItem::~STILVectorItem",SEV_4);

} // end STILVectorItem::~STILVectorItem


//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator.
//!
//!\param   s  Source object to assign this object from
//!
//!\return  (STILVectorItem &)
//!
//--------------------------------------------------------------------------
STILVectorItem &  STILVectorItem::operator=(const STILVectorItem & s) {

  TRACEID("STILVectorItem::operator=",SEV_4);

  //! Assign the base class
  STILBlock::operator=(s);

  //! Assign the members
  m_sigRefExpr = s.m_sigRefExpr;
  m_WFCS       = s.m_WFCS;

  return *this;

} // end STILVectorItem::operator=


//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILVectorItem object
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILVectorItem::init() {

  TRACEID("STILVectorItem::init()",SEV_4);

  //! Init the base class
  STILBlock::init(m_type);

  //! Init the members
  m_sigRefExpr.init();
  m_WFCS.setValue("");

} // end STILVectorItem::init


//--------------------------------------------------------------------------
//!
//!\brief   Write the STILVectorItem object to a FILE
//!
//!\param   pOutFile       FILE * of output file
//!\param   indentation  Current block indent in the output file
//!
//!\return  (void)
//!
//----------------------------------------------------------------------
void  STILVectorItem::write(FILE * pOutFile, LONG indentation) const {

  TRACEID("STILVectorItem::write()",SEV_4);


  const sstring & sigrefText = m_sigRefExpr.getText();
  const sstring & WFCStr = m_WFCS.expand(); // I might need to change this to getValue(), rather than expanding it...
                                            // Could be a problem if the vecitem is something like "\r20 X"- would be output as "XXXXX....XX"
  LONG WFCSLen = WFCStr.size();

  // Make sure we fit inside the token length (with room to spare)
  if (WFCSLen < MAX_VECTOR_WFCS_LEN) {
    fprintf(pOutFile,"%*s",indentation," ");
    m_sigRefExpr.write(pOutFile);
    fprintf(pOutFile,"=%s;",WFCStr.c_str());
  }
  else {
    fprintf(pOutFile, "\n");
    fprintf(pOutFile,"%*s",indentation," ");
    m_sigRefExpr.write(pOutFile);
    fprintf(pOutFile, "=");
    for (LONG w = 0; w < WFCSLen; ++w) {
      if ((w > 0) && ((w % MAX_VECTOR_WFCS_LEN) == 0)) { fprintf(pOutFile,"\n%*s", sigrefText.size()+indentation+1, " "); }
      fprintf(pOutFile, "%c", WFCStr[w]);
    }
    fprintf(pOutFile, ";\n");
  }

} // end STILVectorItem::write


