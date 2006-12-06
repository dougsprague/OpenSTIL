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

#ifndef STILSubWaveforms_H
#define STILSubWaveforms_H


#include "stilcom.h"               // Common library
#include "stilsubwaveforms.h"
#include "stilsubwaveform.h"
#include "stilblock.h"

#include <list>

//---------------------------------------------------------------------------
//!\brief STILSubWaveforms Class Interface
//!
//!
//!
//!
//---------------------------------------------------------------------------
class STILSubWaveforms : public STILBlock  {

  // - Public members
  public:
    // - Default constructor
    STILSubWaveforms();

    // - Copy Constructor
    STILSubWaveforms(const STILSubWaveforms &);

    // - Destructor
    virtual ~STILSubWaveforms();

    // - Assignment operator
    STILSubWaveforms & operator=(const STILSubWaveforms &);

    // - Initialize/reset this object
    void init();

    // - Write this object out to a file
    virtual void write(FILE * pOutFile, LONG indentation=0) const;


    // - Add a subwaveform to the list of subwaveforms
    void addSubWaveform(const STILSubWaveform &);


  // - Private members
  private:

    // - Update the list of entity ptrs on copy or =
    void updateEntityList();

    std::list<STILSubWaveform> m_SWFList; // list of subwaveforms

};
#endif
