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

#ifndef STILTimingWaveformRef_H
#define STILTimingWaveformRef_H


#include "stilcom.h"               // Common library
#include "stilblock.h"
#include "stilcomstr.h"

//---------------------------------------------------------------------------
//!\brief STILTimingWaveformRef Class Interface
//!
//!
//!
//!
//---------------------------------------------------------------------------
class STILTimingWaveformRef : public STILEntity {

  // - Public members
  public:
    // - Default constructor
    STILTimingWaveformRef();

    // - Copy Constructor
    STILTimingWaveformRef(const STILTimingWaveformRef &);

    // - Constructor
    //STILTimingWaveformRef(sstring);

    // - Destructor
    virtual ~STILTimingWaveformRef();

    // - Assignment operator
    STILTimingWaveformRef & operator=(const STILTimingWaveformRef &);

    // - Initialize/reset this object
    void init();
    sstring getText() const;

    // - Get/Set the .TIM reference
    void setTIM(const sstring);
    sstring getTIM() const;

    // - Get/Set the .WFT reference
    void setWFT(const sstring);
    sstring getWFT() const;

    // - Get/Set the .WAV reference
    void setWAV(const sstring);
    sstring getWAV() const;

    // - Get/Set the .WFC reference
    void setWFC(const sstring);
    sstring getWFC() const;

  // - Private members
  private:
   // Derive the text from the other sstring members
   void setText();

          //For storing ref names of the form TIM.WFT.WAV.WFC:
   sstring m_TIM,
          m_WFT,
          m_WAV,
          m_WFC,

          //The text representation:  - try changing this to a getValue() call
          m_text;

};

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline sstring STILTimingWaveformRef::getText() const { return m_text; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
    // - Get/Set the .TIM reference
inline     sstring STILTimingWaveformRef::getTIM() const { return m_TIM; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
    // - Get/Set the .WFT reference
inline     sstring STILTimingWaveformRef::getWFT() const { return m_WFT; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
    // - Get/Set the .WAV reference
inline     sstring STILTimingWaveformRef::getWAV() const { return m_WAV; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
    // - Get/Set the .WFC reference
inline     sstring STILTimingWaveformRef::getWFC() const { return m_WFC; }

#endif
