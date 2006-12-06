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

#ifndef STILMacroDef_H
#define STILMacroDef_H

#include "stilpatternblock.h"  // STIL PatternBlock Interface (base class)

//---------------------------------------------------------------------------
//!\brief STILMacroDef Class Interface
//!
//! The STILMacroDef Class is the interface for STIL MacroDef block
//!
//!
//!
//---------------------------------------------------------------------------
class STILMacroDef : public STILPatternBlock {

  // - Public members
  public:

    // - Default Constructor
    STILMacroDef();

    // - Copy Constructor
    STILMacroDef(const STILMacroDef &);

    // - Destructor
    virtual ~STILMacroDef();

    // - Assignment operator
    STILMacroDef & operator=(const STILMacroDef &);

    // - Initialize this STILMacroDef object.
    void init();

    // - Write out this object to a given FILE
    virtual void write(FILE * pOutFile, LONG indentation=0) const;


  // Private members
  private:

}; // end STILMacroDef class

#endif
