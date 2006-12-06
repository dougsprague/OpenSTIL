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

#ifndef STILProcedures_H
#define STILProcedures_H

#include <list>                // STL Linked List Interface

#include "stilblock.h"         // STIL Block Interface (base class)
#include "stilprocedure.h"     // STIL Procedure Interface

//---------------------------------------------------------------------------
//!\brief STILProcedures Class Interface
//!
//! The STILProcedures Class is the interface for STIL Procedures block
//!
//!
//---------------------------------------------------------------------------
class STILProcedures : public STILBlock {

  // - Public members
  public:

    // - Default Constructor
    STILProcedures();

    // - Construct given some entity type
    STILProcedures(Type t);

    // - Copy Constructor
    STILProcedures(const STILProcedures &);

    // - Destructor
    virtual ~STILProcedures();

    // - Assignment operator
    STILProcedures & operator=(const STILProcedures &);

    // - Initialize this STILProcedures object.
    void init();

    // - Write out this object to a given FILE
    virtual void write(FILE * pOutFile, LONG indentation=0) const;


    // - Add a new STILProcedure to this Procedures block
    void addProcedure(const STILProcedure &);

  // Private section
  private:

    // Private functions
    void updateEntityList();

    // Private members
    std::list<STILProcedure>  m_procedureList; // List of procedure definitions


}; // end STILProcedures class

#endif
