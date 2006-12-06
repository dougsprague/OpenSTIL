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

#ifndef STILSpec_H
#define STILSpec_H


#include "stilcom.h"           // Common library
#include "stilblock.h"         // STIL Block base class
#include "stilcategory.h"      // STIL Category Interface
#include "stilvariable.h"      // STIL Variable Interface

//---------------------------------------------------------------------------
//!\brief  STILSpec Class Interface
//!
//! The STILSpec Class is the interface for STIL Spec blocks
//!
//!
//---------------------------------------------------------------------------
class STILSpec : public STILBlock {

  // - Public members
  public:

    // - Default Constructor
    STILSpec();

    // - Copy Constructor
    STILSpec(const STILSpec &);

    // - Destructor
    virtual ~STILSpec();

    // - Assignment operator
    STILSpec & operator=(const STILSpec &);

    // - Initialize this STILSpec object.
    void        init();

    // - Write out Spec to a given FILE
    virtual void write(FILE * pOutFile, LONG indentation=0) const;


    //***This got the title from when it was 'Header' class-
    //***do we need a 'getCategory' function or is it handled by parser?
    // ****need to check it out- it should be handled in the parser
    // - Get/Set the current Title
    //const sstring & getTitle() const;
    //void        setTitle(const sstring &);
    //also had date, source and history info

    // - Add a new Category block
    void addCategory(const STILCategory &);

    // - Add a new Variable block
    void addVariable(const STILVariable &);


  // Private members
  private:

    // **NOTE** following scalars must be made lists to support multiple
    //          entries per Spec block
    STILCategory           m_category;        // STIL Spec::Category
    STILVariable           m_variable;        // STIL Spec::Variable

}; // end STILSpec class

#endif
