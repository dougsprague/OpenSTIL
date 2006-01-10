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


#include "stilcom.h"                  // Common macros, typedefs

#include "stilpatternexec.h"      // Patternexec dcls & defs

#include <list>                   // STL Linked List Interface
#include "stilcomstr.h"

using std::list;



//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILPatternExec object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILPatternExec::STILPatternExec() :
              STILBlock(PatternExec)
{

  TRACEID("STILPatternExec::STILPatternExec",SEV_4);

} // end STILPatternExec::STILPatternExec


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILPatternExec object from another STILPatternExec
//!
//!\param   arg STILPatternExec object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILPatternExec::STILPatternExec(const STILPatternExec & arg) :
              STILBlock(arg)   // base class
{

  TRACEID("STILPatternExec::STILPatternExec[copy]",SEV_4);

} // end STILPatternExec::STILPatternExec


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILPatternExec object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILPatternExec::~STILPatternExec() {

  TRACEID("STILPatternExec::~STILPatternExec",SEV_4);

} // end STILPatternExec::~STILPatternExec


//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator for a STILPatternExec object.
//!
//!\param   arg Source object to assign into this target object
//!
//!\return  (STILPatternExec &)
//!
//--------------------------------------------------------------------------
STILPatternExec &  STILPatternExec::operator=(const STILPatternExec & arg) {

  TRACEID("STILPatternExec::operator=",SEV_4);

  //! Copy the base class
  STILBlock::operator=(arg);

  return *this;

} // end STILPatternExec::operator=


//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILPatternExec object
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILPatternExec::init() {

  TRACEID("STILPatternExec::init",SEV_4);

  STILBlock::init(m_type); // Init base class

} // end STILPatternExec::init


//--------------------------------------------------------------------------
//!
//!\brief   Write the STILPatternExec object to a FILE
//!
//!\param   p_fout       FILE * of output file
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILPatternExec::write(FILE * p_fout) const {

  TRACEID("STILPatternExec::write()",SEV_4);

  ConstIterator   entity_iter = constIterator();  // get an entity iterator for this block

  // report if the PatternExec has semantic errors
  if (getSemanticErrors()) {
     fprintf(p_fout,"// **** The following PatternExec has semantic errors ****\n");
  }

  fprintf(p_fout,"PatternExec %s {\n",m_name.c_str());

  while (entity_iter.isValid()) {
    (*entity_iter).write(p_fout,3);
    entity_iter++;   // iterate to next entry
  } // end while loop over all entities

  fprintf(p_fout,"} // End PatternExec\n");

} // end STILPatternExec::write


//--------------------------------------------------------------------------
//!
//!\brief   Does this PatternExec reference the specified PatternBurst name
//!
//!\param    refname The PatternBurst name to check
//!
//!\return  (bool) true if the PatternExec is valid, and references the
//!                     requested PatternBurst name
//!
//----------------------------------------------------------------------
bool  STILPatternExec::referencesPatternBurst(const sstring & refname) const {

  TRACEID("STILPatternExec::referencesPatternBurst",SEV_4);

  // Only process PatternExecs which were semantically good
  if (getSemanticErrors()) return(false);

  ConstIterator   entity_iter = constIterator();  // get an entity iterator for this block

  while (entity_iter.isValid()) {

    if ((*entity_iter).getType() == PatternBurstRef) {
       if (refname == (*entity_iter).getValue())
            return(true);
       else return(false);
    }
    entity_iter++;   // iterate to next entry
  } // end while loop over all entities

  MSG(SEV_T,("All PatternExecs must have a PatternBurst reference"));
  return(false);  // prevent compiler warning

} // end STILPatternExec::referencesPatternBurst


