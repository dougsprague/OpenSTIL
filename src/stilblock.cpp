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
 *     Revision 1.1  2006/01/10 18:53:39  joel1234567
 *     Initial revision
 *
 *
 *****************************************************************************/


#include "stilcom.h"           // Common macros, typedefs
#include "stilblock.h"     // STILBlock Interface
#include "stilblockiterator.h"

#include "stilcomstr.h"
#include <list>

using std::list;



//--------------------------------------------------------------------------
//!
//!\brief    Default Constructor for a STILBlock object.
//!
//!\param
//!
//\return
//!
//--------------------------------------------------------------------------
STILBlock::STILBlock() :
               STILEntity(),
               m_entityList(),
               m_simpleEntityList(),
               m_badCopyEntityList()
{

  TRACEID("STILBlock::STILBlock",SEV_4);

} // end STILBlock::STILBlock


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILBlock object from another STILBlock
//!
//!\param   t  Type of block object to construct
//!
//!\return
//!
//--------------------------------------------------------------------------
STILBlock::STILBlock(Type t) :
                              STILEntity(t),
                              m_entityList(),
                              m_simpleEntityList(),
                              m_badCopyEntityList()
{
  TRACEID("STILBlock::STILBlock",SEV_4);

} // end STILBlock::STILBlock


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILBlock object from another STILBlock
//!
//!\param   b STILBlock object to clone
//!
//!\return
//!
//--------------------------------------------------------------------------
STILBlock::STILBlock(const STILBlock & b) :
                                          STILEntity(b),
                                          m_entityList(b.m_entityList),
                                          m_simpleEntityList(b.m_simpleEntityList),
                                          m_badCopyEntityList(b.m_badCopyEntityList)
                                          {

  TRACEID("STILBlock::STILBlock",SEV_4);

  list<STILEntity *>::iterator begin(m_entityList.begin());
  list<STILEntity *>::iterator end(m_entityList.end());

  list<STILEntity>::iterator   s_begin(m_simpleEntityList.begin());
  list<STILEntity>::iterator   s_end(m_simpleEntityList.end());

  //! loop through all entities
  while (begin != end) {

    //! Ensure this STILEntity object has been copied correctly
    if ((*begin)->getLineNumber() == STILBLOCK_BAD_COPY) {
      MSG(SEV_T,("Internal Error...Bad copy of object type %d",
                (*begin)->getType()));
    }

    //! if this entity is a complex type (associated derived class)
    if ((*begin)->getType() > __COMPLEX__STIL__ENTITIES) {
      // ************************** NOTE: BAD_COPY *****************************
      // It's up to any derived classes to make real copies of any
      // of their complex entities and to update the "m_entityList" of pointers
      // to point to these new copied complex entites.
      //
      // To ensure that the derived class does it's job, at this point we
      // allocate a new simple entity which is a copy of the original complex
      // entity but only at the base class level.  We then set it's line
      // number field to the constant STILBLOCK_BAD_COPY. This linenumber field
      // will be audited for in various places in the STILBlock
      // code (iterators, destructor,...) to ensure that derived classes
      // are doing their job of copying their complex entities correctly.
      //
      // These newly allocated entities which are marked with
      // STILBLOCK_BAD_COPY are allocated onto a separate list so not to
      // clutter up the regular m_simpleEntityList which will contain only
      // valid simple entities.
      //
      // This will hopefully prevent some tough to find bugs in the future.
      // Been there...done that...got that t-shirt!!! DES 2/11/98
      // ************************** NOTE *****************************
      m_badCopyEntityList.push_back(**begin);
      *begin = &(m_badCopyEntityList.back());
      (*begin)->setLineNumber(STILBLOCK_BAD_COPY);
    }
    //! Else a simple entity so just update the pointer in the "entityList"
    //! to point to the new local copy in the "m_simpleEntityList"
    else {
      //! Ensure that we have not run out of m_simpleEntityList entries
      if (s_begin == s_end) {
        MSG(SEV_T,("Internal Error copying STILBlock simple entities (too few)"));
      }
      *begin = &(*s_begin);
      s_begin++;  // move simple entity list iterator to point to next entry
    }
    begin++;    // iterate to next entityList pointer
  }

  //! Ensure that we no remaining m_simpleEntityList entries not processed
  if (s_begin != s_end) {
    MSG(SEV_T,("Internal Error copying STILBlock simple entities (too many)"));
  }

} // end STILBlock::STILBlock


