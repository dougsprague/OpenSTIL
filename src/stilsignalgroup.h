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

#ifndef STILSignalGroup_H
#define STILSignalGroup_H


#include "stilsignalblock.h"    // STIL SignalBlock base class
#include "stilsigrefexpr.h"     // STIL sigref_expr class

//---------------------------------------------------------------------------
//!\brief STILSignalGroup Class Interface
//!
//! The STILSignalGroup class is associated with the individual entries within
//!  a STIL "SignalGroups" block
//!
//!
//---------------------------------------------------------------------------
class STILSignalGroup : public STILSignalBlock {

  // - Global std::ostream << operator as friend to output STILSignalGroup object
  friend std::ostream& operator<<( std::ostream &os, const STILSignalGroup &);

  // - Public members
  public:

    // - Default Constructor
    STILSignalGroup();

    // - Copy Constructor
    STILSignalGroup(const STILSignalGroup &);

    // - Destructor
    virtual ~STILSignalGroup();

    // - Assignment Operator
    STILSignalGroup & operator=(const STILSignalGroup &);

    // - Initialize this STILSignalGroup object.
    void        init();

    // - Write out this object to a given FILE
    virtual void write(FILE * pOutFile, LONG indentation=0) const;



    // - Member functions to set/get a signal expression
    void              setSigRefExpr(const STILSigRefExpr &) ;
    STILSigRefExpr *  getSigRefExpr();

  // Private members
  private:

    // Store as
    STILSigRefExpr              m_sigRefExpr;


}; // end STILSignalGroup class


// Inline functions
//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
inline void              STILSignalGroup::setSigRefExpr(const STILSigRefExpr & e) {
  m_sigRefExpr = e;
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
inline STILSigRefExpr *  STILSignalGroup::getSigRefExpr() { return &m_sigRefExpr; }

#endif
