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

#ifndef STILTerminations_H
#define STILTerminations_H

#include "stilcom.h"              // Common macros, typedefs
#include "stilcomstr.h"
#include "stilterminationitem.h"  // TerminationItem object

#include <list>                   // STL Linked List Interface

//---------------------------------------------------------------------------
//!\brief STILTerminations
//!
//!
//!
//!
//---------------------------------------------------------------------------
class STILTerminations : public STILBlock {

  public:
    // - Default Constructor for a STILTerminations object.
    STILTerminations();

    // - Constructor for a STILTerminations object which sets the Entity type
    STILTerminations(STILEntity::Type t);

    // - Constructor a STILTerminations object from another STILTerminations
    STILTerminations(const STILTerminations & arg);

    // - Destructor for a STILTerminations object.
    virtual ~STILTerminations();

    // - Assignment operator for a STILTerminations object.
    STILTerminations &  operator=(const STILTerminations & arg);

    // - Write the STILTerminations object to a FILE
    void  write(FILE * p_fout) const;

    // - add a Termination to the list of Terminations
    void  addTerminationItem(const STILTerminationItem &);

    // - clear and setup the new Terminations object
    void init();

  private:

    // list of STILTerminationItems for this Termination block
    std::list<STILTerminationItem> m_termItemList;

};  // end class STILTerminations

#endif
