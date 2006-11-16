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

#ifndef STILHeader_H
#define STILHeader_H

#include "stilcomstr.h"


#include "stilcom.h"               //! Common library
#include "stilblock.h"         //! STIL Block base class
#include "stilhistory.h"       //! STIL History Interface

//---------------------------------------------------------------------------
//!\brief  STILHeader Class Interface
//!
//! The STILHeader Class is the interface for STIL Header blocks
//!
//!
//!
//---------------------------------------------------------------------------
class STILHeader : public STILBlock {

  // - Public members
  public:

    // - Default Constructor
    STILHeader();

    // - Copy Constructor
    STILHeader(const STILHeader &);

    // - Destructor
    virtual ~STILHeader();

    // - Assignment operator
    STILHeader & operator=(const STILHeader &);

    // - Initialize this STILHeader object.
    void        init();

    // - Write out Header to a given FILE
    virtual void write(FILE * pOutFile, LONG indentation=0) const;


    // - Get/Set the current Title
    const sstring & getTitle() const;
    void        setTitle(const sstring &);

    // - Get/Set the current Date
    const sstring & getDate() const;
    void           setDate(const sstring &);

    // - Get/Set the current Source
    const sstring & getSource() const;
    void           setSource(const sstring &);

    // - Get/New the History block (new used for writing)
    const STILHistory * getHistory() const;
    void                setHistory(const STILHistory &);


  // Private members
  private:

    sstring                 m_title;           // STIL Header::Title
    sstring                 m_date  ;          // STIL Header::Date
    sstring                 m_source;          // STIL Header::Source
    STILHistory             m_history;         // STIL Header::History

}; // end STILHeader class

// Inline functions
//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline const sstring & STILHeader::getTitle() const { return m_title; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
inline void           STILHeader::setTitle(const sstring & t) {
  m_title = t;
  addEntity(Title,"Title",t);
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
inline const sstring & STILHeader::getDate() const { return m_date; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
inline void           STILHeader::setDate(const sstring & d) {
  m_date = d;
  addEntity(Date,"Date",d);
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
inline const sstring & STILHeader::getSource() const { return m_source; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
inline void           STILHeader::setSource(const sstring & s) {
  m_source = s;
  addEntity(Source,"Source",s);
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
inline const STILHistory *  STILHeader::getHistory() const{ return &m_history; }



#endif
