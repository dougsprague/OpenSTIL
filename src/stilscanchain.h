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

#ifndef STILScanChain_H
#define STILScanChain_H

#include "stilcom.h"             // Common
#include "stilcomstr.h"
#include "stilblock.h"           // STIL Block common base class
#include "stilnamelist.h"


//---------------------------------------------------------------------------
//!\brief STILScanChain Class Interface
//!
//!
//!
//!
//---------------------------------------------------------------------------
class STILScanChain : public STILBlock {

  public:

    // - The scan inversion type, may be 0 or 1 (-1 if undefined)
    typedef BOOLEAN STILScanInversionType;

    // - Default Constructor
    STILScanChain();

    // - Copy Constructor
    STILScanChain(const   STILScanChain &);

    // - Destructor which frees storage associated to a STILScanChain object
    virtual ~STILScanChain();

    // - Assignment operator
    STILScanChain & operator=(const STILScanChain &);

    // - Member function to initialize an object (default is global domain name)
    void                        init(const sstring& domain="");

    // - Member function to write the object
    virtual void write(FILE * pOutFile, LONG indentation=0) const;

    // - Member functions to set/get ScanLength
    void setScanLength(LONG);
    LONG getScanLength() const;

    // - Member functions to set/get ScanOutLength
    void setScanOutLength(LONG);
    LONG getScanOutLength() const;

    // - Member functions to set/get ScanCells
    void setScanCells(const STILNameList&);
    const STILNameList& getScanCells() const;

    // - Member functions to set/get ScanIn
    void setScanIn(const sstring&);
    const sstring& getScanIn() const;

    // - Member functions to set/get ScanOut
    void setScanOut(const sstring&);
    const sstring& getScanOut() const;

    // - Member functions to set/get ScanMasterClock
    void setScanMasterClock(const STILNameList&);
    const STILNameList& getScanMasterClock() const;

    // - Member functions to set/get ScanSlaveClock
    void setScanSlaveClock(const STILNameList&);
    const STILNameList& getScanSlaveClock() const;

    // - Member functions to set/get ScanInversion
    void setScanInversion(STILScanInversionType);
    STILScanInversionType getScanInversion() const;

  private:

    LONG m_scanLen;
    LONG m_scanOutLen;
    STILNameList m_scanCells;
    sstring m_scanIn;
    sstring m_scanOut;
    STILNameList m_scanMasterClk;
    STILNameList m_scanSlaveClk;
    STILScanInversionType m_scanInv;


}; //end class STILScanChain

// Inlines: ///////////////////////////////////////////////////////////////////
//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
inline void STILScanChain::setScanLength(LONG sl)            { m_scanLen = sl; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline LONG STILScanChain::getScanLength() const             { return m_scanLen; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
inline void STILScanChain::setScanOutLength(LONG sol)        { m_scanOutLen = sol; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline LONG STILScanChain::getScanOutLength() const          { return m_scanOutLen; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
inline void STILScanChain::setScanCells(const STILNameList& sc)    { m_scanCells = sc; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline const STILNameList& STILScanChain::getScanCells() const     { return m_scanCells; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
inline void STILScanChain::setScanIn(const sstring& si)       { m_scanIn = si; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline const sstring& STILScanChain::getScanIn() const        { return m_scanIn; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
inline void STILScanChain::setScanOut(const sstring& so)       { m_scanOut = so; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline const sstring& STILScanChain::getScanOut() const        { return m_scanOut; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
inline void STILScanChain::setScanMasterClock(const STILNameList& smc) { m_scanMasterClk = smc; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline const STILNameList& STILScanChain::getScanMasterClock() const   { return m_scanMasterClk; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
inline void STILScanChain::setScanSlaveClock(const STILNameList& ssc)  { m_scanSlaveClk = ssc; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline const STILNameList& STILScanChain::getScanSlaveClock() const    { return m_scanSlaveClk; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
inline void STILScanChain::setScanInversion(STILScanChain::STILScanInversionType si) { m_scanInv = si; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline STILScanChain::STILScanInversionType STILScanChain::getScanInversion() const  { return m_scanInv; }

#endif
