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
#include "stilsubwaveform.h"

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
STILSubWaveform::STILSubWaveform()
:          STILBlock(SubWaveform),
           m_duration(),
           m_WEList()
{
  TRACEID("STILSubWaveform::STILSubWaveform(default)",SEV_4);
}

//-----------------------------------------------------------------------------
//!
//!\brief  Construct a STILSubWaveform object from another SubWaveform obj
//!
//!\param  swf
//!
//!\return
//!
//-----------------------------------------------------------------------------
STILSubWaveform::STILSubWaveform(const STILSubWaveform & swf)
:          STILBlock(swf),
           m_duration(swf.m_duration),
           m_WEList(swf.m_WEList)
{
  TRACEID("STILSubWaveform::STILSubWaveform(copy ctor)",SEV_4);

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
STILSubWaveform::~STILSubWaveform()
{
  TRACEID("STILSubWaveform::~STILSubWaveform",SEV_4);
}

//-----------------------------------------------------------------------------
//!
//!\brief  Equals operator
//!
//!\param  arg (STILSubWaveform &)
//!
//!\return  (STILSubWaveform &)
//!
//-----------------------------------------------------------------------------
STILSubWaveform & STILSubWaveform::operator=(const STILSubWaveform & arg)
{
  TRACEID("STILSubWaveform::operator=",SEV_4);

  //! Copy the base class
  STILBlock::operator=(arg);

  //! Copy members
  m_duration = arg.m_duration;
  m_WEList = arg.m_WEList;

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
void  STILSubWaveform::init()
{
  TRACEID("STILSubWaveform::init",SEV_4);

  STILBlock::init(m_type); // Init base class

  //! Clear the label
  setLabel("");

  //! Reset the members
  m_duration.init();
  m_WEList.clear();
}

//-----------------------------------------------------------------------------
//!
//!\brief  Initialize this object
//!
//!\param  te
//!
//!\return  (void)
//!
//-----------------------------------------------------------------------------
void STILSubWaveform::setDuration(const STILTimeExpr & te)
{
  TRACEID("STILSubWaveform::setDuration",SEV_4);

  m_duration = te;

  addEntity(TimeUnit,"Duration",m_duration.getText() );

}

//-----------------------------------------------------------------------------
//!
//!\brief  Write out this file
//!
//!\param   p_fout       FILE * of output file
//!
//!\return  (void)
//!
//-----------------------------------------------------------------------------
void STILSubWaveform::write(FILE *p_fout) const
{
  TRACEID("STILSubWaveform::write",SEV_4);

  STILWaveformEvent  * p_we;

  ConstIterator   entity_iter = constIterator();  // get an entity iterator for this block

  //! NOTE: Can't print Duration as a SIMPLE type because it is output with a
  //!  semicolon and it needs a { after it, so this case it taken care of
  //!  here.
  if (getLabel().size())
    fprintf(p_fout,"    %s:Duration %s {\n" , getLabel().c_str(), m_duration.getText().c_str() );
  else
    fprintf(p_fout,"    Duration %s {\n" , m_duration.getText().c_str() );

  while (entity_iter.isValid()) {
    //! To print a simple block :
    if ( (*entity_iter).isSimple() ) {
      if ( (*entity_iter).getType() != TimeUnit) {
        (*entity_iter).write(p_fout,3);
      }
    }

    //! To print a WaveformEvent or TimeUnit block :
    else {

      //! Determine the entity type and process accordingly
      switch ((*entity_iter).getType()) {
        case WaveformEvent :
          p_we = (STILWaveformEvent *)(&(*entity_iter));
          p_we->write(p_fout);
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type",(*entity_iter).getType()));
          break;
      } // end switch
    } // end else

    entity_iter++;   // iterate to next entry
  } // end while loop over all entities

  fprintf(p_fout,"    }\n" );

}

//-----------------------------------------------------------------------------
//!
//!\brief  Update the entity list when a copy is done
//!
//!\param
//!
//!\return  (void)
//!
//-----------------------------------------------------------------------------
void STILSubWaveform::updateEntityList()
{
  TRACEID("STILSubWaveform::updateEntityList",SEV_4);

  list<STILEntity *>::iterator  e_beg(m_entityList.begin());
  list<STILEntity *>::iterator  fat_lady_sings(m_entityList.end());

  list<STILWaveformEvent>::iterator   we_begin(m_WEList.begin());
  list<STILWaveformEvent>::iterator   we_end(m_WEList.end());

  //! Base class (STILBlock) has taken care of copying all simple entries
  //! in the entity list.  Now this class must take care of updating all
  //! non-simple entry pointers

  //! loop through all entities
  // its not over till the fat lady sings...
  while (e_beg != fat_lady_sings) {
    //! if this entity is complex entry allocate then adjust it's pointer
    //! to point to the correct copy of the entity.
    if ((*e_beg)->getType() > __COMPLEX__STIL__ENTITIES) {
      //! Determine the entity type and process accordingly
      switch ((**e_beg).getType()) {
        case WaveformEvent :
          //! Ensure we still have a valid block left
          if (we_begin == we_end) {
            MSG(SEV_T,("Internal error...too few WaveformEvent blocks available."));
          }
          *e_beg = &(*we_begin);    // Point to copied WaveformTable block
          we_begin++;                 // Move to next WaveformTable block
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type",(**e_beg).getType()));
          break;

      } // end switch
    } // end if
    e_beg++;
  }

  //! Ensure there were not any extra blocks left over
  if (we_begin != we_end) {
    MSG(SEV_T,("Internal error...too many WaveformTable blocks available."));
  }

}

//-----------------------------------------------------------------------------
//!
//!\brief  Add a WaveformEvent to this SubWaveform object
//!
//!\param  we  The WE one to add
//!
//!\return  (void)
//!
//-----------------------------------------------------------------------------
void STILSubWaveform::addWaveformEvent(const STILWaveformEvent & we)
{
  TRACEID("STILSubWaveform::addWaveformEvent",SEV_4);

  if ( (we.getSubWaveformLabel().size() > 0)  ||
       (we.getSubWaveformNum()    != UNDEFD_VAL) ||
       (we.getSubWaveformRepeat() != UNDEFD_VAL) )
  {
    MSG(SEV_E,("WaveformEvent %s:%s is not an acceptable WaveformEvent for a\n"
               "    SubWaveform block- it contains either a SubWaveform label, num, or repeat\n"
               "    which are only allowed in a Waveform block- 'add' ignored."
               ,we.getLabel().c_str(), (we.getTimeExpr()->getText()).c_str() ));
  }
  else {
    m_WEList.push_back(we);

    addEntity(m_WEList.back());
  }
}
