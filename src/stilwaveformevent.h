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

#ifndef STILWaveformEvent_H
#define STILWaveformEvent_H


#include "stilcom.h"               // Common library
#include "stilblock.h"
#include "stiltimeexpr.h"
#include "stileventlist.h"
#include "stilevent.h"
#include "stilcomstr.h"

#define POUND_SIGN -2
#define UNDEFD_VAL -1

//---------------------------------------------------------------------------
//!\brief STILWaveformEvent Class Interface
//!
//! Of the form:
//!  (EVENT_LABEL:)(time_expr)(eventlist([EVENT_NUM]) or event)
//!
//!
//---------------------------------------------------------------------------
class STILWaveformEvent : public STILEntity {

  // - Public members
  public:
    // - Default constructor
    STILWaveformEvent();

    // - Copy Constructor
    STILWaveformEvent(const STILWaveformEvent &);

    // - Destructor
    virtual ~STILWaveformEvent();

    // - Assignment operator
    STILWaveformEvent & operator=(const STILWaveformEvent &);

    // - Initialize/reset this object
    void init();

    // - Get/Set the time expression
    void setTimeExpr(const STILTimeExpr &arg);
    const STILTimeExpr* getTimeExpr() const;

    // - Get/Set a list of events corresponding to the time expression
    void setEventList(const STILEventList &);
    const STILEventList* getEventList() const;

    // - Get/Set an event number to correspond with this event
    void setEventNum(const LONG);
    LONG getEventNum() const;

    // - Set the subwaveformlabel associated with this object
    // (only available in Waveforms blocks)
    void setSubWaveformLabel(const sstring);
    sstring getSubWaveformLabel() const;

    // - Set the subwaveformnum associated with this object
    // (only available in Waveforms blocks)
    void setSubWaveformNum(const LONG);
    LONG getSubWaveformNum() const;

    // - Set the subwaveformrepeat associated with this object
    // (only available in Waveforms blocks)
    void setSubWaveformRepeat(const LONG);
    LONG getSubWaveformRepeat() const;

    // - Write this object out to a file
    virtual void write(FILE * pOutFile, LONG indentation=0) const;


  // - Private members
  private:

    STILTimeExpr m_timeExpr; //The time expr

    LONG   m_eventNum,        //event number
           m_repeat,           //repeat count
           m_SWFNum;          //subwaveform number, -1=uninit'd, -2=#

    sstring m_SWFLabel;

    //The list of events, (force, expect, compare, and unresolved events)
    STILEventList m_eventList;


};

// - Get/Set the time expression
//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
inline    void STILWaveformEvent::setTimeExpr(const STILTimeExpr &arg) { m_timeExpr = arg;   }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline    const STILTimeExpr* STILWaveformEvent::getTimeExpr() const         { return &m_timeExpr; }

//--------------------------------------------------------------------------
//!
//!\brief Get a list of events corresponding to the time expression
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline    const STILEventList* STILWaveformEvent::getEventList() const       { return &m_eventList; }

//--------------------------------------------------------------------------
//!
//!\brief  Get an event number to correspond with this event
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline    LONG STILWaveformEvent::getEventNum() const  { return m_eventNum; }

//--------------------------------------------------------------------------
//!
//!\brief Set the subwaveformlabel associated with this object (only available in Waveforms blocks)
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline    sstring STILWaveformEvent::getSubWaveformLabel() const         { return m_SWFLabel; }

//--------------------------------------------------------------------------
//!
//!\brief Set the subwaveformnum associated with this object (only available in Waveforms blocks)
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
    // - Set the subwaveformnum associated with this object
    // (only available in Waveforms blocks)
inline    LONG STILWaveformEvent::getSubWaveformNum() const       { return m_SWFNum;  }

//--------------------------------------------------------------------------
//!
//!\brief Set the subwaveformrepeat associated with this object (only available in Waveforms blocks)
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline    LONG STILWaveformEvent::getSubWaveformRepeat() const         { return m_repeat; }


#endif
