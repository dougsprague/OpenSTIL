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
#include "stilsignaltype.h"   // STIL SignalType Interface


//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILSignalType object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSignalType::STILSignalType() :
               STILBlock    (UndefinedEntity),
               termination  (UndefinedTermination),
               defaultstate (UndefinedDefaultState),
               base         (UndefinedBase),
               basewfcs     (""),
               alignment    (UndefinedAlignment),
               scanin       (-1),
               scanout      (-1),
               databitcount (0)
  {

  TRACEID("STILSignalType::STILSignalType",SEV_4);

} // end STILSignalType::STILSignalType


//--------------------------------------------------------------------------
//!
//!\brief   Construct a STILSignalType object given a STILEntity::Type
//!
//!\param   t STILEntity::Type
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSignalType::STILSignalType(Type t) :
               STILBlock    (t),
               termination  (UndefinedTermination),
               defaultstate (UndefinedDefaultState),
               base         (UndefinedBase),
               basewfcs     (""),
               alignment    (UndefinedAlignment),
               scanin       (-1),
               scanout      (-1),
               databitcount (0)
  {

  TRACEID("STILSignalType::STILSignalType(Type)",SEV_4);

} // end STILSignalType::STILSignalType(Type)


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILSignalType object from another STILSignalType
//!
//!\param   st  STILSignalType object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSignalType::STILSignalType(const STILSignalType & st) :
               STILBlock    (st),
               termination  (st.termination),
               defaultstate (st.defaultstate),
               base         (st.base),
               basewfcs     (st.basewfcs),
               alignment    (st.alignment),
               scanin       (st.scanin),
               scanout      (st.scanout),
               databitcount (st.databitcount)
  {

  TRACEID("STILSignalType::STILSignalType",SEV_4);

} // end STILSignalType::STILSignalType


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILSignalType object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSignalType::~STILSignalType() {

  TRACEID("STILSignalType::~STILSignalType",SEV_4);

} // end STILSignalType::~STILSignalType


//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator.
//!
//!\param   st  Source object to assign this object from
//!
//!\return  (STILSignalTyoe&)
//!
//--------------------------------------------------------------------------
STILSignalType &  STILSignalType::operator=(const STILSignalType & st) {

  TRACEID("STILSignalType::operator=",SEV_4);

  //! Copy the base class
  STILBlock::operator=(st);

  //! Copy data members
  termination  = st.termination;
  defaultstate = st.defaultstate;
  base         = st.base;
  basewfcs     = st.basewfcs;
  alignment    = st.alignment;
  scanin       = st.scanin;
  scanout      = st.scanout;
  databitcount = st.databitcount;

  return *this;

} // end STILSignalType::operator=


//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILSignalType object
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILSignalType::init() {

  TRACEID("STILSignalType::init()",SEV_4);

  //! Initialize the base class
  STILBlock::init(m_type);

  //! Initialize members
  termination  = UndefinedTermination;
  defaultstate = UndefinedDefaultState;
  base         = UndefinedBase;
  basewfcs     = "";
  alignment    = UndefinedAlignment;
  scanin       = -1;
  scanout      = -1;
  databitcount = 0;

} // end STILSignalType::init


//--------------------------------------------------------------------------
//!
//!\brief   Write the STILSignalType object to a FILE
//!
//!\param   p_fout       FILE * of output file
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILSignalType::write(FILE * p_fout) {

  TRACEID("STILSignalType::write()",SEV_4);

  Iterator            entity_iter;
  entity_iter = iterator();  // get an entity iterator for this block

  BOOLEAN printed_first_entry(FALSE);

  //! Write common Signal/SignalGroup block data
  while (entity_iter.isValid()) {
    if (!printed_first_entry) {
      fprintf(p_fout," {\n");
      printed_first_entry = TRUE;
    }
    if ((*entity_iter).isSimple()) { (*entity_iter).write(p_fout,4); }
    else {
      MSG(SEV_S,("Invalid entry (%d) for this block type",(*entity_iter).getType()));
    } // end else

    entity_iter++;   // iterate to next entry

  } // end while loop over all entities

  if (printed_first_entry) { fprintf(p_fout,"  }\n"); }
  else                     { fprintf(p_fout,";\n"); }

} // end STILSignalType::write


//--------------------------------------------------------------------------
//!
//!\brief   Convert a Termination enumeration to a sstring equivilant
//!
//!\param   t  Termination enumeration
//!
//!\return  (const sstring &)
//!
//--------------------------------------------------------------------------
const sstring &  STILSignalType::convertTermination(STILTermination t) {

  TRACEID("STILSignalType::convertTermination()",SEV_4);

  static sstring s("??");

  switch (t) {
    case TerminateHigh     :  s = "TerminateHigh";      break;
    case TerminateLow      :  s = "TerminateLow";       break;
    case TerminateOff      :  s = "TerminateOff";       break;
    case TerminateUnknown  :  s = "TerminateUnknown";   break;
  }
  return s;


} // end STILSignalType::convertTermination


//--------------------------------------------------------------------------
//!
//!\brief   Convert a DefaultState enumeration to a sstring equivilant
//!
//!\param    ds DefaultState enumeration
//!
//!\return  (const sstring &)
//!
//--------------------------------------------------------------------------
const sstring &  STILSignalType::convertDefaultState(STILDefaultState ds) {

  TRACEID("STILSignalType::convertDefaultState()",SEV_4);

  static sstring s("??");

  switch (ds) {
    case ForceUp   :  s = "ForceUp";       break;
    case ForceDown :  s = "ForceDown";      break;
    case ForceOff  :  s = "ForceOff";      break;
  }
  return s;


} // end STILSignalType::convertDefaultState


//--------------------------------------------------------------------------
//!
//!\brief   Convert a Base enumeration to a sstring equivilant
//!
//!\param   b  Base enumeration
//!
//!\return  (const sstring &)
//!
//--------------------------------------------------------------------------
const sstring &  STILSignalType::convertBase(STILBase b) {

  TRACEID("STILSignalType::convertBase()",SEV_4);

  static sstring s("??");

  switch (b) {
    case Hex    :  s = "Hex";    break;
    case Dec    :  s = "Dex";    break;
    case WFC    :  s = "WFC";    break;
  }
  return s;


} // end STILSignalType::convertBase


//--------------------------------------------------------------------------
//!
//!\brief   Convert a Alignment enumeration to a sstring equivilant
//!
//!\param    u  Alignment enumeration
//!
//!\return  (const sstring &)
//!
//------------------------------------------------------------------------
const sstring &  STILSignalType::convertAlignment(STILAlignment u) {

  TRACEID("STILSignalType::convertAlignment()",SEV_4);

  static sstring s("??");

  switch (u) {
    case MSB    :  s = "MSB";       break;
    case LSB    :  s = "LSB";       break;
  }
  return s;


} // end STILSignalType::convertAlignment


