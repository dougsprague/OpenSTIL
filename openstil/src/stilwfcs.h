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
 *     Revision 1.5  2006/04/28 05:24:56  dsprague
 *     * Finish off support for backslash L functionality
 *
 *     Revision 1.4  2006/03/01 16:09:10  joel1234567
 *     Small fix to doxygen generated output formatting
 *
 *     Revision 1.3  2006/02/28 21:05:00  joel1234567
 *     Fixed problem evaluating signals arrays arranged in decreasing order
 *
 *     Revision 1.2  2006/02/20 13:34:22  dsprague
 *     Support backslash l in WFCS objects
 *
 *     Revision 1.1.1.1  2006/01/10 18:53:41  joel1234567
 *     Initial checkin
 *
 *
 *****************************************************************************/

#ifndef STILWFCS_H
#define STILWFCS_H

#include "stilcom.h"
#include "stilcomstr.h"
#include <vector>

#include "stilentity.h"
#include "stilwfcsitem.h"

//---------------------------------------------------------------------------
//!\brief  STILWFCS Class Interface
//!
//! The STILWFCS class holds a sstring of WFC characters
//!
//! Example:
//! <pre>
//! Timing ABCTiming {
//!    WaveformTable waveformsExample {
//!       Period '100ns';
//!       Waveforms {
//!          ALLIOS {
//!            +--+ <----- This is a STILWFCS
//!            |01|{ '0ns' D/U; }
//!            +--+
//!
//!            +--+ <----- This is also a STILWFCS
//!            |LH|{ '0ns' Z; '25ns' L/H; }
//!            +--+
//!          }
//!       }
//!    }
//! }
//! </pre>
//!
//! Another example:
//! <pre>
//! Pattern ABCPattern {
//!    W waveformsExample;
//!                 +--------------+             +----+
//!    V { ALLIOS = | \\r5 0 001100;|  MOREPINS = |XXX;| }
//!                 +--------------+             +----+
//!                       /|\                      /|\
//!                        |                        |
//!                   These are all STILWFCS'-------|
//!                        |
//!                       \|/
//!                 +-------------+
//!    V { ALLIOS = |00000 001100;| }
//!                 +-------------+
//! }
//! </pre>
//!
//!
//---------------------------------------------------------------------------
class STILWFCS : public STILEntity {

  public :

    //! Various Types of STIL objects
    enum Type { UndefinedBackSlashL = -1 };

    // - Default constructor
    STILWFCS();

    // - Copy constructor
    STILWFCS(const STILWFCS&);

    // - Destructor
    virtual ~STILWFCS();

    // - Assignment Operator
    STILWFCS & operator=(const STILWFCS &);

    // - Init/reset an object
    void init();

    // - Add a WFCSItem to the list
    //  * NOTE: May want to eventually make this private, depending on how
    //      much the API user is going to need it down the line (should
    //      maybe be transparent??)
    void addWFCSItem (const STILWFCSItem& wfcsi);

    // - Expand the sstring, removing all /r repeats, and return it
    const sstring expand(void) const;

    // - Get the backslash L count (if any) for this WFCS
    LONG getBackSlashLCount(void) const;

  private:

    // - List of STILWFCSItems. Each item represents a grouping: for example,
    // If the WFCS was "V { <sigref> = /r3 01 PXX0 /wNP X; } we would have:
    //   [0] = /r3 01
    //   [1] = PXX0
    //   [2] = /wNP
    //   [3] = X
    std::vector<STILWFCSItem> m_WFCItemList;

    // if this WFCS has a \l then this is it's value (-1 == undefined)
    LONG m_backSlashLCount;
};

//--------------------------------------------------------------------------
//!
//!\brief STILWFCS::addWFCSItem()
//!
//!\param const STILWFCSItem &
//!
//!\return (void)
//!
//-------------------------------------------------------------------------
inline    void STILWFCS::addWFCSItem (const STILWFCSItem& wfcsi) {
  m_WFCItemList.push_back(wfcsi);
  if (wfcsi.getEscapeType() == STILWFCSItem::DBC) { 
    m_backSlashLCount = atol(wfcsi.getValue().substr(2).c_str());
  }
}

//--------------------------------------------------------------------------
//!
//!\brief STILWFCS::getBackSlashLCount()
//!
//!\param (void)
//!
//!\return (LONG)
//!
//-------------------------------------------------------------------------
inline LONG STILWFCS::getBackSlashLCount() const {
  return m_backSlashLCount;
}
#endif
