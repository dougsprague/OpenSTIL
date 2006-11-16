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

#ifndef STILBLOCKITERATOR_H
#define STILBLOCKITERATOR_H

#include "stilcom.h"
#include <list>

class STILBlock;
class STILEntity;

//---------------------------------------------------------------------------
//!\brief  STILBlockIterator Class Interface
//!
//!
//! The STILBlockIterator Class is the interface for iterating over STILBlock
//! objects
//!
//!
//---------------------------------------------------------------------------
class STILBlockIterator {

  // - Public members
  public:

    // - Default Constructor
    STILBlockIterator();

    // - Copy Constructor
    STILBlockIterator(const STILBlockIterator &);

    // - Construct given a STILBlock object to iterate over
    STILBlockIterator(STILBlock &);

    // - Destructor
    virtual ~STILBlockIterator();

    // - Iterate to the next entry.
    STILBlockIterator & operator=(const STILBlockIterator &);

    // - Iterate to the next entry.
    void operator++(int);
    void next();

    // - De-reference this iterator
    STILEntity & operator*() const;
    STILEntity & asEntity() const;

    // - Initialize this STILBlockIterator object.
    void init();

    // - Is this iterator at a valid entry
    bool isValid() const;

  // Private members
  private:

    STILBlock *                       m_pBlock;         // ptr to block that owns list
    std::list<STILEntity *> *         m_pList;          // ptr to list
    std::list<STILEntity *>::iterator m_listIterator;   // list iterator
    bool                              m_isValid;        // is iterator valid

}; // end STILBlockIterator class


// Inline functions
//--------------------------------------------------------------------------
//!
//!\brief  Check whether the iterator is still pointing to a valid stilentity.
//!
//!\param
//!
//!\return (bool)
//!
//--------------------------------------------------------------------------
inline bool STILBlockIterator::isValid() const { return m_isValid; }

#endif
