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
 *     Revision 1.1  2006/01/10 18:53:40  joel1234567
 *     Initial revision
 *
 *
 *****************************************************************************/

#ifndef STILSignals_H
#define STILSignals_H

#include <list>                // STL Linked List Interface

#include "stilblock.h"         // STIL Block Interface (base class)
#include "stilsignal.h"        // STIL Signal Interface

//---------------------------------------------------------------------------
//!\brief  STILSignals Class Interface
//!
//! The STILSignals Class is the interface for STIL Signals block
//!
//!
//---------------------------------------------------------------------------
class STILSignals : public STILBlock {

  // - Public members
  public:

    // - Default Constructor
    STILSignals();

    // - Copy Constructor
    STILSignals(const STILSignals &);

    // - Destructor
    virtual ~STILSignals();

    // - Assignment operator
    STILSignals & operator=(const STILSignals &);

    // - Initialize this STILSignals object.
    void init();

    // - Write out this object to a given FILE
    virtual void write(FILE * pOutFile, LONG indentation=0) const;

    // - Add a Signal to this object.
    void addSignal(STILSignal &);

    // - Get the total count of signals (including one for each array index)
    LONG getCount() const;

  // Private members
  private:

    LONG                       m_count;     // total count of signals including
                                            // one for each signal array index

    std::list<STILSignal>      m_signalList; // list of Signal objects

}; // end STILSignals class

// Inline functions
//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline LONG STILSignals::getCount() const { return m_count; }


#endif
