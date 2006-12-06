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
 *     Revision 1.2  2006/02/28 21:05:00  joel1234567
 *     Fixed problem evaluating signals arrays arranged in decreasing order
 *
 *     Revision 1.1.1.1  2006/01/10 18:53:41  joel1234567
 *     Initial checkin
 *
 *
 *****************************************************************************/

#ifndef STILSubWaveformItem_H
#define STILSubWaveformItem_H


#include "stilcom.h"               // Common library
#include "stilcomstr.h"
#include "stilwaveformevent.h"
#include "stiltimingwaveformref.h"
#include "stilwfcs.h"

#include <list>

//---------------------------------------------------------------------------
//!\brief STILWaveformItem Class Interface
//!
//! example:
//! <pre>
//! Timing ABCTiming {
//!    WaveformTable waveformsExample {
//!       Period '100ns';
//!       Waveforms {
//!          ALLIOS {
//!            +------------------+
//!            |01 { '0ns' D/U; } |<----- This is a WaveformItem
//!            +------------------+
//!
//!            +---------------------------+
//!            |LH { '0ns' Z; '25ns' L/H; }|<-- This is another WaveformItem
//!            +---------------------------+
//!          }
//!       }
//!    }
//! }
//! </pre>
//!
//!
//---------------------------------------------------------------------------
class STILWaveformItem : public STILBlock {

  // - Public members
  public:
    // - Default constructor
    STILWaveformItem();

    // - Copy Constructor
    STILWaveformItem(const STILWaveformItem &);

    // - Destructor
    virtual ~STILWaveformItem();

    // - Assignment operator
    STILWaveformItem & operator=(const STILWaveformItem &);

    // - Initialize/reset this object
    void init();

    // - Write this object out to a file
    virtual void write(FILE * pOutFile, LONG indentation=0) const;


    // - Set/Get the waveform character list
    void setWFCList(const STILWFCS w);
    STILWFCS getWFCList() const;

    // - Set/Get the resource tag for this waveformitem (1450.3 extension)
    void setResourceTag(const sstring & tag);
    const sstring & getResourceTag() const;

    // - Add an inherit waveform
    void addInheritWaveform(const STILTimingWaveformRef &);

    // - Add a waveform event
    void addWaveformEvent(const STILWaveformEvent &);

  // - Private members
  private:
    // Update the linked list of entity ptrs
    void updateEntityList();

    // Reference to inherited waveform table
    std::list<STILTimingWaveformRef> m_inhWFTList;

    // The WFC/WFCList
    STILWFCS m_WFCS;

    // List of waveform events
    std::list<STILWaveformEvent> m_WEList;

    // The 1450.3 resource tag
    sstring m_resourceTag;

};

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return (void)
//!
//-------------------------------------------------------------------------
inline     void STILWaveformItem::setWFCList(const STILWFCS w) { m_WFCS = w;    }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//-------------------------------------------------------------------------
inline     STILWFCS STILWaveformItem::getWFCList() const { return m_WFCS; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//-------------------------------------------------------------------------
inline     const sstring & STILWaveformItem::getResourceTag() const { return m_resourceTag; }

#endif
