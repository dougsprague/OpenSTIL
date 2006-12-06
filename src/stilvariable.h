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

#ifndef STILVariable_H
#define STILVariable_H

#include "stilcom.h"             // Common
#include "stilcomstr.h"
#include <list>                  // STL doubly linked list class
#include "stilblock.h"           // STIL Block common base class

//---------------------------------------------------------------------------
//!\brief STILVariable Class Interface
//!
//!  A Variable is a collection of variables with three possible values
//!  (Min, Max, Typ). The actual value used for a specific test is defined
//!  by the Selector block(s).
//!
//!
//---------------------------------------------------------------------------
class STILVariable : public STILBlock {

  // - Global std::ostream << operator as friend to output STILVariable object
  friend std::ostream& operator<<( std::ostream &os, const STILVariable &);

  public:

    // - Default Constructor
    STILVariable();

    // - Copy Constructor
    STILVariable(const   STILVariable &);

    // - Destructor which frees storage associated to a STILVariable object
    virtual ~STILVariable();

    // - Assignment operator
    STILVariable & operator=(const STILVariable &);

    // - Member function to initialize an object
    void                        init();

    // - Member function to write the object
    virtual void write(FILE * pOutFile, LONG indentation=0) const;



  private:

    //**********************************************************************
    //**********************************************************************
    // stub  stub  stub  stub  stub  stub  stub  stub  stub  stub  stub    *
    //**********************************************************************
    //**********************************************************************

}; // end STILVariable class


#endif

