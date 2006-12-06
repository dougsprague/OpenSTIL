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

#ifndef STILCategory_H
#define STILCategory_H

#include "stilcom.h"                 // Common
#include "stilcomstr.h"

#include "stilblock.h"           // STIL Block common base class

//---------------------------------------------------------------------------
//!\brief STILCategory Class Interface
//!
//! A Category is a collection of variables with three possible values
//!  (Min, Max, Typ). The actual value used for a specific test is defined
//!  by the Selector block(s).
//! Category blocks are referenced by the PatternExec
//!
//!
//!
//---------------------------------------------------------------------------
class STILCategory : public STILBlock {

  // - Global std::ostream << operator as friend to output STILCategory object
  friend std::ostream& operator<<( std::ostream &os, const STILCategory &);

  public:

    // - Default Constructor
    STILCategory();

    // - Copy Constructor
    STILCategory(const   STILCategory &);

    // - Destructor which frees storage associated to a STILCategory object
    virtual ~STILCategory();

    // - Assignment operator
    STILCategory & operator=(const STILCategory &);

    // - Member function to initialize an object (default is global domain name)
    //void                        init(const sstring& domain=""); //dont know if this is used
    //***try using this init for now: (for Spec class, anyway...)
    void                        init();         //***set it up, say that it's storing a category

    // - Member function to write the object
    virtual void write(FILE * pOutFile, LONG indentation=0) const;


  private:


}; // end STILCategory class


#endif

