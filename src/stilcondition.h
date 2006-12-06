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


#ifndef STILCondition_H
#define STILCondition_H

#include "stilvectorblock.h"   // STIL VectorBlock Base Class Interface

//---------------------------------------------------------------------------
//!\brief  STILCondition Class Interface
//!
//! The STILCondition Class is the interface for STIL Condition block
//!
//!
//!
//---------------------------------------------------------------------------
class STILCondition : public STILVectorBlock {

  // - Public members
  public:

    // - Default Constructor
    STILCondition();

    // - Copy Constructor
    STILCondition(const STILCondition &);

    // - Destructor
    virtual ~STILCondition();

    // - Assignment operator
    STILCondition & operator=(const STILCondition &);

    // - Initialize this STILCondition object.
    void init();

    // - Write out this object to a given FILE
    virtual void write(FILE * pOutFile, LONG indentation=0) const;


  // Private section
  private:

}; // end STILCondition class

#endif
