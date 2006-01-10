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

#include "stilwfcsitem.h"

#include "stilcomstr.h"


//-------------------------------------------------------------------
//!
//!\brief Default constructor for STILWFCSItem class
//!
//!\param
//!
//!\return
//!
//------------------------------------------------------------------
STILWFCSItem::STILWFCSItem()
: STILEntity(STILEntity::WFCSItem),
  m_escType(Undefined),
  m_rc(-1)
{
  TRACEID("STILWFCSItem::STILWFCSItem_ctor",SEV_4);
}

//-----------------------------------------------------------------
//!
//!\brief Copy constructor for STIWFCSItem class
//!
//!\param w  The wfcs to copy
//!
//!\return
//!
//-------------------------------------------------------------------
STILWFCSItem::STILWFCSItem(const STILWFCSItem & w)
: STILEntity(w),
  m_escType(w.m_escType),
  m_rc(w.m_rc)
{
  TRACEID("STILWFCSItem::STILWFCSItem_copyctor",SEV_4);
}

//-----------------------------------------------------------------
//!
//!\brief Destructor for STIWFCSItem class
//!
//!\param
//!
//!\return
//!
//-------------------------------------------------------------------
STILWFCSItem::~STILWFCSItem()
{
  TRACEID("STILWFCSItem::~STILWFCSItem",SEV_4);
}

//-----------------------------------------------------------------
//!
//!\brief  Equals operator for STIWFCSItem class
//!
//!\param  w  The WFCSItem to copy
//!
//!\return (STILWFCSItem&)
//-------------------------------------------------------------------
STILWFCSItem & STILWFCSItem::operator=(const STILWFCSItem & w)
{
  TRACEID("STILWFCSItem::operator=",SEV_4);

  STILEntity::operator=(w);
  m_escType = w.m_escType;
  m_rc = w.m_rc;

  return *this;
}

//-----------------------------------------------------------------
//!
//!\brief Initialize a WFCSItem object
//!
//!\param
//!
//!\return (void)
//!
//-----------------------------------------
void STILWFCSItem::init()
{
  TRACEID("STILWFCSItem::init",SEV_4);

  STILEntity::init(STILEntity::WFCSItem);
  setValue("");
  m_escType = Undefined;
  m_rc = -1;

}

//-----------------------------------------------------------------
//!
//!\brief  Expand repeated WFCs and return the expanded
//!
//!\param
//!
//!\return (const sstring &)
//-----------------------------------------
const sstring STILWFCSItem::expandRepeat (void) const  {

  TRACEID("STILWFCSItem:expandRepeat",SEV_4);

  if (m_escType != Repeat) {
//    MSG(SEV_W,("Expanding sstring without any repeats: %s",getParseInfo().c_str() ));
    return getValue();
  }

  sstring expanded = "";
  for (LONG i = 0; i < m_rc; ++i)  expanded += getValue();
  return expanded;


}
