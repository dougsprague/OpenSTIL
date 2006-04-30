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
 *     Revision 1.3  2006/03/01 16:09:10  joel1234567
 *     Small fix to doxygen generated output formatting
 *
 *     Revision 1.2  2006/02/28 21:05:00  joel1234567
 *     Fixed problem evaluating signals arrays arranged in decreasing order
 *
 *     Revision 1.1.1.1  2006/01/10 18:53:41  joel1234567
 *     Initial checkin
 *
 *
 *****************************************************************************/

#ifndef STILWFCSITEM_H
#define STILWFCSITEM_H

#include "stilcom.h"
#include "stilcomstr.h"
#include "stilentity.h"

//---------------------------------------------------------------------------
//!\brief STILWFCSItem Class Interface
//!
//! The STILWFCSItem class holds a sstring of WFC characters, with a desciption
//! of the escape character and the WFC's. A List of these objects make up a
//! completed vector data line(s).
//!
//! Example:
//! <pre>
//! Pattern ABCPattern {
//!    W waveformsExample;
//!                 +------+-------+--------+
//!    V { ALLIOS = | \\r5 0|001100;| \\r10 1;| }
//!                 +------+-------+--------+
//!                    /|\    /|\     /|\
//!                     |      |       |
//!          Each of these is an individual STILWFCSItem.
//!          Altogether, they make up a single STILWFCS.
//!
//! }
//! </pre>
//!
//!
//---------------------------------------------------------------------------
class STILWFCSItem : public STILEntity {

  public :
    // - Escape sequence attribute
    enum STILESC_TYPE {
               Undefined, //!< Never set
               WFC,       //!< WaveformChar notation
               Repeat,    //!< Repeat WFC's
               Hex,       //!< Hex notation
               HexLocal,  //!< Locally defined Hex
               Dec,       //!< Dec notation
               DecLocal,  //!< Locally defined Dec notation
               DBC        //!< Data bit count, /l
    };

    // - Default constructor
    STILWFCSItem();

    // - Copy constructor
    STILWFCSItem(const STILWFCSItem&);

    // - Destructor
    virtual ~STILWFCSItem();

    // - Assignment Operator
    STILWFCSItem & operator=(const STILWFCSItem &);

    // - Init/reset an object
    void init();

    // - Set/Get the escape type
    void setEscapeType (const STILESC_TYPE& et);
    STILESC_TYPE getEscapeType () const;

    // - Set/Get the repeat count
    void setRepeatCount(const LONG& i);
    LONG getRepeatCount(void);

    // - Expand repeated WFCs and return the expanded
    const sstring expandRepeat (void) const;

  private :
    // - Hold the escape type (/r, /w, etc)
    STILESC_TYPE m_escType;

    // - The repeat count (default = -1)
    LONG m_rc;

};

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return (void)
//!
//-------------------------------------------------------------------------
inline     void STILWFCSItem::setEscapeType (const STILESC_TYPE& et)  { m_escType = et; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//-------------------------------------------------------------------------
inline     STILWFCSItem::STILESC_TYPE STILWFCSItem::getEscapeType () const { return m_escType; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return (void)
//!
//-------------------------------------------------------------------------
    // - Set/Get the repeat count
inline     void STILWFCSItem::setRepeatCount(const LONG& i)  { m_rc = i; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//-------------------------------------------------------------------------
inline     LONG STILWFCSItem::getRepeatCount(void)           { return m_rc; }

#endif
