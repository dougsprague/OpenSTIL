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


#include "stilpatternburst.h"

#include "stilcomstr.h"
#include <list>

using std::list;

//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILPatternBurst object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILPatternBurst::STILPatternBurst() :
               STILPatternBurstBlock(PatternBurst),
               m_patListLists()
{

  TRACEID("STILPatternBurst::STILPatternBurst",SEV_4);

} // end STILPatternBurst::STILPatternBurst


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILPatternBurst object from another STILPatternBurst
//!
//!\param   arg STILPatternBurst object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILPatternBurst::STILPatternBurst(const STILPatternBurst & arg) :
                   STILPatternBurstBlock(arg),  // base class
                   m_patListLists(arg.m_patListLists)
{

  TRACEID("STILPatternBurst::STILPatternBurst[copy]",SEV_4);

  // The copy constructor invokes the base class STILPatternBurstBlock copy constructor
  //  to copy all of the entities within this block. For simple entities it
  //  new's storage for the copies. For PatList blocks it
  //  copies the pointer to the entities. The m_patListLists initializer will
  //  create new copies of the link list data. Now we must update the
  //  block's entity pointers to the new link list data.
  updateEntityList();

} // end STILPatternBurst::STILPatternBurst


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILPatternBurst object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILPatternBurst::~STILPatternBurst() {

  TRACEID("STILPatternBurst::~STILPatternBurst",SEV_4);

} // end STILPatternBurst::~STILPatternBurst


//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator for a STILPatternBurst object.
//!
//!\param   arg Source object to assign into this target object
//!
//!\return  (StilPatternBurst &)
//!
//--------------------------------------------------------------------------
STILPatternBurst &  STILPatternBurst::operator=(const STILPatternBurst & arg) {

  TRACEID("STILPatternBurst::operator=)",SEV_4);

  //! Copy the base class
  STILPatternBurstBlock::operator=(arg);

  //! Copy members
  m_patListLists = arg.m_patListLists;

  //! Update the Entity list pointers to the new link list nodes
  updateEntityList();

  return *this;

} // end STILPatternBurst::operator=


//--------------------------------------------------------------------------
//!
//!\brief   Correct the pointers from the entity list to the link list data
//!              after a copy constructor or an assignment operator
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILPatternBurst::updateEntityList() {

  TRACEID("STILPatternBurst::updateEntityList",SEV_4);

  list<STILEntity *>::iterator  e_begin(m_entityList.begin());
  list<STILEntity *>::iterator  e_end(m_entityList.end());

  list<STILPatList>::iterator   p_begin(m_patListLists.begin());
  list<STILPatList>::iterator   p_end(m_patListLists.end());

  list<STILTerminations>::iterator  t_begin(m_termsList.begin());
  list<STILTerminations>::iterator  t_end(m_termsList.end());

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
        case PatList :
          //! Ensure we still have a valid block left
          if (p_begin == p_end) {
            MSG(SEV_T,("Internal error...too few PatList blocks available."));
          }
          *e_begin = &(*p_begin);    // Point to copied patlist block
          p_begin++;                 // Move to next patlist block
          break;
        case Terminations :
          if (t_begin == t_end)  {
            MSG(SEV_T,("Internal error...too few Termination blocks available."));
          }
          *e_begin = &(*t_begin);    // Point to copied patlist block
          t_begin++;                 // Move to next patlist block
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
    MSG(SEV_T,("Internal error...too many PatList blocks available."));
  }

} // end STILPatternBurst::updateEntityList


//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILPatternBurst object
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILPatternBurst::init() {

  TRACEID("STILPatternBurst::init",SEV_4);

  STILPatternBurstBlock::init(); // Init base class

  // clear the list of patlist-block-lists
  m_patListLists.clear();

} // end STILPatternBurst::init


