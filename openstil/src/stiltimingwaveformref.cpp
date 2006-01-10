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


#include "stilcom.h"
#include "stiltimingwaveformref.h"

#include "stilcomstr.h"


//-----------------------------------------------------------------------------
//!
//!\brief  Default constructor
//!
//!\param
//!
//!\return
//!
//-----------------------------------------------------------------------------
STILTimingWaveformRef::STILTimingWaveformRef()
:       STILEntity(TimingWaveformRef),
        m_TIM(""),
        m_WFT(""),
        m_WAV(""),
        m_WFC(""),
        m_text("")
{
  TRACEID("STILTimingWaveformRef::STILTimingWaveformRef(default)",SEV_4);
}

//-----------------------------------------------------------------------------
//!
//!\brief  Construct a STILTimingWaveformRef object from another
//!                TimingWaveformRef object
//!
//!\param  twr TimingWFT to add
//!
//!\return
//!
//-----------------------------------------------------------------------------
STILTimingWaveformRef::STILTimingWaveformRef(const STILTimingWaveformRef & twr)
:       STILEntity(twr),
        m_TIM(twr.m_TIM),
        m_WFT(twr.m_WFT),
        m_WAV(twr.m_WAV),
        m_WFC(twr.m_WFC),
        m_text(twr.m_text)
{
  TRACEID("STILTimingWaveformRef::STILTimingWaveformRef(copy ctor)",SEV_4);
}

//-----------------------------------------------------------------------------
//!
//!\brief  Destructor
//!
//!\param
//!
//!\return
//!
//-----------------------------------------------------------------------------
STILTimingWaveformRef::~STILTimingWaveformRef()
{
  TRACEID("STILTimingWaveformRef::~STILTimingWaveformRef",SEV_4);
}

//-----------------------------------------------------------------------------
//!
//!\brief  Equals operator
//!
//!\param  twr Source TWFR to copy
//!
//!\return  (STILTimingWaveformRef&)
//!
//-----------------------------------------------------------------------------
STILTimingWaveformRef & STILTimingWaveformRef::operator=(const STILTimingWaveformRef & twr)
{
  TRACEID("STILTimingWaveformRef::operator=",SEV_4);

  //! Copy the base class
  STILEntity::operator=(twr);

  //! Set the text representation
  m_text = twr.m_text;

  //! Copy the parts
  m_TIM = twr.m_TIM;
  m_WFT = twr.m_WFT;
  m_WAV = twr.m_WAV;
  m_WFC = twr.m_WFC;

  return *this;
}

//-----------------------------------------------------------------------------
//!
//!\brief  initialize the object
//!
//!\param
//!
//!\return  (void)
//!
//-----------------------------------------------------------------------------
void STILTimingWaveformRef::init(void)
{
  TRACEID("STILTimingWaveformRef::init",SEV_4);

  STILEntity::init(m_type); // Init base class

  m_text = "";
  m_TIM  = "";
  m_WFT  = "";
  m_WAV  = "";
  m_WFC  = "";
}

//-----------------------------------------------------------------------------
//!
//!\brief  set the text representation based on TIM, WFT, WAV, and WFC
//!
//!\param
//!
//!\return  (void)
//!
//-----------------------------------------------------------------------------
void STILTimingWaveformRef::setText(void)
{
  TRACEID("STILTimingWaveformRef::setText",SEV_4);

  m_text = "";
  if (m_TIM.size()) m_text = m_TIM;
  if (m_WFT.size()) {
    if (m_text.size()) m_text += ("." + m_WFT);
    else m_text = m_WFT;
  }
  if (m_WAV.size()) {
    if (m_text.size()) m_text += ("." + m_WAV);
    else m_text = m_WAV;
  }
  if (m_WFC.size()) {
    if (m_text.size()) m_text += ("." + m_WFC);
    else m_text = m_WFC;
  }

}

//-----------------------------------------------------------------------------
//!
//!\brief  set the TIM member of this Inherit object
//!
//!\param  str the TIM reference
//!
//!\return  (void)
//!
//-----------------------------------------------------------------------------
void STILTimingWaveformRef::setTIM(const sstring str)
{
  TRACEID("STILTimingWaveformRef::setTIM",SEV_4);

  if (m_TIM.size()) { MSG(SEV_E,("TIM member was previously set to %s,\n"
                                  "    New definition of %s is ignored.",
                                  m_TIM.c_str(),
                                  str.c_str() )); }
  else m_TIM = str;

  //! Update the text member
  setText();
}

//-----------------------------------------------------------------------------
//!
//!\brief  set the WFT member of this Inherit object
//!
//!\param  str  the WFT reference
//!
//!\return  (void)
//!
//-----------------------------------------------------------------------------
void STILTimingWaveformRef::setWFT(const sstring str)
{
  TRACEID("STILTimingWaveformRef::setWFT",SEV_4);

  if (m_WFT.size()) { MSG(SEV_E,("WFT member was previously set to %s,\n"
                                  "    New definition of %s is ignored.",
                                  m_WFT.c_str(),
                                  str.c_str() )); }
  else m_WFT = str;

  //! Update the text member
  setText();
}

//-----------------------------------------------------------------------------
//!
//!\brief  set the WAV member of this Inherit object
//!
//!\param  str The WAV reference
//!
//!\return  (void)
//!
//-----------------------------------------------------------------------------
void STILTimingWaveformRef::setWAV(const sstring str)
{
  TRACEID("STILTimingWaveformRef::setWAV",SEV_4);

  if (m_WAV.size()) { MSG(SEV_E,("WAV member was previously set to %s,\n"
                                  "    New definition of %s is ignored.",
                                  m_WAV.c_str(),
                                  str.c_str() )); }
  else m_WAV = str;

  //! Update the text member
  setText();
}

//-----------------------------------------------------------------------------
//!
//!\brief  set the WFC member of this Inherit object
//!
//!\param  str The WFC reference
//!
//!\return  (void)
//!
//-----------------------------------------------------------------------------
void STILTimingWaveformRef::setWFC(const sstring str)
{
  TRACEID("STILTimingWaveformRef::setWFC",SEV_4);

  if (m_WFC.size()) { MSG(SEV_E,("WFC member was previously set to %s,\n"
                                  "    New definition of %s is ignored.",
                                  m_WFC.c_str(),
                                  str.c_str() )); }
  else m_WFC = str;

  //! Update the text member
  setText();
}

