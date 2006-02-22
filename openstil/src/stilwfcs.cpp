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
 *     Revision 1.4  2006/02/22 21:55:54  joel1234567
 *     Fixed vector processing error
 *
 *     Revision 1.3  2006/02/22 20:43:51  joel1234567
 *     segfault due to missing c_str() in err msg
 *
 *     Revision 1.2  2006/02/20 13:34:22  dsprague
 *     Support backslash l in WFCS objects
 *
 *     Revision 1.1.1.1  2006/01/10 18:53:41  joel1234567
 *     Initial checkin
 *
 *
 *****************************************************************************/

#include "stilwfcs.h"

#include "stilcomstr.h"
#include <vector>

using std::vector;

//-------------------------------------------------------------------
//!
//!\brief default constructor for STILWFCS class
//!
//!\param
//!
//!\return
//!
//------------------------------------------------------------------
STILWFCS::STILWFCS()
: STILEntity(STILEntity::WFCS),
  m_WFCItemList(),
  m_backSlashLCount(UndefinedBackSlashL)
{
  TRACEID("STILWFCS::STILWFCS_ctor",SEV_4);
}

//-----------------------------------------------------------------
//!
//!\brief copy constructor for STIWFCS class
//!
//!\param w   The wfcs to copy
//!
//!\return
//!
//-------------------------------------------------------------------
STILWFCS::STILWFCS(const STILWFCS & w)
: STILEntity(w),
  m_WFCItemList(w.m_WFCItemList),
  m_backSlashLCount(w.m_backSlashLCount)
{
  TRACEID("STILWFCS::STILWFCS_copyctor",SEV_4);
}

//-----------------------------------------------------------------
//!
//!\brief Destructor for STIWFCS class
//!
//!\param
//!
//!\return
//!
//-------------------------------------------------------------------
STILWFCS::~STILWFCS()
{
  TRACEID("STILWFCS::~STILWFCS",SEV_4);
}

//-----------------------------------------------------------------
//!
//!\brief   Equals operator for STIWFCS class
//!
//!\param   w  The WFCS to copy
//!
//!\return  STILWFCS&
//!
//-------------------------------------------------------------------
STILWFCS & STILWFCS::operator=(const STILWFCS & w)
{
  TRACEID("STILWFCS::operator=",SEV_4);

  STILEntity::operator=(w);
  m_WFCItemList     = w.m_WFCItemList;
  m_backSlashLCount = w.m_backSlashLCount;

  return *this;
}

//-----------------------------------------------------------------
//!
//!\brief  Initialize a WFCS object
//!
//!\param  (void)
//!
//!\return (void)
//!
//-------------------------------------------------------------------
void STILWFCS::init()
{
  TRACEID("STILWFCS::init",SEV_4);

  STILEntity::init(STILEntity::WFCS);
  setValue("");
  m_WFCItemList.clear();
  m_backSlashLCount = UndefinedBackSlashL;

}

//-----------------------------------------------------------------
//!
//!\brief  Expand a WFCS object, removing all /r repeats
//!
//!\param
//!
//!\return (const sstring)
//!
//-----------------------------------------------------------------
const sstring STILWFCS::expand(void) const  {
  TRACEID("STILWFCS::expand=",SEV_4);

  vector<STILWFCSItem>::const_iterator  iter(m_WFCItemList.begin());
  vector<STILWFCSItem>::const_iterator  last_iter(m_WFCItemList.end());
  sstring expanded = "";
  static BOOLEAN  msgflag(false);
  STILWFCSItem::STILESC_TYPE escType;

  while (iter != last_iter)  {

    escType = (*iter).getEscapeType();
    switch (escType) {
      // no escape type
      case STILWFCSItem::Undefined :
        // No expansion required on this WFCS Item
        expanded += (*iter).getValue();
        break;

      case STILWFCSItem::Repeat :
        expanded += (*iter).expandRepeat();
        break;

      case STILWFCSItem::DBC :
        if (!msgflag) {
          // NOTE: for now...just ignore this \l construct but ultimately we
          //       will need to process this and make it available to the API
          //       interface in some fashion.  Don't see the need for this
          //       in general for STIL processing so must investigate.
          //       As part of processing this construct...we need to switch our
          //       WFCS processing over to fulling processing the wfcs object
          //       and not processing the wfcs sstring (and re-parsing).
          MSG(SEV_W,("STUBBED: Ignoring \\l flag in WFCS %s. Subsequent messages suppressed. \n"
                     "Remove this message once \\l processing of WRCS objects is supported in the API.",
                     getParseInfo().c_str()));
          msgflag = true;
        }
        break;

      default:
        MSG(SEV_T, ("Encountered unrecognized WFCS entry: %s (type=%d)",
                   (*iter).getValue().c_str(),
                   (*iter).getEscapeType() ));

    }
    ++iter;

  }

  return expanded;
}

