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


#include "stilwaveforms.h"

#include "stilcomstr.h"
#include <list>

using std::list;

//-----------------------------------------------------------------------------
//!
//!\brief  Default constructor
//!
//!\param
//!
//!\return
//!
//-----------------------------------------------------------------------------
STILWaveforms::STILWaveforms()
:              STILBlock(Waveforms),
               m_waveformList()
{
  TRACEID("STILWaveforms::STILWaveforms(default)",SEV_4);
}

//-----------------------------------------------------------------------------
//!
//!\brief  Construct a STILWaveforms object from another Waveforms obj
//!
//!\param  wfs The source obj to construct from
//!
//!\return
//!
//-----------------------------------------------------------------------------
STILWaveforms::STILWaveforms(const STILWaveforms & wfs)
:              STILBlock(wfs),
               m_waveformList(wfs.m_waveformList)
{
  TRACEID("STILWaveforms::STILWaveforms(copy ctor)",SEV_4);

  updateEntityList();
}

//-----------------------------------------------------------------------------
//!
//!\brief  Destructor
//!
//!\param
//!
//!\return
//!
//-----------------------------------------------------------------------------
STILWaveforms::~STILWaveforms()
{
  TRACEID("STILWaveforms::~STILWaveforms",SEV_4);
}

//-----------------------------------------------------------------------------
//!
//!\brief  Equals operator
//!
//!\param  arg The object to copy
//!
//!\return  (STILWaveforms&)
//!
//-----------------------------------------------------------------------------
STILWaveforms & STILWaveforms::operator=(const STILWaveforms & arg)
{
  TRACEID("STILWaveforms::operator=",SEV_4);

  //! Copy the base class
  STILBlock::operator=(arg);

  //! Copy the members
  m_waveformList = arg.m_waveformList;

  updateEntityList();

  return *this;

}

//-----------------------------------------------------------------------------
//!
//!\brief  Initialize the object
//!
//!\param
//!
//!\return  (void)
//!
//-----------------------------------------------------------------------------
void STILWaveforms::init()
{
  TRACEID("STILWaveforms::init",SEV_4);

  //! Init the base class
  STILBlock::init(m_type);

  m_waveformList.clear();
}

//--------------------------------------------------------------------------
//!
//!\brief   Update the Entity list pointers to the new link list nodes
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILWaveforms::updateEntityList(void) {

  TRACEID("STILWaveforms::updateEntityList(private)",SEV_4);

  list<STILEntity *>::iterator   e_begin(m_entityList.begin());
  list<STILEntity *>::iterator   e_end(m_entityList.end());

  list<STILWaveform>::iterator   w_begin(m_waveformList.begin());
  list<STILWaveform>::iterator   w_end  (m_waveformList.end());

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
         case Waveform :
          //! Ensure we still have a valid block left
          if (w_begin == w_end) {
            MSG(SEV_T,("Internal error...too few Waveform blocks available."));
          }
          *e_begin = &(*w_begin);   // Point to copied block
          w_begin++;                 // Move to next block
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type",(**e_begin).getType()));
          break;

      } // end switch
    } // end if
    e_begin++;
  }
}

//-----------------------------------------------------------------------------
//!
//!\brief  Write the object to an output file
//!
//!\param   p_fout       FILE * of output file
//!
//!\return  (void)
//!
//-----------------------------------------------------------------------------
void STILWaveforms::write(FILE* p_fout)
{
  TRACEID("STILWaveforms::init",SEV_4);

  STILWaveform * p_wav;

  ConstIterator   entity_iter = constIterator();  // get an entity iterator for this block

  fprintf(p_fout,"  Waveforms  {\n");

  while (entity_iter.isValid()) {
    if ((*entity_iter).isSimple()) { (*entity_iter).write(p_fout,3); }

    // To print the Waveform blocks :
    else {

      //! Determine the entity type and process accordingly
      switch ((*entity_iter).getType()) {
        case Waveform :
          p_wav = (STILWaveform *)(&(*entity_iter));
          p_wav->write(p_fout);
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type",(*entity_iter).getType()));
          break;
      } // end switch
    } // end else
    entity_iter++;   // iterate to next entry

  } // end while loop over all entities

  fprintf(p_fout,"   } // end Waveforms\n");
}

//--------------------------------------------------------------------------
//!
//!\brief   Add a Waveform to the block of waveforms
//!
//!\param   wf  The Waveform to add
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILWaveforms::addWaveform(const STILWaveform & wf)
{
  TRACEID("STILWaveform::addWaveform",SEV_4);

  //! Add this into the list
  m_waveformList.push_back(wf);

  //! Add a pointer to this in the entity list
  addEntity(m_waveformList.back());
}

