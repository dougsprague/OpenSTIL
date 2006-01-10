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


//#includes ...
#include "stilsubwaveforms.h"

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
STILSubWaveforms::STILSubWaveforms()
:         STILBlock(SubWaveforms),
          m_SWFList()
{
  TRACEID("STILSubWaveforms::STILSubWaveforms(default)",SEV_4);
}

//-----------------------------------------------------------------------------
//!
//!\brief  Construct a STILSubWaveforms object from another SubWaveforms obj
//!
//!\param  swfs Source subwaveforms to construct from
//!
//!\return
//!
//-----------------------------------------------------------------------------
STILSubWaveforms::STILSubWaveforms(const STILSubWaveforms & swfs)
:         STILBlock(swfs),
          m_SWFList(swfs.m_SWFList)
{
  TRACEID("STILSubWaveforms::STILSubWaveforms(copy ctor)",SEV_4);

  //! Update the Entity list pointers to the new link list nodes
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
STILSubWaveforms::~STILSubWaveforms()
{
  TRACEID("STILSubWaveforms::~STILSubWaveforms",SEV_4);
}

//-----------------------------------------------------------------------------
//!
//!\brief  Equals operator
//!
//!\param  swfs Source object to copy
//!
//!\return  (STILSubWaveforms&)
//!
//-----------------------------------------------------------------------------
STILSubWaveforms & STILSubWaveforms::operator=(const STILSubWaveforms & swfs)
{
  TRACEID("STILSubWaveforms::operator=",SEV_4);

  //! Copy the base class
  STILBlock::operator=(swfs);

  //! Copy members
  m_SWFList = swfs.m_SWFList;

  //! Update the Entity list pointers to the new link list nodes
  updateEntityList();

  return *this;
}

//-----------------------------------------------------------------------------
//!
//!\brief  Initialize this object
//!
//!\param
//!
//!\return  (void)
//!
//-----------------------------------------------------------------------------
void STILSubWaveforms::init(void)
{
  TRACEID("STILSubWaveforms::init",SEV_4);

  STILBlock::init(m_type); // Init base class

  m_SWFList.clear();

}

//-----------------------------------------------------------------------------
//!
//!\brief  Write this object to an output file
//!
//!\param   p_fout       FILE * of output file
//!
//!\return  (void)
//!
//-----------------------------------------------------------------------------
void STILSubWaveforms::write(FILE *p_fout) const
{
  TRACEID("STILSubWaveforms::write",SEV_4);

  STILSubWaveform  * p_swf;

  ConstIterator   entity_iter = constIterator();  // get an entity iterator for this block

  fprintf(p_fout,"   SubWaveforms {\n" );

  while (entity_iter.isValid()) {
    // To print the Duration block :
    if ((*entity_iter).isSimple()) { (*entity_iter).write(p_fout,3); }

    // To print a SubWaveform block :
    else {

      //! Determine the entity type and process accordingly
      switch ((*entity_iter).getType()) {
        case SubWaveform :
          p_swf = (STILSubWaveform *)(&(*entity_iter));
          p_swf->write(p_fout);
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type",(*entity_iter).getType()));
          break;
      } // end switch
    } // end else

    entity_iter++;   // iterate to next entry

  } // end while loop over all entities

  fprintf(p_fout,"   } // end SubWaveforms\n");

}

//-----------------------------------------------------------------------------
//!
//!\brief  add a subwaveform object to the list of subwaveforms
//!
//!\param  swf The waveform to add
//!
//!\return  (void)
//!
//-----------------------------------------------------------------------------
void STILSubWaveforms::addSubWaveform(const STILSubWaveform & swf)
{
  TRACEID("STILSubWaveforms::addSubWaveform",SEV_4);

  //! Add this signal into the signal list
  m_SWFList.push_back(swf);

  //! Add a pointer to this in the entity list
  addEntity(m_SWFList.back());
}

//-----------------------------------------------------------------------------
//!
//!\brief  Update the entity list when copying
//!
//!\param
//!
//!\return  (void)
//!
//-----------------------------------------------------------------------------
void STILSubWaveforms::updateEntityList()
{

  TRACEID("STILSubWaveforms::updateEntityList",SEV_4);

  list<STILEntity *>::iterator  e_begin(m_entityList.begin());
  list<STILEntity *>::iterator  e_end(m_entityList.end());

  list<STILSubWaveform>::iterator   swf_begin(m_SWFList.begin());
  list<STILSubWaveform>::iterator   swf_end(m_SWFList.end());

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
        case SubWaveform :
          //! Ensure we still have a valid block left
          if (swf_begin == swf_end) {
            MSG(SEV_T,("Internal error...too few SubWaveform blocks available."));
          }
          *e_begin = &(*swf_begin);    // Point to copied WaveformTable block
          swf_begin++;                 // Move to next WaveformTable block
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type",(**e_begin).getType()));
          break;

      } // end switch
    } // end if
    e_begin++;
  }

  //! Ensure there were not any extra blocks left over
  if (swf_begin != swf_end) {
    MSG(SEV_T,("Internal error...too many WaveformTable blocks available."));
  }

}
