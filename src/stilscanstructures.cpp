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

#include "stilscanstructures.h"   // ScanStructures dcls & defs

#include <list>                   // STL Linked List Interface
#include "stilcomstr.h"

using std::list;



//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILScanStructures object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILScanStructures::STILScanStructures() :
              STILBlock(ScanStructures),
              m_scList()
{

  TRACEID("STILScanStructures::STILScanStructures",SEV_4);

} // end STILScanStructures::STILScanStructures


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILScanStructures object from another STILScanStructures
//!
//!\param   arg STILScanStructures object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILScanStructures::STILScanStructures(const STILScanStructures & arg) :
              STILBlock(arg),   // base class
              m_scList(arg.m_scList)
{

  TRACEID("STILScanStructures::STILScanStructures[copy]",SEV_4);

  //! Update the Entity list pointers to the new link list nodes
  updateEntityList();

} // end STILScanStructures::STILScanStructures


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILScanStructures object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILScanStructures::~STILScanStructures() {

  TRACEID("STILScanStructures::~STILScanStructures",SEV_4);

} // end STILScanStructures::~STILScanStructures


//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator for a STILScanStructures object.
//!
//!\param   arg Source object to assign into this target object
//!
//!\return  (STILScanStructures &)
//!
//--------------------------------------------------------------------------
STILScanStructures &  STILScanStructures::operator=(const STILScanStructures & arg) {

  TRACEID("STILScanStructures::operator=",SEV_4);

  //! Copy the base class
  STILBlock::operator=(arg);

  m_scList = arg.m_scList;

  //! Update the Entity list pointers to the new link list nodes
  updateEntityList();

  return *this;

} // end STILScanStructures::operator=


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
void STILScanStructures::updateEntityList() {

  TRACEID("STILScanStructures::updateEntityList",SEV_4);

  list<STILEntity *>::iterator       e_begin(m_entityList.begin());
  list<STILEntity *>::iterator       e_end(m_entityList.end());

  list<STILScanChain>::iterator  sc_begin(m_scList.begin());
  list<STILScanChain>::iterator  sc_end(m_scList.end());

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
        case ScanChain :
          //! Ensure we still have a valid block left
          if (sc_begin == sc_end) {
            MSG(SEV_T,("Internal error...too few ScanChain blocks available."));
          }
          *e_begin = &(*sc_begin);    // Point to copied scanchain block
          sc_begin++;                 // Move to next scanchain block
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type",(**e_begin).getType()));
          break;

      } // end switch
    } // end if
    e_begin++;
  }

  //! Ensure there were not any extra blocks left over
  if (sc_begin != sc_end) {
    MSG(SEV_T,("Internal error...too many ScanChain blocks available."));
  }

} // end STILScanStructures::updateEntityList

//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILScanStructures object
//!
//!\param   name The name of the item
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILScanStructures::init(const sstring& name) {

  TRACEID("STILScanStructures::init",SEV_4);

  STILBlock::init(m_type); // Init base class

  // Store the ScanStructures domain name in this entity block
  STILEntity::setName(name);

  m_scList.clear();

} // end STILScanStructures::init


//--------------------------------------------------------------------------
//!
//!\brief   Write the STILScanStructures object to a FILE
//!
//!\param   pOutFile       FILE * of output file
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILScanStructures::write(FILE * pOutFile, LONG indentation) const {

  TRACEID("STILScanStructures::write()",SEV_4);

  static char whitespace[] = "";
  fprintf(pOutFile, "%*sScanStructures  %s ", indentation, whitespace, m_name.c_str());

  STILBlock::write(pOutFile,indentation);

} // end STILScanStructures::write

//--------------------------------------------------------------------------
//!
//!\brief   Add a STILScanStructure object to the ScanStructures block
//!
//!\param   sc The ScanStructure to add
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILScanStructures::addScanChain(const STILScanChain& sc)
{

  TRACEID("STILScanStructures::addScanChain()",SEV_4);

  m_scList.push_back(sc);

  //! Add a pointer to this in the entity list
  addEntity(m_scList.back());

} // end addScanStructure

