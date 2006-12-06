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

#ifndef STILSubWaveform_H
#define STILSubWaveform_H


#include "stilcom.h"               // Common library
#include "stilblock.h"
#include "stiltimeexpr.h"
#include "stilwaveformevent.h"

#include <list>

//---------------------------------------------------------------------------
//!\brief STILSubWaveform Class Interface
//!
//!
//!
//!
//---------------------------------------------------------------------------
class STILSubWaveform : public STILBlock {

  // - Public members
  public:
    // - Default constructor
    STILSubWaveform();

    // - Copy Constructor
    STILSubWaveform(const STILSubWaveform &);

    // - Destructor
    virtual ~STILSubWaveform();

    // - Assignment operator
    STILSubWaveform & operator=(const STILSubWaveform &);

    // - Initialize/reset this object
    void init();

    // - Write out this obecjt to a file
    virtual void write(FILE * pOutFile, LONG indentation=0) const;


    // - Set/get the Duration
    void setDuration(const STILTimeExpr &);
    STILTimeExpr& getDuration() { return m_duration; }


    // - Add a waveform event
    void addWaveformEvent(const STILWaveformEvent &);

  // - Private members
  private:

    // Update the entity list for copying
    void updateEntityList();

    // Duration of the subwaveform
    STILTimeExpr m_duration;

    // List of WaveformEvents
    std::list<STILWaveformEvent> m_WEList;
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
//STILTimeExpr& STILSubWaveform::getDuration() { return m_duration; }



#endif
