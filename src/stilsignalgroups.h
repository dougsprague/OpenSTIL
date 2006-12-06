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

#ifndef STILSignalGroups_H
#define STILSignalGroups_H

#include "stilcom.h"
#include "stilblock.h"         // STIL Block Interface (base class)
#include "stilsignalgroup.h"   // STIL SignalGroupInterface

#include <list>

//---------------------------------------------------------------------------
//!\brief STILSignalGroups Class Interface
//!
//! The STILSignalGroups Class is the interface for STIL SignalGroups blocks
//!
//!
//---------------------------------------------------------------------------
class STILSignalGroups : public STILBlock {

  // - Public members
  public:

    // - Default Constructor
    STILSignalGroups();

    // - Copy Constructor
    STILSignalGroups(const STILSignalGroups &);

    // - Destructor
    virtual ~STILSignalGroups();

    // - Assignment operator
    STILSignalGroups & operator=(const STILSignalGroups &);

    // - Initialize this STILSignalGroups object.
    void init();

    // - Write out this object to a given FILE
    virtual void write(FILE * pOutFile, LONG indentation=0) const;

    // - Add a SignalGroup to this object.
    void addSignalGroup(const STILSignalGroup &);

  // Private members
  private:

    std::list<STILSignalGroup>   m_signalGroupList;  // list of SignalGroup objects

}; // end STILSignalGroups class


#endif
