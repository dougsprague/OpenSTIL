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

#ifndef STILFixed_H
#define STILFixed_H

#include "stilvectorblock.h"   // STIL VectorBlock Base Class Interface

//---------------------------------------------------------------------------
//!\brief STILFixed Class Interface
//!
//! The STILFixed Class is the interface for STIL Fixed block
//!
//!
//---------------------------------------------------------------------------
class STILFixed : public STILVectorBlock {

  // - Public members
  public:

    // - Default Constructor
    STILFixed();

    // - Copy Constructor
    STILFixed(const STILFixed &);

    // - Destructor
    virtual ~STILFixed();

    // - Assignment operator
    STILFixed & operator=(const STILFixed &);

    // - Initialize this STILFixed object.
    void init();

    // - Write out this object to a given FILE
    virtual void write(FILE * pOutFile, LONG indentation=0) const;


  // Private section
  private:

}; // end STILFixed class

#endif
