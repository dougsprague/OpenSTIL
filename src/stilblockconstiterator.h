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

#ifndef STILBLOCKCONSTITER_H
#define STILBLOCKCONSTITER_H

#include "stilcom.h"
#include <list>

class STILBlock;
class STILEntity;

//---------------------------------------------------------------------------
//!\brief  STILBlockConstIterator Class Interface
//!
//! The STILBlockConstIterator Class is the interface for iterating over STILBlock
//! objects
//!
//!
//---------------------------------------------------------------------------
class STILBlockConstIterator {

  // - Public members
  public:

    // - Default Constructor
    STILBlockConstIterator();

    // - Copy Constructor
    STILBlockConstIterator(const STILBlockConstIterator &);

    // - Construct given a STILBlock object to iterate over
    STILBlockConstIterator(const STILBlock &);

    // - Destructor
    virtual ~STILBlockConstIterator();

    // - Iterate to the next entry.
    const STILBlockConstIterator & operator=(const STILBlockConstIterator &);

    // - Iterate to the next entry.
    void operator++(int);
    void next();

    // - De-reference this iterator
    const STILEntity & operator*() const;
    const STILEntity & asEntity() const;

    // - Initialize this STILBlockConstIterator object.
    void init();

    // - Is this iterator at a valid entry
    bool isValid() const;

  // Private members
  private:

    const STILBlock *                       m_pBlock;      // ptr to block that owns list
    std::list<STILEntity *> const*          m_pList;       // ptr to list
    std::list<STILEntity *>::const_iterator m_listIterator;// list iterator
    bool                                    m_isValid;     // is iterator valid

}; // end STILBlockConstIterator class


// Inline functions
//--------------------------------------------------------------------------
//!
//!\brief  Check whether the iterator is still pointing to a valid stilentity.
//!
//!\param
//!
//!\return bool
//!
//--------------------------------------------------------------------------
inline bool STILBlockConstIterator::isValid() const { return m_isValid; }


#endif
