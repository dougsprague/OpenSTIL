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

#ifndef STILTiming_H
#define STILTiming_H

#include "stilcom.h"             // Common
#include "stilcomstr.h"
#include "stilblock.h"           // STIL Block common base class
#include "stilwaveformtable.h"   // STILWaveformTable class

//---------------------------------------------------------------------------
//!\brief STILTiming Class Interface
//!
//! A Timing block is a collection of waveform-character to event/timing
//!  definitions. The timing values may be explicit or they may be a variable
//!  name, whose value is defined via the Category and Selector blocks.
//! Timing blocks are referenced by the PatternExec
//!
//!
//!
//---------------------------------------------------------------------------
class STILTiming : public STILBlock {

  // - Global std::ostream << operator as friend to output STILTiming object
  friend std::ostream& operator<<( std::ostream &os, const STILTiming &);

  public:

    // - Default Constructor
    STILTiming();

    // - Copy Constructor
    STILTiming(const   STILTiming &);

    // - Destructor which frees storage associated to a STILTiming object
    virtual ~STILTiming();

    // - Assignment operator
    STILTiming & operator=(const STILTiming &);

    // - Member function to initialize an object (default is global domain name)
    void                        init(const sstring& domain="");

    // - Member function to write the object
    virtual void write(FILE * pOutFile, LONG indentation=0) const;


    // - Add a WaveformTable object to the Timing definition
    void  addWaveformTable (const STILWaveformTable &);

    // - Add a SignalGroup reference to resolve group references
    void  addSignalGroups(const sstring &);

  private:
    // Copy entity ptrs after an object copy is done
    void updateEntityList();

    // list of WaveformTables
    std::list<STILWaveformTable> m_WFTList;

}; // end STILTiming class

/////////// INLINES : ///////////////////////////////////////////////////////
//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
inline void STILTiming::addSignalGroups(const sstring & name) {
  addEntity(SignalGroupsRef,"SignalGroups",name);
}


#endif


