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

#ifndef STILMacroDefs_H
#define STILMacroDefs_H

#include <list>                // STL Linked List Interface

#include "stilblock.h"         // STIL Block Interface (base class)
#include "stilmacrodef.h"      // STIL MacroDef Interface

//---------------------------------------------------------------------------
//!\brief STILMacroDefs Class Interface
//!
//! The STILMacroDefs Class is the interface for STIL MacroDefs block
//!
//!
//!
//---------------------------------------------------------------------------
class STILMacroDefs : public STILBlock {

  // - Public members
  public:

    // - Default Constructor
    STILMacroDefs();

    // - Construct given some entity type
    STILMacroDefs(Type t);

    // - Copy Constructor
    STILMacroDefs(const STILMacroDefs &);

    // - Destructor
    virtual ~STILMacroDefs();

    // - Assignment operator
    STILMacroDefs & operator=(const STILMacroDefs &);

    // - Initialize this STILMacroDefs object.
    void init();

    // - Write out this object to a given FILE
    virtual void write(FILE * pOutFile, LONG indentation=0) const;


    // - Add a new STILMacroDef to this MacroDefs block
    void addMacroDef(const STILMacroDef &);

  // Private section
  private:

    // Private functions
    void updateEntityList();

    // Private members
    std::list<STILMacroDef>  m_macroDefList; // List of macrodef definitions


}; // end STILMacroDefs class

#endif
