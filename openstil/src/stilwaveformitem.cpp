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
#include "stilwaveformitem.h"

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
STILWaveformItem::STILWaveformItem()
:                  STILBlock(WaveformItem),
                   m_inhWFTList(),
                   m_WEList(),
                   m_resourceTag()
{
  TRACEID("STILWaveformItem::STILWaveformItem(default)",SEV_4);

  m_WFCS.setValue("");
}

//-----------------------------------------------------------------------------
//!
//!\brief  Construct a STILWaveformItem object from another WaveformItem
//!
//!\param  wfi The source object to construct from
//!
//!\return
//!
//-----------------------------------------------------------------------------
STILWaveformItem::STILWaveformItem(const STILWaveformItem & wfi)
:                  STILBlock(wfi),
                   m_WFCS(wfi.m_WFCS),
                   m_inhWFTList(wfi.m_inhWFTList),
                   m_WEList(wfi.m_WEList),
                   m_resourceTag(wfi.m_resourceTag)
{
  TRACEID("STILWaveformItem::STILWaveformItem(copy ctor)",SEV_4);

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
STILWaveformItem::~STILWaveformItem()
{
  TRACEID("STILWaveformItem::~STILWaveformItem",SEV_4);
}

//--------------------------------------------------------------------------
//!
//!\brief   Equals operator
//!
//!\param   wi  (STILWaveformItem&)
//!
//!\return  (STILWaveformItem&)
//!
//--------------------------------------------------------------------------
STILWaveformItem& STILWaveformItem::operator=(const STILWaveformItem & wi)
{
  TRACEID("STILWaveformItem::operator=",SEV_4);

  //! Copy the base class
  STILBlock::operator=(wi);

  //! Copy the members
  m_inhWFTList = wi.m_inhWFTList;
  m_WFCS         = wi.m_WFCS;
  m_WEList      = wi.m_WEList;
  m_resourceTag  = wi.m_resourceTag;

  //! Update the Entity list pointers to the new link list nodes
  updateEntityList();

  return *this;

}

//--------------------------------------------------------------------------
//!
//!\brief   Initialize this object
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILWaveformItem::init()
{
  TRACEID("STILWaveformItem::init",SEV_4);

  STILBlock::init(m_type); // Init base class

  //! Init the members
  m_inhWFTList.clear();
  m_WEList.clear();
  m_WFCS.setValue("");
  m_resourceTag = "";
}

//--------------------------------------------------------------------------
//!
//!\brief   Update the linked list of entity ptrs after copy
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILWaveformItem::updateEntityList()
{
  TRACEID("STILWaveformItem::updateEntityList",SEV_4);

  list<STILEntity *>::iterator                e_begin(m_entityList.begin());
  list<STILEntity *>::iterator                e_end(m_entityList.end());

  list<STILTimingWaveformRef>::iterator       t_begin(m_inhWFTList.begin());
  list<STILTimingWaveformRef>::iterator       t_end  (m_inhWFTList.end());

  list<STILWaveformEvent>::iterator            w_begin(m_WEList.begin());
  list<STILWaveformEvent>::iterator            w_end  (m_WEList.end());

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
         case TimingWaveformRef :
          //! Ensure we still have a valid block left
          if (t_begin == t_end) {
            MSG(SEV_T,("Internal error...too few InheritWaveform blocks available."));
          }
          *e_begin = &(*t_begin);   // Point to copied block
          t_begin++;                 // Move to next block
          break;
         case WaveformEvent :
          //! Ensure we still have a valid block left
          if (w_begin == w_end) {
            MSG(SEV_T,("Internal error...too few WaveformEvent blocks available."));
          }
          *e_begin = &(*w_begin);   // Point to copied WaveformEvent block
          w_begin++;                 // Move to next WaveformEvent block
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type",(**e_begin).getType()));
          break;
      } // end switch
    } // end if
    e_begin++;
  }
}

//--------------------------------------------------------------------------
//!
//!\brief   Set the InheritWaveform attribute for this block
//!
//!\param   we  The sstring reference to the Inherited Waveform
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILWaveformItem::addWaveformEvent(const STILWaveformEvent & we)
{
  TRACEID("STILWaveformItem::addInheritWaveform",SEV_4);

  BOOLEAN err = FALSE;

  //! If any InheritWaveforms exist, then a WaveformEvent with a
  //! subwaveformlabel, number or repeat count cannot be added
  if ( (m_inhWFTList.size()) &&
       ( (we.getSubWaveformNum() != UNDEFD_VAL) ||
         (we.getSubWaveformLabel().size()) ||
         (we.getSubWaveformRepeat() != UNDEFD_VAL) ) )
  {
    MSG(SEV_E,("Cannot add WaveformEvent %s to WaveformItem %s - \n"
               "    One or more InheritWaveform blocks already exists and the WaveformEvent to be added contains \n"
               "    a SubWaveform label, num, or repeat count - 'add' ignored",
               we.getLabel().c_str(), m_WFCS.getValue().c_str() ));
    err = TRUE;
  }


  if (!err) {
    //! Add this into the list
    m_WEList.push_back(we);

    //! Add a pointer to this in the entity list
    addEntity(m_WEList.back());
  }
}




