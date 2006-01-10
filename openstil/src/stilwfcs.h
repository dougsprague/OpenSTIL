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
//!
//---------------------------------------------------------------------------
class STILWFCS : public STILEntity {

  public :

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

  private:

    // - List of STILWFCSItems. Each item represents a grouping: for example,
    // If the WFCS was "V { <sigref> = /r3 01 PXX0 /wNP X; } we would have:
    //   [0] = /r3 01
    //   [1] = PXX0
    //   [2] = /wNP
    //   [3] = X
    std::vector<STILWFCSItem> m_WFCItemList;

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
inline    void STILWFCS::addWFCSItem (const STILWFCSItem& wfcsi) { m_WFCItemList.push_back(wfcsi); }

#endif
