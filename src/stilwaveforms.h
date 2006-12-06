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

#ifndef STILWaveforms_H
#define STILWaveforms_H


#include "stilcom.h"               // Common library
#include "stilcomstr.h"
#include "stilblock.h"
#include "stilwaveform.h"

#include <list>

//---------------------------------------------------------------------------
//!\brief STILWaveforms Class Interface
//!
//!
//!
//!
//---------------------------------------------------------------------------
class STILWaveforms : public STILBlock {

  // - Public members
  public:
    // - Default constructor
    STILWaveforms();

    // - Copy Constructor
    STILWaveforms(const STILWaveforms &);

    // - Destructor
    virtual ~STILWaveforms();

    // - Assignment operator
    STILWaveforms & operator=(const STILWaveforms &);

    // - Initialize/reset this object
    void init();

    // - Write this object out to a file
    virtual void write(FILE * pOutFile, LONG indentation=0) const;


    // - Add a waveform
    void addWaveform(const STILWaveform &);

  // - Private members
  private:
    //Update the Entity list pointers to the new link list nodes
    void updateEntityList(void);

    // List of waveform objects
    std::list<STILWaveform> m_waveformList;
};
#endif
