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

#ifndef STILWaveform_H
#define STILWaveform_H


#include "stilcom.h"               // Common library
#include "stilblock.h"
#include "stiltimingwaveformref.h"
#include "stilwaveformitem.h"
#include "stilsigrefexpr.h"

#include <list>

//---------------------------------------------------------------------------
//!\brief STILWaveform Class Interface
//!
//!
//!
//!
//---------------------------------------------------------------------------
class STILWaveform : public STILBlock {

  // - Public members
  public:
    // - Default constructor
    STILWaveform();

    // - Copy Constructor
    STILWaveform(const STILWaveform &);

    // - Destructor
    virtual ~STILWaveform();

    // - Assignment operator
    STILWaveform & operator=(const STILWaveform &);

    // - Initialize/reset this object
    void  init();

    // - Write this object out to a file
    virtual void write(FILE * pOutFile, LONG indentation=0) const;


    // - Get/Set this objects SigRefExpr
    void setSigRefExpr(const STILSigRefExpr&);
    const STILSigRefExpr* getSigRefExpr();

    // - Add an inheritwaveform to this object
    void addInheritWaveform(const STILTimingWaveformRef &);

    // - Add a waveformitem to this object
    void addWaveformItem(const STILWaveformItem &);


  // - Private members
  private:
    // Member function to update entity list when copying
    void updateEntityList();

    // Signal Reference Expression
    STILSigRefExpr   m_sigRefExpr;

    // Reference to inherited waveform table
    std::list<STILTimingWaveformRef> m_inhWFTList;

    // List of waveform items
    std::list<STILWaveformItem> m_WIList;

};

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//-------------------------------------------------------------------------
inline    const STILSigRefExpr* STILWaveform::getSigRefExpr() { return &m_sigRefExpr; }

#endif