//--------------------------------------------------------------------------
//!
//!\brief   Write the STILPatternBurst object to a FILE
//!
//!\param   p_fout       FILE * of output file
//!\param   indentation  Current block indent in the output file
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILPatternBurst::write(FILE * p_fout, LONG indentation) const {

  TRACEID("STILPatternBurst::write",SEV_4);

  static char       whitespace[] = "";
  ConstIterator     entity_iter;
  STILPatList*      p_patlist;
  STILTerminations* p_terminations;

  entity_iter = constIterator();  // get an entity iterator for this block

  // report if the PatternBurst has semantic errors
  if (getSemanticErrors()) {
     fprintf(p_fout,"// **** The following PatternBurst has semantic errors ****\n");
  }
  fprintf(p_fout,"PatternBurst %s {\n",m_name.c_str());
  while (entity_iter.isValid()) {
    if ((*entity_iter).isSimple()) { (*entity_iter).write(p_fout,2); }
    else {

      //! Determine the entity type and process accordingly
      switch ((*entity_iter).getType()) {
        case PatList :
          p_patlist = (STILPatList *)(&(*entity_iter));
          p_patlist->write(p_fout,indentation+3);
          break;
        case Terminations :
          p_terminations = (STILTerminations *)(&(*entity_iter));
          p_terminations->write(p_fout);
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type",(*entity_iter).getType()));
          break;

      } // end switch

    } // end else

    entity_iter++;   // iterate to next entry

  } // end while loop over all entities

  fprintf(p_fout,"%*s} // end PatternBurst \n",indentation,whitespace);

} // end STILPatternBurst::write


//--------------------------------------------------------------------------
//!
//!\brief   Add a PatList to the list or Patlists
//!
//!\param   patlist A PatList
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILPatternBurst::addPatList(const STILPatList& patlist) {

  TRACEID("STILPatternBurst::add_patlist",SEV_4);

  // Copy the block to the linked list.
  m_patListLists.push_back(patlist);

  // Verify that the PatternBurst name is not used within this PatList block
  if (patlist.locate_inPatList(m_name)) {
     MSG(SEV_S,("The PatternBurst name \"%s\" is also used within a PatList block."
                "\n   The PatternBurst block is ignored."
                "\n   Current  STILstmt : %s",
                 m_name.c_str(),
                 getParseInfo().c_str() ));
     // mark the current PatternBurst as having a semantic error
     setSemanticErrors(true);
  } // end while loop over all entities

  // Store the address of the block in the Entity list
  addEntity(m_patListLists.back());

} // end STILPatternBurst::add_patlist


//--------------------------------------------------------------------------
//!
//!\brief   Determine if a named block is defined in the PatLists
//!
//!\param   name The name of the block to search for
//!
//!\return  (bool) true if named block is found
//!
//--------------------------------------------------------------------------
bool   STILPatternBurst::locateInPatLists(const sstring& name) const {

  TRACEID("STILPatternBurst::locateInPatLists",SEV_4);

  list<STILPatList>::const_iterator begin(m_patListLists.begin());
  list<STILPatList>::const_iterator end(m_patListLists.end());
  while (begin != end) {
    if ((*begin).locate_inPatList(name)) return(true);
    begin++;
  }
  return(false);

} // end STILPatternBurst::locateInPatLists


//--------------------------------------------------------------------------
//!
//!\brief   Search all Pattern bursts to see if a Pattern is referenced,
//!             creating a list of all paths (stacks of patternburstblock)
//!
//!\param   patname   The pattern name to find
//!\param   find_list A list of found blocks
//!
//!\return  (void)
//!
//----------------------------------------------------------------------
void    STILPatternBurst::findPattern(
           const sstring& patname,
           list<STILEntity*>& find_list) const {

  TRACEID("STILPatternBurst::findPattern",SEV_4);

  STILPatList*    p_patlist;
  ConstIterator   burst_iter = constIterator();  // get an entity iterator for this block

  // return if this PatternBurst had semantic errors
  if (getSemanticErrors()) return;

  while (burst_iter.isValid()) {
    if ( (*burst_iter).getType() == PatList ) {
       p_patlist = (STILPatList *)(&(*burst_iter));
       ConstIterator patlist_iter = p_patlist->constIterator();
       while (patlist_iter.isValid()) {
          if ( (*patlist_iter).getType() == Pattern_or_PatternBurst &&
               (*patlist_iter).getName() == patname ) {
             find_list.push_back((STILEntity*)&(*patlist_iter));
          }
          patlist_iter++;   // iterate to next entry
       } // end PatList iterator
    }
    burst_iter++;   // iterate to next entry
  } // end PatternBurst iterator

} // end STILPatternBurst::findPattern


