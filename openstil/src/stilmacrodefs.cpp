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
#include "stilmacrodefs.h"     // STIL Block Interface

#include "stilcomstr.h"
#include <list>

using std::list;


//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILMacroDefs object.
//!
//!\param     None
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
STILMacroDefs::STILMacroDefs() :
               STILBlock(MacroDefs),
               m_macroDefList()

             {

  TRACEID("STILMacroDefs::STILMacroDefs",SEV_4);

} // end STILMacroDefs::STILMacroDefs


//--------------------------------------------------------------------------
//!
//!\brief   Constructor from some given entity type
//!
//!\param     None
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
STILMacroDefs::STILMacroDefs(Type t) :
               STILBlock(t),
               m_macroDefList()

             {

  TRACEID("STILMacroDefs::STILMacroDefs(Type)",SEV_4);

} // end STILMacroDefs::STILMacroDefs


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILMacroDefs object from another STILMacroDefs
//!
//!\param     1. (const STILMacroDefs &) - STILMacroDefs object to construct from
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
STILMacroDefs::STILMacroDefs(const STILMacroDefs & s) :
                            STILBlock(s),
                            m_macroDefList(s.m_macroDefList)
                        {

  TRACEID("STILMacroDefs::STILMacroDefs",SEV_4);

  //! Update all complex entries in the entity list
  updateEntityList();

} // end STILMacroDefs::STILMacroDefs


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILMacroDefs object.
//!
//!\param     None
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
STILMacroDefs::~STILMacroDefs() {

  TRACEID("STILMacroDefs::~STILMacroDefs",SEV_4);

} // end STILMacroDefs::~STILMacroDefs


//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator.
//!
//!\param     1 - Source object to assign this object from
//!
//!\return  (STILMacroDefs &)
//!
//--------------------------------------------------------------------------
STILMacroDefs &  STILMacroDefs::operator=(const STILMacroDefs & s) {

  TRACEID("STILMacroDefs::operator=",SEV_4);

  //! Copy the base class
  STILBlock::operator=(s);

  m_macroDefList = s.m_macroDefList;

  //! Update all complex entries in the entity list
  updateEntityList();

  return *this;

} // end STILMacroDefs::operator=


//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILMacroDefs object
//!
//!\param     None
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILMacroDefs::init() {

  TRACEID("STILMacroDefs::init()",SEV_4);

  //! Init the base class
  STILBlock::init(m_type);

  //! Clear out the list
  m_macroDefList.clear();

} // end STILMacroDefs::init

//--------------------------------------------------------------------------
//!
//!\brief   Write the STILMacroDefs object to a FILE
//!
//!\param   p_fout       FILE * of output file
//!\param   indentation  Current block indent in the output file
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILMacroDefs::write(FILE * p_fout) const {

  TRACEID("STILMacroDefs::write()",SEV_4);

  STILMacroDef  * p_macrodef;

  ConstIterator  entity_iter;

  entity_iter = constIterator();  // get an entity iterator for this block

  //! Write start of "MacroDefs" block
  fprintf(p_fout,"MacroDefs %s {\n",m_name.c_str());

  //! While macrodefs exist
  while (entity_iter.isValid()) {
    if ((*entity_iter).isSimple()) { (*entity_iter).write(p_fout,2); }
    else {

      //! Determine the entity type and process accordingly
      switch ((*entity_iter).getType()) {
        case MacroDef :
          p_macrodef= (STILMacroDef *)(&(*entity_iter));
          p_macrodef->write(p_fout, 2);
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this \"MacroDefs\" block type",(*entity_iter).getType()));
          break;

      } // end switch

    } // end else

    entity_iter++;   // iterate to next entry

  } // end while loop over all entities

  fprintf(p_fout,"} // End MacroDefs Block %s\n",m_name.c_str());

} // end STILMacroDefs::write


//--------------------------------------------------------------------------
//!
//!\brief   Update all complex entries in the entity list
//!
//!\param     None
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILMacroDefs::updateEntityList() {

  TRACEID("STILMacroDefs::updateEntityList",SEV_4);

  list<STILEntity *>::iterator     el_begin(m_entityList.begin());
  list<STILEntity *>::iterator     el_end  (m_entityList.end());

  list<STILMacroDef>::iterator    macr_begin(m_macroDefList.begin());
  list<STILMacroDef>::iterator    macr_end  (m_macroDefList.end());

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
        case MacroDef :
          //! Ensure we still have a valid macrodef block left
          if (macr_begin == macr_end) {
            MSG(SEV_T,("Internal error...too few MacroDef blocks available."));
          }
          *el_begin = &(*macr_begin);   // Point to copied macrodef block
          macr_begin++;                 // Move to next macrodef block
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type",(**el_begin).getType()));
          break;

      } // end switch
    } // end if
    el_begin++;
  }

  //! Ensure there were not any extra macrodef blocks left over
  if (macr_begin != macr_end) {
    MSG(SEV_T,("Internal error...too many MacroDefs blocks available."));
  }

} // end STILMacroDefs::updateEntityList

//--------------------------------------------------------------------------
//!
//!\brief   Add a STILMacroDef to this object
//!
//!\param     1. (const STILMacroDef &) - MacroDef to add
//!
//!\return  void
//!
//--------------------------------------------------------------------------
void STILMacroDefs::addMacroDef(const STILMacroDef & m) {

  TRACEID("STILMacroDefs::addMacroDef",SEV_4);

  //! Add the new STILMacroDef object to the end of the list
  m_macroDefList.push_back(m);

  //! Add a pointer to this new STILMacroDef object to the entity list
  addEntity(m_macroDefList.back());

} // end STILMacroDefs::addMacroDef