//--------------------------------------------------------------------------
//!
//!\brief  Destructor for a STILBlock object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILBlock::~STILBlock() {

  TRACEID("STILBlock::~STILBlock",SEV_4);

} // end STILBlock::~STILBlock


//--------------------------------------------------------------------------
//!
//!\brief  Assignment operator for a STILBlock object.
//!
//!\param  b Source object to assign into this target object
//!
//!\return (StilBlock&) The cloned STILBlock object
//!
//! Description: Performs a cloned "deep copy" of the source object.
//--------------------------------------------------------------------------
STILBlock &  STILBlock::operator=(const STILBlock & b) {

  TRACEID("STILBlock::operator=(const STILBlock &)",SEV_4);

  //! Copy the base class
  STILEntity::operator=(b);

  //! Copy members
  m_entityList          = b.m_entityList;
  m_simpleEntityList   = b.m_simpleEntityList;
  m_badCopyEntityList = b.m_badCopyEntityList;

  list<STILEntity *>::iterator begin(m_entityList.begin());
  list<STILEntity *>::iterator end(m_entityList.end());

  list<STILEntity>::iterator   s_begin(m_simpleEntityList.begin());
  list<STILEntity>::iterator   s_end(m_simpleEntityList.end());

  //! loop through all entities
  while (begin != end) {

    //! Ensure this STILEntity object has been copied correctly
    if ((*begin)->getLineNumber() == STILBLOCK_BAD_COPY) {
      MSG(SEV_T,("Internal Error...Bad copy of object type %d",
                (*begin)->getType()));
    }

    //! if this entity is a complex type (associated derived class)
    if ((*begin)->getType() > __COMPLEX__STIL__ENTITIES) {
      // ************************** NOTE: BAD_COPY *****************************
      // It's up to any derived classes to make real copies of any
      // of their complex entities and to update the "m_entityList" of pointers
      // to point to these new copied complex entites.
      //
      // To ensure that the derived class does it's job, at this point we
      // allocate a new simple entity which is a copy of the original complex
      // entity but only at the base class level.  We then set it's line
      // number field to the constant STILBLOCK_BAD_COPY. This linenumber field
      // will be audited for in various places in the STILBlock
      // code (iterators, destructor,...) to ensure that derived classes
      // are doing their job of copying their complex entities correctly.
      //
      // These newly allocated entities which are marked with
      // STILBLOCK_BAD_COPY are allocated onto a separate list so not to
      // clutter up the regular m_simpleEntityList which will contain only
      // valid simple entities.
      //
      // This will hopefully prevent some tough to find bugs in the future.
      // Been there...done that...got that t-shirt!!! DES 2/11/98
      // ************************** NOTE *****************************
      m_badCopyEntityList.push_back(**begin);
      *begin = &(m_badCopyEntityList.back());
      (*begin)->setLineNumber(STILBLOCK_BAD_COPY);
    }
    //! Else a simple entity so just update the pointer in the "entityList"
    //! to point to the new local copy in the "m_simpleEntityList"
    else {
      //! Ensure that we have not run out of m_simpleEntityList entries
      if (s_begin == s_end) {
        MSG(SEV_T,("Internal Error copying STILBlock simple entities (too few)"));
      }
      *begin = &(*s_begin);
      s_begin++;  // move simple entity list iterator to point to next entry
    }
    begin++;    // iterate to next entityList pointer
  }

  //! Ensure that we no remaining m_simpleEntityList entries not processed
  if (s_begin != s_end) {
    MSG(SEV_T,("Internal Error copying STILBlock simple entities (too many)"));
  }


  return *this;

} // end STILBlock::operator=


//--------------------------------------------------------------------------
//!
//!\brief  Equality operator
//!
//!\param block Right hand side of == operator
//!
//!\return  (bool) true if ==, false if !=
//!
//--------------------------------------------------------------------------
bool STILBlock::operator==(const STILBlock &block) const {

  TRACEID("STILBlock::operator==(const STILBlock &)",SEV_4);

  //! Just use the STILEntity == operator
  return STILEntity::operator==(block);

} // end STILBlock::operator==


