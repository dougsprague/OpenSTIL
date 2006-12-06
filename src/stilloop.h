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

#ifndef STILLoop_H
#define STILLoop_H


#include "stilblock.h"         // STIL Block Interface (base class)
#include "stilpatternblock.h"  // STIL PatternBlock Interface

//---------------------------------------------------------------------------
//!\brief STILLoop Class Interface
//!
//! The STILLoop Class is the interface for STIL Loop block
//!
//!
//!
//---------------------------------------------------------------------------
class STILLoop : public STILPatternBlock  {

  // - Public members
  public:

    // - Default Constructor
    STILLoop();

    // - Construct given some entity type
    STILLoop(STILEntity::Type t);

    // - Copy Constructor
    STILLoop(const STILLoop &);

    // - Destructor
    virtual ~STILLoop();

    // - Assignment operator
    STILLoop & operator=(const STILLoop &);

    // - Initializer
    void init();

    // - Write contents to a file
    virtual void write(FILE * pOutFile, LONG indentation=0) const;


    // - Set the number of times to loop
    void setCount (unsigned int times);

    // - Get the number of times to loop
    unsigned int getCount ();

  // Private section
  private:

    unsigned int m_count;

}; // end STILLoop class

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
inline void STILLoop::setCount (unsigned int times)  {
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
inline unsigned int STILLoop::getCount ()  { return m_count; }

#endif
