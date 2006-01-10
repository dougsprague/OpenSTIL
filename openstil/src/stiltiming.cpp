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
 *     Revision 1.1  2006/01/10 18:53:41  joel1234567
 *     Initial revision
 *
 *
 *****************************************************************************/


#include "stilcom.h"                  // Common macros, typedefs

#include "stiltiming.h"           // Timing dcls & defs

#include <list>                   // STL Linked List Interface
#include "stilcomstr.h"

using std::list;



//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILTiming object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILTiming::STILTiming() :
  STILBlock(Timing),
  m_WFTList()
{

  TRACEID("STILTiming::STILTiming",SEV_4);

} // end STILTiming::STILTiming


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILTiming object from another STILTiming
//!
//!\param   arg  STILTiming object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILTiming::STILTiming(const STILTiming & arg) :
  STILBlock(arg),  // base class
  m_WFTList(arg.m_WFTList)
{

  TRACEID("STILTiming::STILTiming[copy]",SEV_4);

  updateEntityList();

} // end STILTiming::STILTiming


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILTiming object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILTiming::~STILTiming() {

  TRACEID("STILTiming::~STILTiming",SEV_4);

} // end STILTiming::~STILTiming


//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator for a STILTiming object.
//!
//!\param   arg  Source object to assign into this target object
//!
//!\return  (STILTiming &)
//!
//--------------------------------------------------------------------------
STILTiming &  STILTiming::operator=(const STILTiming & arg) {

  TRACEID("STILTiming::operator=",SEV_4);

  //! Copy the base class
  STILBlock::operator=(arg);

  //! Copy members
  m_WFTList = arg.m_WFTList;

  //! Update the Entity list pointers to the new link list nodes
  updateEntityList();

  return *this;

} // end STILTiming::operator=


//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILTiming object
//!
//!\param   name  The name of the item
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILTiming::init(const sstring& name) {

  TRACEID("STILTiming::init",SEV_4);

  STILBlock::init(m_type); // Init base class

  // Store the Timing domain name in this entity block
  STILEntity::setName(name);

  m_WFTList.clear();

} // end STILTiming::init


//--------------------------------------------------------------------------
//!
//!\brief  Write the STILTiming object to a FILE
//!
//!\param   p_fout       FILE * of output file
//!
//!\return  (void)
//!
//------------------------------------------------------------------------
void  STILTiming::write(FILE * p_fout) const {

  TRACEID("STILTiming::write()",SEV_4);

  STILWaveformTable  * p_wft;

  ConstIterator   entity_iter = constIterator();  // get an entity iterator for this block

  fprintf(p_fout,"Timing %s {\n",getName().c_str());

  while (entity_iter.isValid()) {
    if ((*entity_iter).isSimple()) { (*entity_iter).write(p_fout,2); }
    else {

      //! Determine the entity type and process accordingly
      switch ((*entity_iter).getType()) {
        case WaveformTable :
          p_wft = (STILWaveformTable *)(&(*entity_iter));
          p_wft->write(p_fout);
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type",(*entity_iter).getType()));
          break;
      } // end switch
    } // end else
    entity_iter++;   // iterate to next entry
  } // end while loop over all entities

  fprintf(p_fout,"} // End Timing\n");

} // end STILTiming::write

//-----------------------------------------------------------------------------
//!
//!\brief  add a WaveformTable object to the STILTiming definition
//!
//!\param  wft WFT to add
//!
//!\return  (void)
//!
//-----------------------------------------------------------------------------
void STILTiming::addWaveformTable(const STILWaveformTable & wft)
{
  TRACEID("STILTiming::addWaveformTable",SEV_4);

  //! Add this signal into the signal list
  m_WFTList.push_back(wft);

  //! Add a pointer to this in the entity list
  addEntity(m_WFTList.back());
}

//-----------------------------------------------------------------------------
//!
//!\brief  Correct the pointers from the entity list to the link list  |
//!                data after a copy constructor or an assignment operator    |
//!
//!\param
//!
//!\return  (void)
//!
//-----------------------------------------------------------------------------
void STILTiming::updateEntityList() {

  TRACEID("STILTiming::updateEntityList",SEV_4);

  list<STILEntity *>::iterator  e_begin(m_entityList.begin());
  list<STILEntity *>::iterator  e_end(m_entityList.end());

  list<STILWaveformTable>::iterator   wft_begin(m_WFTList.begin());
  list<STILWaveformTable>::iterator   wft_end(m_WFTList.end());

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
        case WaveformTable :
          //! Ensure we still have a valid block left
          if (wft_begin == wft_end) {
            MSG(SEV_T,("Internal error...too few WaveformTable blocks available."));
          }
          *e_begin = &(*wft_begin);    // Point to copied WaveformTable block
          wft_begin++;                 // Move to next WaveformTable block
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type",(**e_begin).getType()));
          break;

      } // end switch
    } // end if
    e_begin++;
  }

  //! Ensure there were not any extra blocks left over
  if (wft_begin != wft_end) {
    MSG(SEV_T,("Internal error...too many WaveformTable blocks available."));
  }

}