//--------------------------------------------------------------------------
//!
//!\brief  Less Than operator
//!
//!\param  block Right hand side of < operator
//!
//!\return  (bool) true if < false if >=
//!
//--------------------------------------------------------------------------
bool STILBlock::operator<(const STILBlock &block) const {

  TRACEID("STILBlock::operator<(const STILBlock &)",SEV_4);

  //! Just use the STILEntity < operator
  return STILEntity::operator<(block);

} // end STILBlock::operator<


//--------------------------------------------------------------------------
//!
//!\brief  Initialize/reset the STILBlock object
//!
//!\param  t Object type
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILBlock::init(Type t) {

  TRACEID("STILBlock::init()",SEV_4);

  //! Init the base class
  STILEntity::init(t);

  //! Clear out each of the lists
  m_entityList.clear();
  m_simpleEntityList.clear();
  m_badCopyEntityList.clear();

} // end STILBlock::init

//--------------------------------------------------------------------------
//!
//!\brief   Write the STILBlock object to a FILE
//!
//!\param   pOutFile     FILE * to write output
//!         indentation  The number of formatting indentation spaces
//!
//!\return  (void)
//!
//!  This just defines a default formatting for a block of STIL data.
//!  This virtual method can be reimplemented in any particular block to
//!   allow for a different formatting of the output data.
//!
//--------------------------------------------------------------------------
void  STILBlock::write(FILE * pOutFile, LONG indentation) const {

  TRACEID("STILBlock::write()",SEV_4);

  static char whitespace[] = "";

  ConstIterator            entityIter;
  entityIter = constIterator();  // get an entity iterator for this block

  // If there are a block of iterable entities, then print out curly braces for
  //  the block
  if (entityIter.isValid()) {

    fprintf(pOutFile,"{\n");

    // report if the PatternExec has semantic errors
    // ?? Is this needed or useful ??
    if (getSemanticErrors()) {
       fprintf(pOutFile,"// **** The following %s has semantic errors ****\n", (*entityIter).getTypeAsString().c_str());
     }

    //! Write block
    while (entityIter.isValid()) {
      (*entityIter).write(pOutFile, indentation+2);
      entityIter++;   // iterate to next entry
    } // end while loop over all entities

    fprintf(pOutFile, "%*s}\n", indentation,
                              whitespace );


  }
  // If no entities to iterate over, just add a semi-colon
  else {
    fprintf(pOutFile,";\n");
  }



} // end STILBlock::write



//--------------------------------------------------------------------------
//!
//!\brief  Clear out all underlying lists
//!
//!\param  None
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
void  STILBlock::clear() {

  TRACEID("STILBlock::clear()",SEV_4);

  //! Clear out each of the lists
  m_entityList.clear();
  m_simpleEntityList.clear();
  m_badCopyEntityList.clear();

} // end STILBlock::clear


//--------------------------------------------------------------------------
//!
//!\brief  Add an existing entity to the entity list
//!
//!\param  entity Existing entity to be added
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
void  STILBlock::addEntity(STILEntity & entity ) {

  TRACEID("STILBlock::addEntity(e)",SEV_4);

  //! Add a pointer to this complex entity to the entity list
  m_entityList.push_back(&entity);

} // end STILBlock::addEntity(e)


//--------------------------------------------------------------------------
//!
//!\brief    Add a "simple" entity (for UserStatements, Ann, ...)
//!
//!\param  type       Type of entity (Ann, Signal,...)
//!\param  name       Name or keyword of entity
//!\param  value      Value of entity
//!\param  label      Label associated with this entity (optional)
//!\param  linenumber Line # associated with this entity (optional)
//!\param  filename   Filename associated with this entity (optional)
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILBlock::addEntity(Type  type,
                           const sstring & name,
                           const sstring & value,
                           const sstring & label,
                                 LONG     linenumber,
                           const sstring & filename) {

  TRACEID("STILBlock::addEntity(t,s,s,s,l,s)",SEV_4);

  STILEntity entity;

  //! Ensure this is a simple type entity
  if (   (type <= __SIMPLE__STIL__ENTITIES)
      || (type >= __COMPLEX__STIL__ENTITIES) ) {
    MSG(SEV_T,("Invalid simple entity type."));
  }
  //! Fill in the local entity object with the passed in values
  entity.setName(name);
  entity.setValue(value);
  entity.setType(type);
  entity.setLabel(label);
  entity.setLineNumber(linenumber);
  entity.setFileName(filename);

  //! Add the entity to the simple entity list as well as the pointer list
  m_simpleEntityList.push_back(entity);
  m_entityList.push_back(&(m_simpleEntityList.back()));

} // end STILBlock::addEntity(s,s,t)


