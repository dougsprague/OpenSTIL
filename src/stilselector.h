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

#ifndef STILSelector_H
#define STILSelector_H

#include "stilcom.h"             // Common
#include "stilcomstr.h"
#include "stilblock.h"           // STIL Block common base class


//---------------------------------------------------------------------------
//!\brief STILSelector Class Interface
//!
//! A Selector picks a specific value for a variable (Min, Max or Typ) that
//!  was defined from a Category block
//! Selector blocks are referenced by the PatternExec
//!
//!
//!
//---------------------------------------------------------------------------
class STILSelector : public STILBlock {

  // - Global std::ostream << operator as friend to output STILSelector object
  friend std::ostream& operator<<( std::ostream &os, const STILSelector &);

  public:

    // - Default Constructor
    STILSelector();

    // - Copy Constructor
    STILSelector(const   STILSelector &);

    // - Destructor which frees storage associated to a STILSelector object
    virtual ~STILSelector();

    // - Assignment operator
    STILSelector & operator=(const STILSelector &);

    // - Member function to initialize an object (default is global domain name)
    void                        init(const sstring& domain="");

    // - Member function to write the object
    virtual void write(FILE * pOutFile, LONG indentation=0) const;


  private:

    //**********************************************************************
    //**********************************************************************
    // stub  stub  stub  stub  stub  stub  stub  stub  stub  stub  stub    *
    //**********************************************************************
    //**********************************************************************

}; // end STILSelector class

#endif