//--------------------------------------------------------------------------
//!
//!\brief   Set the InheritWaveform attribute for this block
//!
//!\param   twfr   The sstring reference to the Inherited Waveform
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILWaveformItem::addInheritWaveform(const STILTimingWaveformRef & twfr)
{
  TRACEID("STILWaveformItem::addInheritWaveform",SEV_4);

  BOOLEAN err = FALSE;
  list<STILWaveformEvent>::iterator  we_iter(m_WEList.begin());

  //! If any WaveformEvents exist, then an InheritWaveformTable cannot be
  //! added to the WaveformItem if any of the WaveformEvents have a
  //! SubWaveform Label, num, or repeat count
  if (m_WEList.size())  {
    //! Check all of the WaveformEvents
    while ( !err && (we_iter != m_WEList.end()) )  {
      //! If any waveform event contains a Subwaveform num, label or repeat
      //! then the inherit waveform cannot be added
      if ( ((*we_iter).getSubWaveformNum() != UNDEFD_VAL) ||
         ((*we_iter).getSubWaveformLabel().size()) ||
         ((*we_iter).getSubWaveformRepeat() != UNDEFD_VAL) )  {
        MSG(SEV_E,("Cannot add InheritWaveform %s to WaveformItem %s - \n"
                 "    A WaveformEvent with a SubWaveform label, num, or repeat count \n"
                 "    already exists - 'add' ignored.",
                 twfr.getText().c_str(), m_WFCS.getValue().c_str() ));
        err = TRUE;
      }
      ++we_iter;
    }
  }

  if (!err)  {
    //! Add this into the list
    m_inhWFTList.push_back(twfr);

    //! Add a pointer to this in the entity list
    addEntity(m_inhWFTList.back());
  }
}

//--------------------------------------------------------------------------
//!
//!\brief   Qrite out this object to output file
//!
//!\param   p_fout       FILE * of output file
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILWaveformItem::write(FILE* p_fout)
{
  TRACEID("STILWaveformItem::write",SEV_4);

  STILWaveformEvent  * p_we;
  STILTimingWaveformRef * p_twfr;

  ConstIterator   entity_iter = constIterator();  // get an entity iterator for this block

  if (m_resourceTag != "") {
    fprintf(p_fout,"      %s %s { " , m_resourceTag.c_str(), m_WFCS.getValue().c_str() );    // <WFC | WFC_LIST>
  }
  else {
    fprintf(p_fout,"      %s { " , m_WFCS.getValue().c_str() );    // <WFC | WFC_LIST>
  }

  while (entity_iter.isValid()) {
    if ((*entity_iter).isSimple()) {
      // already printed resource tag, above
      if ((*entity_iter).getType() != ResourceTag) {
        (*entity_iter).write(p_fout,3);
      }
    }
    else {
      //! Determine the entity type and process accordingly
      switch ((*entity_iter).getType()) {
        case WaveformEvent :
          p_we = (STILWaveformEvent *)(&(*entity_iter));
          fprintf(p_fout," ");
          p_we->write(p_fout);
          break;
        case TimingWaveformRef :
          p_twfr = (STILTimingWaveformRef *)(&(*entity_iter));
          fprintf(p_fout, "       InheritWaveform %s;\n",p_twfr->getText().c_str() );
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type",(*entity_iter).getType()));
          break;
      } // end switch
    } // end else

    entity_iter++;   // iterate to next entry
  } // end while loop over all entities

  fprintf(p_fout,"      } // end WaveformItem\n" );

}

//--------------------------------------------------------------------------
//!
//!\brief   Set the resource tag for this Waveform item
//!
//!\param    tag  The 1450.3 resource tag
//!
//!\return  (void)
//!
//------------------------------------------------------------------------
void  STILWaveformItem::setResourceTag(const sstring& tag) {

  TRACEID("STILWaveformItem::setResourceTag",SEV_4);

  // ! If undefined, set the resource tag
  if (m_resourceTag != "") {
    MSG(SEV_E,("The ResourceTag for WaveformItem has previously been set as %s,\n"
               "     New declaration of %s ignored.",
               m_resourceTag.c_str(),
               tag.c_str() ));
  }
  else {
    m_resourceTag = tag;
    addEntity(ResourceTag,"", tag);
  }

}
