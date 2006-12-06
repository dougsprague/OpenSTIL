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



#include "stilcom.h"                // Common macros, typedefs
#include "stilprocedures.h"     // STIL Block Interface

#include "stilcomstr.h"
#include <list>

using std::list;


//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILProcedures object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILProcedures::STILProcedures() :
               STILBlock(Procedures),
               m_procedureList()

             {

  TRACEID("STILProcedures::STILProcedures",SEV_4);

} // end STILProcedures::STILProcedures


//--------------------------------------------------------------------------
//!
//!\brief   Constructor from some given entity type
//!
//!\param   t STILType
//!
//!\return
//!
//--------------------------------------------------------------------------
STILProcedures::STILProcedures(Type t) :
               STILBlock(t),
               m_procedureList()

             {

  TRACEID("STILProcedures::STILProcedures(Type)",SEV_4);

} // end STILProcedures::STILProcedures


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILProcedures object from another STILProcedures
//!
//!\param   s  STILProcedures object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILProcedures::STILProcedures(const STILProcedures & s) :
                            STILBlock(s),
                            m_procedureList(s.m_procedureList)
                        {

  TRACEID("STILProcedures::STILProcedures",SEV_4);

  //! Update all complex entries in the entity list
  updateEntityList();

} // end STILProcedures::STILProcedures


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILProcedures object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILProcedures::~STILProcedures() {

  TRACEID("STILProcedures::~STILProcedures",SEV_4);

} // end STILProcedures::~STILProcedures


//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator.
//!
//!\param   s  Source object to assign this object from
//!
//!\return  (STILProcedures &)
//!
//--------------------------------------------------------------------------
STILProcedures &  STILProcedures::operator=(const STILProcedures & s) {

  TRACEID("STILProcedures::operator=",SEV_4);

  //! Copy the base class
  STILBlock::operator=(s);

  m_procedureList = s.m_procedureList;

  //! Update all complex entries in the entity list
  updateEntityList();

  return *this;

} // end STILProcedures::operator=


//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILProcedures object
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILProcedures::init() {

  TRACEID("STILProcedures::init()",SEV_4);

  //! Init the base class
  STILBlock::init(m_type);

  //! Clear out the list
  m_procedureList.clear();

} // end STILProcedures::init

//--------------------------------------------------------------------------
//!
//!\brief   Write the STILProcedures object to a FILE
//!
//!\param   pOutFile       FILE * of output file
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILProcedures::write(FILE * pOutFile, LONG indentation) const {

  TRACEID("STILProcedures::write()",SEV_4);

  static char whitespace[] = "";
  fprintf(pOutFile, "%*sProcedures %s ", indentation,
                                       whitespace,
                                       m_name.c_str() );

  STILBlock::write(pOutFile, indentation);


} // end STILProcedures::write


//--------------------------------------------------------------------------
//!
//!\brief   Update all complex entries in the entity list
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILProcedures::updateEntityList() {

  TRACEID("STILProcedures::updateEntityList",SEV_4);

  list<STILEntity *>::iterator     el_begin(m_entityList.begin());
  list<STILEntity *>::iterator     el_end  (m_entityList.end());

  list<STILProcedure>::iterator    proc_begin(m_procedureList.begin());
  list<STILProcedure>::iterator    proc_end  (m_procedureList.end());

  //! Base class (STILBlock) has taken care of copying all simple entries
  //! in the entity list.  Now this class must take care of updating all
  //! non-simple entry pointers

  //! loop through all entities
  while (el_begin != el_end) {
    //! if this entity is complex entry allocate then adjust it's pointer
    //! to point to the correct copy of the entity.
    if ((*el_begin)->getType() > __COMPLEX__STIL__ENTITIES) {
      //! Determine the entity type and process accordingly
      switch ((**el_begin).getType()) {
        case Procedure :
          //! Ensure we still have a valid procedure block left
          if (proc_begin == proc_end) {
            MSG(SEV_T,("Internal error...too few Procedure blocks available."));
          }
          *el_begin = &(*proc_begin);   // Point to copied procedure block
          proc_begin++;                 // Move to next procedure block
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type",(**el_begin).getType()));
          break;

      } // end switch
    } // end if
    el_begin++;
  }

  //! Ensure there were not any extra procedure blocks left over
  if (proc_begin != proc_end) {
    MSG(SEV_T,("Internal error...too many Procedures blocks available."));
  }

} // end STILProcedures::updateEntityList

//--------------------------------------------------------------------------
//!
//!\brief   Add a STILProcedure to this object
//!
//!\param   p Procedure to add
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILProcedures::addProcedure(const STILProcedure & p) {

  TRACEID("STILProcedures::addProcedure",SEV_4);

  //! Add the new STILProcedure object to the end of the list
  m_procedureList.push_back(p);

  //! Add a pointer to this new STILProcedure object to the entity list
  addEntity(m_procedureList.back());

} // end STILProcedures::addProcedure


