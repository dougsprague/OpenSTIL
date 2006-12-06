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

#ifndef STILShift_H
#define STILShift_H

#include "stilblock.h"         // STIL Block Interface (base class)
#include "stilpatternblock.h"  // STIL PatternBlock Interface

//---------------------------------------------------------------------------
//!\brief  STILShift Class Interface
//!
//! The STILShift Class is the interface for STIL Shift block
//!
//!
//---------------------------------------------------------------------------
class STILShift : public STILPatternBlock  {

  // - Public members
  public:

    // - Default Constructor
    STILShift();

    // - Construct given some entity type
    STILShift(Type t);

    // - Copy Constructor
    STILShift(const STILShift &);

    // - Destructor
    virtual ~STILShift();

    // - Assignment operator
    STILShift & operator=(const STILShift &);

    // - Initializer
    void init();

    // - Write contents to a file
    virtual void write(FILE * pOutFile, LONG indentation=0) const;


    // - Set the number of times to shift
    void setCount (unsigned int times);

    // - Get the number of times to shift
    unsigned int getCount() const;

  // Private section
  private:
    unsigned int m_count;

}; // end STILShift class

//Inline functions
//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
inline void STILShift::setCount (unsigned int times)  {
  m_count = times;
}

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline unsigned int STILShift::getCount () const  { return m_count; }

#endif
