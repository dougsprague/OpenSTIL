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

#ifndef STILNameList_H
#define STILNameList_H

#include "stilcom.h"
#include "stilcomstr.h"
#include <vector>


//---------------------------------------------------------------------------
//!\brief STILNameList Class Interface
//!
//! Holds a generic list of names. For example, a list of all cells referenced
//!  in a ScanStructures block.
//!
//!
//---------------------------------------------------------------------------
class STILNameList  {

  public:

    // - Default Constructor
    STILNameList();

    // - Copy Constructor
    STILNameList(const STILNameList&);

    // - Destructor
    ~STILNameList();

    // - Assignment operator
    STILNameList & operator=(const STILNameList&);

    // - Get the number of names in the current list
    LONG  getCount() const;

    // - Add a name to the list
    void  addName (const sstring&);

    // - Get the name at the ith position
    const sstring& getName(LONG) const;

    // - Get a text representation of this
    sstring getText() const;

    // - Write this out to a file
    virtual void write(FILE * pOutFile, LONG indentation=0) const;


    // - Initialize/reset this object
    void init();

  private:

    // inverted names will can be saved as "!<name>"
    std::vector<sstring>  m_nameList;


}; // end class STILNameList

//////////////////// inlines ////////////////////////////////////////////
//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline LONG    STILNameList::getCount() const            { return m_nameList.size(); }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline const sstring& STILNameList::getName(LONG i) const { return m_nameList[i]; }


#endif
