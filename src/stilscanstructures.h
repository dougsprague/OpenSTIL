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

#ifndef STILScanStructures_H
#define STILScanStructures_H

#include "stilcom.h"         // Common
#include "stilcomstr.h"
#include "stilblock.h"       // STIL Block common base class
#include "stilscanchain.h"   // STIL ScanStructure class

#include <list>              // STL doubly linked list class


//---------------------------------------------------------------------------
//!\brief STILScanStructures Class Interface
//!
//! A ScanStructures block is a collection of waveform-character to event/ScanStructures
//!  definitions. The ScanStructures values may be explicit or they may be a variable
//!  name, whose value is defined via the Category and Selector blocks.
//! ScanStructures blocks are referenced by the PatternBurst
//!
//!
//!
//---------------------------------------------------------------------------
class STILScanStructures : public STILBlock {

  // - Global std::ostream << operator as friend to output STILScanStructures object
  friend std::ostream& operator<<( std::ostream &os, const STILScanStructures &);

  public:

    // - Default Constructor
    STILScanStructures();

    // - Copy Constructor
    STILScanStructures(const   STILScanStructures &);

    // - Destructor which frees storage associated to a STILScanStructures object
    virtual ~STILScanStructures();

    // - Assignment operator
    STILScanStructures & operator=(const STILScanStructures &);

    // - Member function to initialize an object (default is global domain name)
    void                        init(const sstring& domain="");

    // - Member function to write the object
    virtual void write(FILE * pOutFile, LONG indentation=0) const;


    // - Member function to add a ScanChain entity
    void                        addScanChain(const STILScanChain&);

  private:

    // - Member function to update Entity list pointers to link list nodes
    void updateEntityList();

    std::list<STILScanChain> m_scList;

}; // end STILScanStructures class


#endif


