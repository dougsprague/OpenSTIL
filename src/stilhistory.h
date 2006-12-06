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

#ifndef STILHistory_H
#define STILHistory_H

#include "stilcom.h"               //! Common library
#include "stilblock.h"         //! STIL Block Interface
#include "stilhistory.h"       //! STIL History Interface


//---------------------------------------------------------------------------
//!\brief STILHistory Class Interface
//!
//! The STILHistory Class is the interface for STIL History blocks
//!
//!
//!
//---------------------------------------------------------------------------
class STILHistory : public STILBlock {

  // - Public members
  public:

    // - Default Constructor
    STILHistory();

    // - Copy Constructor
    STILHistory(const STILHistory &);

    // - Destructor
    virtual ~STILHistory();

    // - Assignment operator
    STILHistory & operator=(const STILHistory &);

    // - Initialize this STILHistory object.
    void init();

    // - Write out this object to a given FILE
    virtual void write(FILE * pOutFile, LONG indentation=0) const;


  // Private members
  private:


}; // end STILHistory class

#endif
