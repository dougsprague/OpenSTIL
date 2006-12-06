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


#include "stilcom.h"           // Common macros, typedefs
#include "stilsignal.h"   // STIL Signal Interface

#include "stilcomstr.h"



//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILSignal object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSignal::STILSignal() :
               STILSignalBlock(Signal),
               m_usage(UndefinedUsage),
               m_firstIndex(-1),
               m_lastIndex(-1),
               m_id(-1)
             {

  TRACEID("STILSignal::STILSignal",SEV_4);

} // end STILSignal::STILSignal


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILSignal object from another STILSignal
//!
//!\param   s  STILSignal object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSignal::STILSignal(const STILSignal & s) :
                                   STILSignalBlock(s),
                                   m_usage(s.m_usage),
                                   m_firstIndex(s.m_firstIndex),
                                   m_lastIndex(s.m_lastIndex),
                                   m_id(s.m_id)
                               {

  TRACEID("STILSignal::STILSignal",SEV_4);

} // end STILSignal::STILSignal


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILSignal object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSignal::~STILSignal() {

  TRACEID("STILSignal::~STILSignal",SEV_4);

} // end STILSignal::~STILSignal


//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator.
//!
//!\param   s Source object to assign this object from
//!
//!\return  (STILSignal &)
//!
//--------------------------------------------------------------------------
STILSignal &  STILSignal::operator=(const STILSignal & s) {

  TRACEID("STILSignal::operator=",SEV_4);

  //! Copy the base class
  STILSignalBlock::operator=(s);

  //! Copy data members
  m_usage      = s.m_usage;
  m_firstIndex = s.m_firstIndex;
  m_lastIndex  = s.m_lastIndex;
  m_id         = s.m_id;

  return *this;

} // end STILSignal::operator=


//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILSignal object
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILSignal::init() {

  TRACEID("STILSignal::init()",SEV_4);

  STILSignalBlock::init(); // Init base class

  m_usage      = UndefinedUsage;
  m_firstIndex = -1;
  m_lastIndex  = -1;
  m_id         = -1;

} // end STILSignal::init


//--------------------------------------------------------------------------
//!
//!\brief   Write the STILSignal object to a FILE
//!
//!\param   pOutFile     FILE * to write output
//!         indentation  The number of formatting indentation spaces
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILSignal::write(FILE * pOutFile, LONG indentation) const {

  TRACEID("STILSignal::write()",SEV_4);

  char tmp[64] = "";
  static char whitespace[] = "";

  //! if this is an array then build up index specification
  if (m_firstIndex != -1) {
    if (m_firstIndex == m_lastIndex) {
      sprintf(tmp,"[%d]",m_firstIndex);
    }
    else {
      sprintf(tmp,"[%d..%d]",m_firstIndex,m_lastIndex);
    }
  }

  //! Write signal information
  fprintf(pOutFile,"%*s%s%s %s",indentation,whitespace,m_name.c_str(),tmp,convertUsage(m_usage).c_str());

  STILBlock::write(pOutFile, indentation);

} // end STILSignal::write


//--------------------------------------------------------------------------
//!
//!\brief   Convert a Usage enumeration to a sstring equivilant
//!
//!\param   u Usage enumeration
//!
//!\return  (const sstring &)
//!
//--------------------------------------------------------------------------
const sstring &  STILSignal::convertUsage(Usage u) {

  TRACEID("STILSignal::write()",SEV_4);

  static sstring s("??");

  switch (u) {
    case In     :  s = "In";       break;
    case Out    :  s = "Out";      break;
    case InOut  :  s = "InOut";    break;
    case Supply :  s = "Supply";   break;
    case Pseudo :  s = "Pseudo";   break;
  }
  return s;


} // end STILSignal::convertUsage

//--------------------------------------------------------------------------
//!
//!\brief    Set the base Signal data members to the SignalGroup base values
//!              (when flattening from SignalGroups into a SignalList, the
//!               Signals in the List take on the attributes of the SignalGroup)
//!
//!\param    p_sb Ptr to the base block (& attributes)
//!
//!\return  void
//!
//----------------------------------------------------------------------
void STILSignal::resetBaseValues (const STILSignalBlock* p_sb)
{

  TRACEID("STILSignal::resetBaseValues()",SEV_4);

  setBase        ( p_sb->getBase(), p_sb->getBaseWFCS()      );
  setAlignment   ( p_sb->getAlignment()   );
  setScanIn      ( p_sb->getScanIn()      );
  setScanOut     ( p_sb->getScanOut()     );
  setDataBitCount( p_sb->getDataBitCount());
  setTermination ( p_sb->getTermination() );
  setDefaultState( p_sb->getDefaultState());

}