// Commented out. I dont know that this method is ever used or ever was, or why
// with the iterator it would be necessary?? jjw10/17/05
////--------------------------------------------------------------------------
////!
////!\brief   Get a user statement from this block
////!
////!\param   keyword The userstatment to search for
////!
////!\return  (const sstring &) The statement's value;
////!             Returns only the "first" keyword encountered.
////!             If there are multiple keywords, the client should use
////!             an iterator to step through the data for all
////!             occurrances of the keyword
////!
////!  *** I dont think this is or was ever used ?? jjw10/14/05
////--------------------------------------------------------------------------
//const sstring& STILBlock::getUserStatement(const sstring & keyword) const {
//
//  TRACEID("STILBlock::getUserStatement",SEV_4);
//
//           bool    found = false;
//  static   sstring  return_value;
//
//  return_value = "";
//
//  list<STILEntity *>::const_iterator begin(m_entityList.begin());
//  list<STILEntity *>::const_iterator end(m_entityList.end());
//
//  //! loop through all entities
//  while (   (begin != end)
//         && (found == false)) {
//
//    //! Ensure this STILEntity object has been copied correctly
//    if ((*begin)->getLineNumber() == STILBLOCK_BAD_COPY) {
//      MSG(SEV_T,("Internal Error...Bad copy of object type %d",
//                (*begin)->getType()));
//    }
//
//    //! Find the type of user keyword
//    if ((*begin)->getType() == UserStatement) {
//      //! If we found the user name we are looking for
//      if (keyword == (*begin)->getName() ) {
//         //! Save the value for this keyword to pass back
//         return_value = (*begin)->getValue() ;
//         //! Set the flag to exit the loop
//         found = true;
//      }
//    }
//
//    begin++;  // iterate to next entry
//  }
//
//  return (return_value);
//
//} // end STILBlock::getUserStatement
//
// Commented out. I dont know that this method is ever used or ever was, or why
// with the iterator it would be necessary?? jjw10/17/05
////--------------------------------------------------------------------------
////!
////!\brief   Get a userblock from this block
////!
////!\param  keyword The userblock to search for
////!
////!\return  (const sstring &)
////!             Returns only the "first" keyword encountered.
////!             If there are multiple keywords, the client should use
////!             an iterator to step through the data for all
////!             occurrances of the keyword
////!
////!  *** I dont think this is or was ever used ?? jjw10/14/05
////--------------------------------------------------------------------------
//const sstring& STILBlock::getUserBlock(const sstring & keyword) const {
//
//  TRACEID("STILBlock::getUserBlock",SEV_4);
//
//           bool    found = false;
//  static   sstring  return_value;
//
//  return_value = "";
//
//  list<STILEntity *>::const_iterator begin(m_entityList.begin());
//  list<STILEntity *>::const_iterator end(m_entityList.end());
//
//  //! loop through all entities
//  while (   (begin != end)
//         && (found == false)) {
//
//    //! Ensure this STILEntity object has been copied correctly
//    if ((*begin)->getLineNumber() == STILBLOCK_BAD_COPY) {
//      MSG(SEV_T,("Internal Error...Bad copy of object type %d",
//                (*begin)->getType()));
//    }
//
//    //! Find the type of user keyword
//    if ((*begin)->getType() == UserBlock) {
//      //! If we found the user name we are looking for
//      if (keyword == (*begin)->getName() ) {
//         //! Save the value for this keyword to pass back
//         return_value = (*begin)->getValue() ;
//         //! Set the flag to exit the loop
//         found = true;
//      }
//    }
//
//    begin++;  // iterate to next entry
//  }
//
//  return (return_value);
//
//} // end STILBlock::getUserBlock


//--------------------------------------------------------------------------
//!
//!\brief  Get an iterator which will iterate over items in this block object
//!
//!\param  None
//!
//!\return STILBlockIterator An Iterator for this block, to iterate over all
//!                          STILEntity's contained within.
//!
//--------------------------------------------------------------------------
STILBlockIterator STILBlock::iterator() {

  TRACEID("STILBlock::iterator()",SEV_4);

  Iterator iter(*this);

  return iter;

} // end STILBlock::iterator

