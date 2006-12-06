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

#ifndef STILProcedure_H
#define STILProcedure_H


#include "stilpatternblock.h"  // STIL PatternBlock Interface (base class)

//---------------------------------------------------------------------------
//!\brief STILProcedure Class Interface
//!
//! The STILProcedure Class is the interface for STIL Procedure block
//!
//!
//---------------------------------------------------------------------------
class STILProcedure : public STILPatternBlock {

  // - Public members
  public:

    // - Default Constructor
    STILProcedure();

    // - Copy Constructor
    STILProcedure(const STILProcedure &);

    // - Destructor
    virtual ~STILProcedure();

    // - Assignment operator
    STILProcedure & operator=(const STILProcedure &);

    // - Initialize this STILProcedure object.
    void init();

    // - Write out this object to a given FILE
    virtual void write(FILE * pOutFile, LONG indentation=0) const;


  // Private members
  private:

}; // end STILProcedure class

#endif
