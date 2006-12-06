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
 *     Revision 1.1  2006/01/10 18:53:39  joel1234567
 *     Initial revision
 *
 *
 *****************************************************************************/


#ifndef STILCall_H
#define STILCall_H

#include "stilvectorblock.h"   //! STIL VectorBlock Base Class Interface

//---------------------------------------------------------------------------
//!\brief  STILCall Class Interface
//!
//! The STILCall Class is the interface for STIL Call block
//!
//!
//!
//---------------------------------------------------------------------------
class STILCall : public STILVectorBlock {

  // - Public members
  public:

    // - Default Constructor
    STILCall();

    // - Copy Constructor
    STILCall(const STILCall &);

    // - Destructor
    virtual ~STILCall();

    // - Assignment operator
    STILCall & operator=(const STILCall &);

    // - Initialize this STILCall object.
    void init();

    // - Write out this object to a given FILE
    virtual void write(FILE * pOutFile, LONG indentation=0) const;


  // Private section
  private:

}; // end STILCall class

#endif
