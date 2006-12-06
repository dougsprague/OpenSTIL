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


#include "stilcom.h"                  // Common macros, typedefs

#include "stilterminationitem.h"
#include "stilsignal.h"

#include "stilcomstr.h"


//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILTerminationItem object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILTerminationItem::STILTerminationItem() :
                m_sigRef(),
                m_termination(UndefinedTermination)
{

  TRACEID("STILTerminationItem::STILTerminationItem",SEV_4);

} // end STILTerminationItem::STILTerminationItem

//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILTerminationItem object from another STILTerminationItem
//!
//!\param   arg  STILTerminationItem object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILTerminationItem::STILTerminationItem(const STILTerminationItem & arg) :
                m_sigRef(arg.m_sigRef),
                m_termination(arg.m_termination)
{

  TRACEID("STILTerminationItem::STILTerminationItem[copy]",SEV_4);

} // end STILTerminationItem::STILTerminationItem


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILTerminationItem object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILTerminationItem::~STILTerminationItem() {

  TRACEID("STILTerminationItem::~STILTerminationItem",SEV_4);

} // end STILTerminationItem::~STILTerminationItem


//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator for a STILTerminationItem object.
//!
//!\param   arg  Source object to assign into this target object
//!
//!\return  (STILTerminationItem &)
//!
//--------------------------------------------------------------------------
STILTerminationItem &  STILTerminationItem::operator=(const STILTerminationItem & arg) {

  TRACEID("STILTerminationItem::operator=",SEV_4);

  m_sigRef = arg.m_sigRef;
  m_termination = arg.m_termination;

  return *this;

} // end STILTerminationItem::operator=

//--------------------------------------------------------------------------
//!
//!\brief   Write the STILTerminationItem object to a FILE
//!
//!\param   pOutFile       FILE * of output file
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILTerminationItem::write(FILE * pOutFile, LONG indentation) const {

  TRACEID("STILTerminationItem::write()",SEV_4);

  //! Write the termination item
  fprintf(pOutFile,"%*s%s ",indentation," ",m_sigRef.getText().c_str() );

  //! Write the termination item
  switch (m_termination)  {
    case TerminateHigh :
                              fprintf(pOutFile, "TerminateHigh;\n");
                              break;
    case TerminateLow  :
                              fprintf(pOutFile, "TerminateLow;\n");
                              break;
    case TerminateOff  :
                              fprintf(pOutFile, "TerminateOff;\n");
                              break;
    case TerminateUnknown  :
                              fprintf(pOutFile, "TerminateUnknown;\n");
                              break;
    // This doesn't seem necessary: (keep just in case)
    //default : MSG(SEV_I,("Termination state is undefined"));
    //         break;

  } // end switch


} // end STILTerminationItem::write

//--------------------------------------------------------------------------
//!
//!\brief   Init (clear) the STILTerminationItem object
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------
void STILTerminationItem::init()  {

  TRACEID("STILTerminationItem::init()",SEV_4);

  m_sigRef.init();
  m_termination = UndefinedTermination;
}
