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

#ifndef STILVectorBlock_H
#define STILVectorBlock_H

#include "stilcomstr.h"
#include "stilblock.h"         // STIL Block Interface (base class)
#include "stilvectoritem.h"    // STIL Vector Item Interface

#include <list>                // STL Linked List Interface

//---------------------------------------------------------------------------
//!\brief  STILVectorBlock Class Interface
//!
//! The STILVectorBlock Class is the interface for STIL VectorBlock block
//!
//!
//---------------------------------------------------------------------------
class STILVectorBlock : public STILBlock {

  // - Public members
  public:

    // - Default Constructor
    STILVectorBlock();

    // - Construct given some entity type
    STILVectorBlock(Type t);

    // - Copy Constructor
    STILVectorBlock(const STILVectorBlock &);

    // - Destructor
    virtual ~STILVectorBlock();

    // - Assignment operator
    STILVectorBlock & operator=(const STILVectorBlock &);

    // - Initialize this STILVectorBlock object.
    void init();

    // - Write out this object to a given FILE
    virtual void write(FILE * pOutFile, LONG indentation=0) const;


    // - Add a new STILVectorItem to this vector
    void addVectorItem(const STILVectorItem &);

    // - Get flag indicating if this vector contains a vector item with
    //   a "#" WFC
    bool getHasPoundSign() const;

    // - Get flag indicating if this vector contains a vector item with
    //   a "%" WFC
    bool getHasPercentSign() const;

    // *****************************************************************
    // ************************** NOTE *********************************
    // *****************************************************************
    //   Only support cyclized data initially.  Eventually support
    //   multi-bit and non-cyclized data
    // *****************************************************************


  // Private section
  private:

    // Private functions
    void m_updateEntityList();

    // Private members
    std::list<STILVectorItem>  m_vectorItemList; // List of vector items

    bool                  m_hasPoundSign;   // Does a vector item in this
                                            // vector contain a "#"

    bool                  m_hasPercentSign; // Does a vector item in this
                                            // vector contain a "%"

}; // end STILVectorBlock class


// inline functions
//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline bool STILVectorBlock::getHasPoundSign() const { return m_hasPoundSign; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline bool STILVectorBlock::getHasPercentSign() const { return m_hasPercentSign; }


#endif
