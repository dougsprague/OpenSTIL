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

#include "stilpatternburstblock.h"

#include <list>                   // STL Linked List Interface
#include "stilcomstr.h"

using std::list;



//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILPattternBurstBlock object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILPatternBurstBlock::STILPatternBurstBlock() :
              STILBlock(Pattern_or_PatternBurst),   // default block type
              m_termsList()
{

  TRACEID("STILPatternBurstBlock::STILPatternBurstBlock",SEV_4);

} // end STILPatternBurstBlock::STILPatternBurstBlock


//--------------------------------------------------------------------------
//!
//!\brief   Constructor for a STILPatternBurstBlock object which sets the
//!              Entity type
//!
//!\param   t STILType
//!
//!\return
//!
//--------------------------------------------------------------------------
STILPatternBurstBlock::STILPatternBurstBlock(STILEntity::Type t) :
              STILBlock(t),  // Explicit block type (PatternBurst)
              m_termsList()
{

  TRACEID("STILPatternBurstBlock::STILPatternBurstBlock",SEV_4);

} // end STILPatternBurstBlock::STILPatternBurstBlock


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILPatternBurstBlock object from another STILPatternBurstBlock
//!
//!\param   arg STILPatternBurstBlock object to construct from
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
STILPatternBurstBlock::STILPatternBurstBlock(const STILPatternBurstBlock & arg) :
              STILBlock(arg),   // base class
              m_termsList(arg.m_termsList)
{

  TRACEID("STILPatternBurstBlock::STILPatternBurstBlock[copy]",SEV_4);

  updateEntityList();
} // end STILPatternBurstBlock::STILPatternBurstBlock


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILPatternBurstBlock object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILPatternBurstBlock::~STILPatternBurstBlock() {

  TRACEID("STILPatternBurstBlock::~STILPatternBurstBlock",SEV_4);

} // end STILPatternBurstBlock::~STILPatternBurstBlock


//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator for a STILPatternBurstBlock object.
//!
//!\param   arg Source object to assign into this target object
//!
//!\return  (StilPatternBurstBlock &)
//!
//--------------------------------------------------------------------------
STILPatternBurstBlock &  STILPatternBurstBlock::operator=(const STILPatternBurstBlock & arg) {

  TRACEID("STILPatternBurstBlock::operator=",SEV_4);

  //! Copy the base class
  STILBlock::operator=(arg);
  m_termsList = arg.m_termsList;

  updateEntityList();

  return *this;

} // end STILPatternBurstBlock::operator=


//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILPatternBurstBlock object
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILPatternBurstBlock::init() {

  TRACEID("STILPatternBurstBlock::init",SEV_4);

  STILBlock::init(m_type); // Init base class

  // Clear the terms list
  m_termsList.clear();

} // end STILPatternBurstBlock::init


//--------------------------------------------------------------------------
//!
//!\brief   Write the STILPatternBurstBlock object to a FILE
//!
//!\param   p_fout       FILE * of output file
//!\param   indentation  Current block indent in the output file
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILPatternBurstBlock::write(FILE * p_fout, LONG indentation) const {

  TRACEID("STILPatternBurstBlock::write()",SEV_4);

  static char       whitespace[] = "";
  ConstIterator     entity_iter;
  STILTerminations* p_terminations;

  entity_iter = constIterator();  // get an entity iterator for this block

  if (entity_iter.isValid()) {
     fprintf(p_fout,"%*s%s {\n",indentation,whitespace,m_name.c_str());
     while (entity_iter.isValid()) {
       if ((*entity_iter).isSimple()) {
          (*entity_iter).write(p_fout,indentation+3);
       } else  {
         //! Determine the entity type and process accordingly
         switch ((*entity_iter).getType()) {
           case Termination :
             p_terminations = (STILTerminations *)(&(*entity_iter));
             p_terminations->write(p_fout);
             break;
           default:
             MSG(SEV_S,("Invalid entry (%d) for this block type",(*entity_iter).getType()));
             break;
         }
       }
       entity_iter++;   // iterate to next entry
     } // end while loop over all entities
     fprintf(p_fout,"%*s} \n",indentation,whitespace);
  } else {
     fprintf(p_fout,"%*s%s;\n",indentation,whitespace,m_name.c_str());
  }

} // end STILPatternBurstBlock::write

//--------------------------------------------------------------------------
//!
//!\brief   Add the STILTerminations object to a PatList/PatternBurst block
//!
//!\param   term The Terminations object to add
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILPatternBurstBlock::addTermination(const STILTerminations& term)  {

  TRACEID("STILPatternBurstBlock::write()",SEV_4);

  //! Add the new STILTerminations object to the end of the list
  m_termsList.push_back(term);

  //! Add a pointer to this new termination object in the entity list
  addEntity(m_termsList.back());

}

//--------------------------------------------------------------------------
//!
//!\brief   Correct the pointers from the entity list to the link list data
//!              after a copy constructor or an assignment operator
//!
//!\param
//!
//!\return  (void)
//!
//------------------------------------------------------------------------
void STILPatternBurstBlock::updateEntityList() {

  TRACEID("STILPatternBurstBlock::updateEntityList",SEV_4);

  list<STILEntity *>::iterator  e_begin(m_entityList.begin());
  list<STILEntity *>::iterator  e_end(m_entityList.end());

  list<STILTerminations>::iterator   t_begin(m_termsList.begin());
  list<STILTerminations>::iterator   t_end(m_termsList.end());

  //! Base class (STILBlock) has taken care of copying all simple entries
  //! in the entity list.  Now this class must take care of updating all
  //! non-simple entry pointers

  //! loop through all entities
  while (e_begin != e_end) {
    //! if this entity is complex entry allocate then adjust it's pointer
    //! to point to the correct copy of the entity.
    if ((*e_begin)->getType() > __COMPLEX__STIL__ENTITIES) {
      //! Determine the entity type and process accordingly
      switch ((**e_begin).getType()) {
        case Terminations :
          //! Ensure we still have a valid block left
          if (t_begin == t_end) {
            MSG(SEV_T,("Internal error...too few Termination blocks available."));
          }
          *e_begin = &(*t_begin);    // Point to copied termination block
          t_begin++;                 // Move to next termination block
          break;
        case PatList :
          // we dont need this- its already taken care of in stilpatternburst
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type",(**e_begin).getType()));
          break;

      } // end switch
    } // end if
    e_begin++;
  }

  //! Ensure there were not any extra blocks left over
  if (t_begin != t_end) {
    MSG(SEV_T,("Internal error...too many Termination blocks available."));
  }

} // end STILPatternBurstBlock::updateEntityList

