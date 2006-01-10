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
#include "stilsignals.h"   // STIL Signals Interface

#include "stilcomstr.h"
#include <list>

using std::list;


//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILSignals object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSignals::STILSignals() :
               STILBlock(Signals),
               m_count(0),
               m_signalList()
             {

  TRACEID("STILSignals::STILSignals",SEV_4);

} // end STILSignals::STILSignals


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILSignals object from another STILSignals
//!
//!\param   s  STILSignals object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSignals::STILSignals(const STILSignals & s) :
                            STILBlock(s),
                            m_count(0),
                            m_signalList(s.m_signalList)
                        {

  TRACEID("STILSignals::STILSignals",SEV_4);

  list<STILEntity *>::iterator     el_begin(m_entityList.begin());
  list<STILEntity *>::iterator     el_end(m_entityList.end());

  list<STILSignal>::iterator       s_begin(m_signalList.begin());
  list<STILSignal>::iterator       s_end(m_signalList.end());

  //! Base class (STILBlock) has taken care of copying all simple entries
  //! in the entity list.  Now this class must take care of updating all
  //! non-simple entry pointers

  //! loop through all entities
  while (el_begin != el_end) {
    //! if this entity is a complex entry
    if ((*el_begin)->getType() > __COMPLEX__STIL__ENTITIES) {
      //! Determine the entity type and process accordingly
      switch ((**el_begin).getType()) {
        case Signal :
          //! Ensure we still have a valid signal block left
          if (s_begin == s_end) {
            MSG(SEV_T,("Internal error...too few Signal blocks available."));
          }
          *el_begin = &(*s_begin);    // Point to copied signal block
          s_begin++;                  // Move to next signal block
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type",(**el_begin).getType()));
          break;

      } // end switch
    } // end if
    el_begin++;
  }

  //! Ensure there were not any extra signal blocks left over
  if (s_begin != s_end) {
    MSG(SEV_T,("Internal error...too many Signal blocks available."));
  }

} // end STILSignals::STILSignals


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILSignals object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSignals::~STILSignals() {

  TRACEID("STILSignals::~STILSignals",SEV_4);

} // end STILSignals::~STILSignals


//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator.
//!
//!\param   s  Source object to assign this object from
//!
//!\return  (STILSignals &)
//!
//--------------------------------------------------------------------------
STILSignals &  STILSignals::operator=(const STILSignals & s) {

  TRACEID("STILSignals::operator=",SEV_4);

  //! Copy the base class
  STILBlock::operator=(s);

  //! Copy data members
  m_count       = s.m_count;
  m_signalList = s.m_signalList;

  list<STILEntity *>::iterator     el_begin(m_entityList.begin());
  list<STILEntity *>::iterator     el_end(m_entityList.end());

  list<STILSignal>::iterator       s_begin(m_signalList.begin());
  list<STILSignal>::iterator       s_end(m_signalList.end());

  //! Base class (STILBlock) has taken care of copying all simple entries
  //! in the entity list.  Now this class must take care of updating all
  //! non-simple entry pointers

  //! loop through all entities
  while (el_begin != el_end) {
    //! if this entity is a complex entry
    if ((*el_begin)->getType() > __COMPLEX__STIL__ENTITIES) {
      //! Determine the entity type and process accordingly
      switch ((**el_begin).getType()) {
        case Signal :
          //! Ensure we still have a valid signal block left
          if (s_begin == s_end) {
            MSG(SEV_T,("Internal error...too few Signal blocks available."));
          }
          *el_begin = &(*s_begin);    // Point to copied signal block
          s_begin++;                  // Move to next signal block
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type",(**el_begin).getType()));
          break;

      } // end switch
    } // end if
    el_begin++;
  }

  //! Ensure there were not any extra signal blocks left over
  if (s_begin != s_end) {
    MSG(SEV_T,("Internal error...too many Signal blocks available."));
  }
  return *this;

} // end STILSignals::operator=


//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILSignals object
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILSignals::init() {

  TRACEID("STILSignals::init()",SEV_4);

  //! Init the base class
  STILBlock::init(m_type);

  //! Init the data members
  m_count = 0;
  m_signalList.clear();

} // end STILSignals::init


//--------------------------------------------------------------------------
//!
//!\brief   Write the STILSignals object to a FILE
//!
//!\param   p_fout       FILE * of output file
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILSignals::write(FILE * p_fout) {

  TRACEID("STILSignals::write()",SEV_4);

  STILSignal  * p_signal;

  Iterator            entity_iter;

  entity_iter = iterator();  // get an entity iterator for this block

  BOOLEAN printed_first_entry(FALSE);

int size;
size = m_signalList.size();

  //! Write "Signals" block
  while (entity_iter.isValid()) {
    if (!printed_first_entry) {
      fprintf(p_fout,"Signals {\n");
      printed_first_entry = TRUE;
    }
    if ((*entity_iter).isSimple()) { (*entity_iter).write(p_fout,2); }
    else {

      //! Determine the entity type and process accordingly
      switch ((*entity_iter).getType()) {
        case Signal        :
          p_signal = (STILSignal *)(&(*entity_iter));
          p_signal->write(p_fout);
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type",(*entity_iter).getType()));
          break;

      } // end switch

    } // end else

    entity_iter++;   // iterate to next entry

  } // end while loop over all entities

  if (printed_first_entry) {
    fprintf(p_fout,"} // End Signals\n");
  }

} // end STILSignals::write

//--------------------------------------------------------------------------
//!
//!\brief   Add an Signal to this STILSignals object
//!
//!\param   signal  Signal to add
//!
//!\return  (void)
//!
//------------------------------------------------------------------------
void  STILSignals::addSignal(STILSignal & signal) {

  TRACEID("STILSignals::addSignal()",SEV_4);

  //! Give this signal a unique numeric ID relative to it's order in the
  //! signals block
  signal.setID(m_count);

  //! Update the count of signals for this signals block.  Account for
  //! all signals specified by a signal array.
  m_count += abs((signal.getLastIndex() - signal.getFirstIndex())) + 1;

  //! Add this signal into the signal list
  m_signalList.push_back(signal);

  //! Add a pointer to this in the entity list
  addEntity(m_signalList.back());


} // end STILSignals::addSignal


