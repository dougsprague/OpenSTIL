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

#ifndef STILTOKENTABLE_H
#define STILTOKENTABLE_H

#include "stilcom.h"
#include "stilcomstr.h"

#include <map>

#define UNDEFINED_TOKEN -1


//---------------------------------------------------------------------------
//!\brief  STILTokenTable Class Interface
//!
//! This class represents the interface for a STIL token table
//!
//!
//---------------------------------------------------------------------------
class STILTokenTable {

  public:

    // - Default Constructor to create and initialize a STILTokenTable object
    STILTokenTable();

    // - Copy Constructor
    STILTokenTable(const STILTokenTable &);

    // - Destructor which frees storage associated with the STILTokenTable
    ~STILTokenTable();

    // - The assignment operator
    STILTokenTable &  operator=(const STILTokenTable &);

    // - Initialize the token table with base parser tokens
    void init();

    // - Add a new Token to the Token table
    void addToken (const sstring&, LONG);

    // - Locate a Token in the Token table  (returns NULL if not found)
    LONG locateToken(const sstring&) const;

  private:

    // Map used to stor tokens
    std::map<sstring, LONG> m_symtbl;

}; // end STILTokenTable class

#endif
