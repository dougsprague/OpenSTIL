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

#ifndef STILPatternBurst_H
#define STILPatternBurst_H


#include "stilcom.h"             // Common
#include "stilcomstr.h"
#include "stilpatlist.h"

#include <list>                  // STL doubly linked list class


//---------------------------------------------------------------------------
//!\brief STILPatternBurst Class Interface
//!
//! The STILPatternBurst Class defines set of Patterns to be executed together
//! using similar domains. Each Pattern's domain is defined as a PatList_item.
//! The overall burst is also defined as a PatList_item (through inheritance).
//!
//!
//!
//---------------------------------------------------------------------------
class STILPatternBurst : public STILPatternBurstBlock {

  // - Global std::ostream << operator as friend to output STILPatternBurst object
  friend std::ostream& operator<<( std::ostream &os, const STILPatternBurst &);

  public:

    // - Default Constructor
    STILPatternBurst();

    // - Copy Constructor
    STILPatternBurst(const   STILPatternBurst &);

    // - Destructor which frees storage associated to a STILPatternBurst object
    virtual ~STILPatternBurst();

    // - Assignment operator
    STILPatternBurst & operator=(const STILPatternBurst &);

    // - Member function to update Entity list pointers to link list nodes
    void  updateEntityList();

    // - Member function to initialize a PatternBurst object
    void  init();

    // - Member function to write the PatternBurst block
    virtual void write(FILE * pOutFile, LONG indentation=0) const;

    // - Member function to add a PatList block
    void  addPatList(const STILPatList& patlist);

    // - Member function to see if a PatternBurst name matches any of its
    //    PatList names (circular recursion)
    bool  locateInPatLists(const sstring& name) const;

    // - Member function to search for a pattern in the PatternBurst hierarchy
    //    note: class STILPatternBursts is declared in "stilpatlist.h"
    void  findPattern(
           const sstring& patname,
           std::list<STILEntity*>& find_list) const;

  private:

    // Note: inherit everything from STILPatList_item

    // - A list of lists of PatList_items (Patterns or nested PatternBursts)
    std::list<STILPatList>           m_patListLists;

}; // end STILPatternBurst class

#endif
