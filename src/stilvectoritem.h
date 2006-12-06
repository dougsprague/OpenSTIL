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

#ifndef STILVectorItem_H
#define STILVectorItem_H

#include "stilcomstr.h"

#include "stilblock.h"         // STIL Block Interface (base class)
#include "stilsigrefexpr.h"    // STIL Signal Reference Expression Interface
#include "stilwfcs.h"


//---------------------------------------------------------------------------
//!\brief STILVectorItem Class Interface
//!
//! The STILVectorItem Class is the interface for STIL VectorItem block
//!
//!
//---------------------------------------------------------------------------
class STILVectorItem : public STILBlock {

  // - Public members
  public:

    // - Default Constructor
    STILVectorItem();

    // - Copy Constructor
    STILVectorItem(const STILVectorItem &);

    // - Destructor
    virtual ~STILVectorItem();

    // - Assignment operator
    STILVectorItem & operator=(const STILVectorItem &);

    // - Initialize this STILVectorItem object.
    void init();

    // - Write out this object to a given FILE
    virtual void write(FILE * pOutFile, LONG indentation=0) const;


    // - Set/Get the SigRefExpr attribute
    void                     setSigRefExpr(const STILSigRefExpr &);
    const STILSigRefExpr *   getSigRefExpr() const ;

    // - Set/Get the WFCS attribute
    void           setWFCS(const STILWFCS &);
    const STILWFCS * getWFCS() const;

    // *****************************************************************
    // ************************** NOTE *********************************
    // *****************************************************************
    //   Only support cyclized data initially.  Eventually support
    //   multi-bit and non-cyclized data
    // *****************************************************************

  // Private members
  private:

    STILSigRefExpr    m_sigRefExpr;  // Signal Reference Expression
    STILWFCS          m_WFCS;        // Waveform Character String


}; // end STILVectorItem class


// Inline functions
//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
inline void STILVectorItem::setSigRefExpr(const STILSigRefExpr & sre) {
  m_sigRefExpr = sre;
}

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline const STILSigRefExpr * STILVectorItem::getSigRefExpr() const {
  return &m_sigRefExpr;
}

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
inline void STILVectorItem::setWFCS(const STILWFCS & w) {
  m_WFCS = w;
}

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline const STILWFCS * STILVectorItem::getWFCS() const {
  return &m_WFCS;
}


#endif
