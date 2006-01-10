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


#include "stilpatlist.h"

#include "stilcomstr.h"
#include <list>

using std::list;

//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILPatList object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILPatList::STILPatList() :
               STILBlock(PatList),
               m_patListList()
{

  TRACEID("STILPatList::STILPatList",SEV_4);

} // end STILPatList::STILPatList


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILPatList object from another STILPatList
//!
//!\param   arg  STILPatList object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILPatList::STILPatList(const STILPatList & arg) :
                   STILBlock   (arg             ),   // base class
                   m_patListList(arg.m_patListList)
{

  TRACEID("STILPatList::STILPatList[copy]",SEV_4);

  // The copy constructor invokes the base class STILBlock copy constructor
  //  to copy all of the entities within this block. For simple entities it
  //  new's storage for the copies. For Pattern_or_PatternBurst blocks it
  //  copies the pointer to the entities. The m_patListList initializer will
  //  create new copies of the link list data. Now we must update the
  //  block entity pointers to the new link list data.
  updateEntityList();

} // end STILPatList::STILPatList


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILPatList object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILPatList::~STILPatList() {

  TRACEID("STILPatList::~STILPatList",SEV_4);

} // end STILPatList::~STILPatList


//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator for a STILPatList object.
//!
//!\param   arg Source object to assign into this target object
//!
//!\return  (StilPatList &)
//!
//--------------------------------------------------------------------------
STILPatList &  STILPatList::operator=(const STILPatList & arg) {

  TRACEID("STILPatList::operator=",SEV_4);

  //! Copy the base class
  STILBlock::operator=(arg);

  //! Copy members
  m_patListList = arg.m_patListList;

  //! Update the Entity list pointers to the new link list nodes
  updateEntityList();

  return *this;

} // end STILPatList::operator=


//--------------------------------------------------------------------------
//!
//!\brief   Correct the pointers from the entity list to the link list data
//!              after a copy constructor or an assignment operator
//!
//!\param     (void)
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILPatList::updateEntityList() {

  TRACEID("STILPatList::updateEntityList",SEV_4);

  list<STILEntity *>::iterator     e_begin(m_entityList.begin());
  list<STILEntity *>::iterator     e_end(m_entityList.end());

  list<STILPatternBurstBlock>::iterator p_begin(m_patListList.begin());
  list<STILPatternBurstBlock>::iterator p_end(m_patListList.end());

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
        case Pattern_or_PatternBurst :
          //! Ensure we still have a valid block left
          if (p_begin == p_end) {
            MSG(SEV_T,("Internal error...too few PatternBurstBlock blocks available."));
          }
          *e_begin = &(*p_begin);    // Point to copied PatternBurstBlock block
          p_begin++;                 // Move to next PatternBurstBlock block
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type",(**e_begin).getType()));
          break;

      } // end switch
    } // end if
    e_begin++;
  }

  //! Ensure there were not any extra blocks left over
  if (p_begin != p_end) {
    MSG(SEV_T,("Internal error...too many PatternBurstBlock blocks available."));
  }

} // end STILPatList::updateEntityList


//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILPatList object
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILPatList::init() {

  TRACEID("STILPatList::init",SEV_4);

  STILBlock::init(m_type); // Init base class

  // clear the patlist-items
  m_patListList.clear();

} // end STILPatList::init


//--------------------------------------------------------------------------
//!
//!\brief   Write the STILPatList object to a FILE
//!
//!\param   p_fout       FILE * of output file
//!\param   indentation  Current block indent in the output file
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILPatList::write(FILE * p_fout, LONG indentation) const {

  TRACEID("STILPatList::write",SEV_4);

  static char        whitespace[] = "";
  STILPatternBurstBlock*  p_patternburstblock;
  ConstIterator      entity_iter = constIterator();  // get an entity iterator for this block

  // Ensure that the PatList is not empty
  if (!entity_iter.isValid()) {
     MSG(SEV_S,("[make -T] There are no PatList objects"));
  } else {

     fprintf(p_fout,"%*sPatList { \n",indentation,whitespace);

     while (entity_iter.isValid()) {
       if ((*entity_iter).isSimple()) { (*entity_iter).write(p_fout,indentation+3); }
       else {

         //! Determine the entity type and process accordingly
         switch ((*entity_iter).getType()) {
            case Pattern_or_PatternBurst :
              p_patternburstblock = (STILPatternBurstBlock *)(&(*entity_iter));
              p_patternburstblock->write(p_fout,indentation+3);
              break;
            default:
              MSG(SEV_S,("Invalid entry (%d) for this block type",(*entity_iter).getType()));
              break;

         } // end switch

       } // end else

       entity_iter++;   // iterate to next entry

     } // end while loop over all entities

     fprintf(p_fout,"%*s} // end PatList \n",indentation,whitespace);
  }

} // end STILPatList::write


//--------------------------------------------------------------------------
//!
//!\brief   Add a PatternBurstBlock to the list
//!             -This adds a block of SignalGroups, MacroDefs, etc, to the
//!              PatList
//!
//!\param     (STILPatternBurstBlock) A PatList block (Pattern or PatternBurst)
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILPatList::addBlock(const STILPatternBurstBlock& block) {

  TRACEID("STILPatList::addBlock",SEV_4);

  // Store the block in the linked list.
  m_patListList.push_back(block);

  // Store the address of the block in the Entity list
  addEntity(m_patListList.back());

} // end STILPatList::addBlock


//--------------------------------------------------------------------------
//!
//!\brief   See if a specified name matches any of the PatternBurstBlock names
//!
//!\param     (const sstring&) The name to search for
//!
//!\return  /:(bool) True if a name match is found

//!
//--------------------------------------------------------------------
bool  STILPatList::locate_inPatList(const sstring& name) const {

  TRACEID("STILPatList::locate_inPatList",SEV_4);

  ConstIterator  entity_iter = constIterator(); // iterate over PatList entities

  // Ensure that the PatList is not empty
  while (entity_iter.isValid()) {
     if ((*entity_iter).getType() == Pattern_or_PatternBurst) {
        if ((*entity_iter).getName() == name) return(true);
     }
     entity_iter++;
  }
  return(false);

} // end STILPatList::locate_inPatList

