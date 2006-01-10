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
#include "stilsignalgroups.h"   // STIL SignalGroups Interface

#include "stilcomstr.h"
#include <list>

using std::list;


//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILSignalGroups object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSignalGroups::STILSignalGroups() :
               STILBlock(SignalGroups),
               m_signalGroupList()
             {

  TRACEID("STILSignalGroups::STILSignalGroups",SEV_4);

} // end STILSignalGroups::STILSignalGroups


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILSignalGroups object from another STILSignalGroups
//!
//!\param   s  STILSignalGroups object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSignalGroups::STILSignalGroups(const STILSignalGroups & s) :
                            STILBlock(s),
                            m_signalGroupList(s.m_signalGroupList)
                        {

  TRACEID("STILSignalGroups::STILSignalGroups",SEV_4);

  list<STILEntity *>::iterator     el_begin(m_entityList.begin());
  list<STILEntity *>::iterator     el_end(m_entityList.end());

  list<STILSignalGroup>::iterator       sg_begin(m_signalGroupList.begin());
  list<STILSignalGroup>::iterator       sg_end(m_signalGroupList.end());

  //! Base class (STILBlock) has taken care of copying all simple entries
  //! in the entity list.  Now this class must take care of updating all
  //! non-simple entry pointers

  //! loop through all entities
  while (el_begin != el_end) {
    //! if this entity is a complex entry
    if ((*el_begin)->getType() > __COMPLEX__STIL__ENTITIES) {
      //! Determine the entity type and process accordingly
      switch ((**el_begin).getType()) {
        case SignalGroup :
          //! Ensure we still have a valid signalgroups block left
          if (sg_begin == sg_end) {
            MSG(SEV_T,("Internal error...too few SignalGroup blocks available."));
          }
          *el_begin = &(*sg_begin);    // Point to copied signalgroup block
          sg_begin++;                  // Move to next signalgroup block
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type",(**el_begin).getType()));
          break;

      } // end switch
    } // end if
    el_begin++;
  }

  //! Ensure there were not any extra signalgroup blocks left over
  if (sg_begin != sg_end) {
    MSG(SEV_T,("Internal error...too many SignalGroup blocks available."));
  }

} // end STILSignalGroups::STILSignalGroups


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILSignalGroups object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSignalGroups::~STILSignalGroups() {

  TRACEID("STILSignalGroups::~STILSignalGroups",SEV_4);

} // end STILSignalGroups::~STILSignalGroups


//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator.
//!
//!\param   s Source object to assign this object from
//!
//!\return  (STILSignalGroups &)
//!
//--------------------------------------------------------------------------
STILSignalGroups &  STILSignalGroups::operator=(const STILSignalGroups & s) {

  TRACEID("STILSignalGroups::operator=",SEV_4);

  //! Copy the base class
  STILBlock::operator=(s);

  //! Copy data members
  m_signalGroupList = s.m_signalGroupList;

  list<STILEntity *>::iterator     el_begin(m_entityList.begin());
  list<STILEntity *>::iterator     el_end(m_entityList.end());

  list<STILSignalGroup>::iterator       sg_begin(m_signalGroupList.begin());
  list<STILSignalGroup>::iterator       sg_end(m_signalGroupList.end());

  //! Base class (STILBlock) has taken care of copying all simple entries
  //! in the entity list.  Now this class must take care of updating all
  //! non-simple entry pointers

  //! loop through all entities
  while (el_begin != el_end) {
    //! if this entity is a complex entry
    if ((*el_begin)->getType() > __COMPLEX__STIL__ENTITIES) {
      //! Determine the entity type and process accordingly
      switch ((**el_begin).getType()) {
        case SignalGroup :
          //! Ensure we still have a valid signalgroups block left
          if (sg_begin == sg_end) {
            MSG(SEV_T,("Internal error...too few SignalGroup blocks available."));
          }
          *el_begin = &(*sg_begin);    // Point to copied signalgroup block
          sg_begin++;                  // Move to next signalgroup block
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type",(**el_begin).getType()));
          break;

      } // end switch
    } // end if
    el_begin++;
  }

  //! Ensure there were not any extra signalgroup blocks left over
  if (sg_begin != sg_end) {
    MSG(SEV_T,("Internal error...too many SignalGroup blocks available."));
  }
  return *this;

} // end STILSignalGroups::operator=


//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILSignalGroups object
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILSignalGroups::init() {

  TRACEID("STILSignalGroups::init()",SEV_4);

  //! Init the base class
  STILBlock::init(m_type);

  //! Init the data members
  m_signalGroupList.clear();

} // end STILSignalGroups::init


//--------------------------------------------------------------------------
//!
//!\brief   Write the STILSignalGroups object to a FILE
//!
//!\param   p_fout       FILE * of output file
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILSignalGroups::write(FILE * p_fout) {

  TRACEID("STILSignalGroups::write()",SEV_4);

  STILSignalGroup  * p_signalgroup;

  Iterator            entity_iter;

  entity_iter = iterator();  // get an entity iterator for this block

  BOOLEAN printed_first_entry(FALSE);

  //! Write "SignalGroups" block
  if (!printed_first_entry) {
    fprintf(p_fout,"SignalGroups %s {\n",m_name.c_str());
    printed_first_entry = TRUE;
  }
  while (entity_iter.isValid()) {
    if ((*entity_iter).isSimple()) { (*entity_iter).write(p_fout,2); }
    else {

      //! Determine the entity type and process accordingly
      switch ((*entity_iter).getType()) {
        case SignalGroup :
          p_signalgroup = (STILSignalGroup *)(&(*entity_iter));
          p_signalgroup->write(p_fout);
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type",(*entity_iter).getType()));
          break;

      } // end switch

    } // end else

    entity_iter++;   // iterate to next entry

  } // end while loop over all entities

  if (printed_first_entry) {
    fprintf(p_fout,"} // End SignalGroups %s \n",m_name.c_str());
  }

} // end STILSignalGroups::write

//--------------------------------------------------------------------------
//!
//!\brief   Add an SignalGroup to this STILSignalGroups object
//!
//!\param   signal SignalGroup to add
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILSignalGroups::addSignalGroup(const STILSignalGroup & signal) {

  TRACEID("STILSignalGroups::addSignalGroup()",SEV_4);

  m_signalGroupList.push_back(signal);

  //! Add a pointer to this in the entity list
  addEntity(m_signalGroupList.back());

} // end STILSignalGroups::addSignal




