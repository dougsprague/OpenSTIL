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

#ifndef STILVector_H
#define STILVector_H

#include "stilvectorblock.h"   // STIL VectorBlock Base Class Interface

//---------------------------------------------------------------------------
//!\brief STILVector Class Interface
//!
//! The STILVector Class is the interface for STIL Vector block
//!
//!
//---------------------------------------------------------------------------
class STILVector : public STILVectorBlock {

  // - Public members
  public:

    // - Default Constructor
    STILVector();

    // - Copy Constructor
    STILVector(const STILVector &);

    // - Destructor
    virtual ~STILVector();

    // - Assignment operator
    STILVector & operator=(const STILVector &);

    // - Initialize this STILVector object.
    void init();

    // - Write out this object to a given FILE
    virtual void write(FILE * pOutFile, LONG indentation=0) const;


  // Private section
  private:

}; // end STILVector class

#endif
