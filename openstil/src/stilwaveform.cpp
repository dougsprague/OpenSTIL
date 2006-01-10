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


#include "stilwaveformitem.h"
#include "stilwaveform.h"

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
STILWaveform::STILWaveform()
:           STILBlock(Waveform),
            m_sigRefExpr(),
            m_WIList(),
            m_inhWFTList()
{
  TRACEID("STILWaveform::STILWaveform(default)",SEV_4);
}

//-----------------------------------------------------------------------------
//!
//!\brief  Construct a STILWaveform object from another Waveform obj
//!
//!\param  wf Source waveform to construct from
//!
//!\return
//!
//-----------------------------------------------------------------------------
STILWaveform::STILWaveform(const STILWaveform & wf)
:           STILBlock(wf),
            m_sigRefExpr(wf.m_sigRefExpr),
            m_WIList(wf.m_WIList),
            m_inhWFTList(wf.m_inhWFTList)
{
  TRACEID("STILWaveform::STILWaveform(copy ctor)",SEV_4);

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
STILWaveform::~STILWaveform()
{
  TRACEID("STILWaveform::~STILWaveform",SEV_4);
}

//-----------------------------------------------------------------------------
//!
//!\brief  Equals operator
//!
//!\param  arg  The object to copy
//!
//!\return  (STILWaveform&)
//!
//-----------------------------------------------------------------------------
STILWaveform & STILWaveform::operator=(const STILWaveform & arg)
{
  TRACEID("STILWaveform::operator=",SEV_4);

  //! Copy the base class
  STILBlock::operator=(arg);

  //! Copy the members
  m_inhWFTList = arg.m_inhWFTList;
  m_WIList      = arg.m_WIList;
  m_sigRefExpr          = arg.m_sigRefExpr;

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
//!\return (void)
//!
//-----------------------------------------------------------------------------
void STILWaveform::init(void)
{
  TRACEID("STILWaveform::void",SEV_4);

  STILBlock::init(m_type); // Init base class

  //! Init the members
  m_inhWFTList.clear();
  m_WIList.clear();
  m_sigRefExpr.init();

}

//--------------------------------------------------------------------------
//!
//!\brief   Add an InheritWaveform attribute for this block
//!
//!\param   wft WFT ref to add to the Inherited WaveformTable
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILWaveform::addInheritWaveform(const STILTimingWaveformRef & wft)
{
  TRACEID("STILWaveform::addInheritWaveform",SEV_4);

  //! Add this into the list
  m_inhWFTList.push_back(wft);

  //! Add a pointer to this in the entity list
  addEntity(m_inhWFTList.back());
}

//--------------------------------------------------------------------------
//!
//!\brief   Add a WaveformItem to this block
//!
//!\param   wi  The WaveformItem to add
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILWaveform::addWaveformItem(const STILWaveformItem & wi)
{
  TRACEID("STILWaveform::addWaveformItem",SEV_4);

  //! Add this into the list
  m_WIList.push_back(wi);

  //! Add a pointer to this in the entity list
  addEntity(m_WIList.back());
}

//--------------------------------------------------------------------------
//!
//!\brief   To write this object out to a file
//!
//!\param   p_fout       FILE * of output file
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILWaveform::write(FILE * p_fout) {

  TRACEID("STILWaveform::write",SEV_4);

  STILTimingWaveformRef * p_twfr;
  STILWaveformItem  * p_wi;

  ConstIterator   entity_iter = constIterator();  // get an entity iterator for this block

  //! If this is an empty block, don't write it
  if (!m_sigRefExpr.getText().size())  return;

  fprintf(p_fout,"    %s %s {\n",m_sigRefExpr.getText().c_str(), getLabel().c_str() );

  while (entity_iter.isValid()) {
    // To print the Period, etc blocks :
    if ((*entity_iter).isSimple()) { (*entity_iter).write(p_fout,3); }

    // To print the WaveformItem, and InheritWaveform blocks :
    else {

      //! Determine the entity type and process accordingly
      switch ((*entity_iter).getType()) {
        case TimingWaveformRef :
          p_twfr = (STILTimingWaveformRef *)(&(*entity_iter));
          fprintf(p_fout, "      InheritWaveform %s;\n",p_twfr->getText().c_str() );
          break;
        case WaveformItem :
          p_wi = (STILWaveformItem *)(&(*entity_iter));
          p_wi->write(p_fout);
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type",(*entity_iter).getType()));
          break;
      } // end switch
    } // end else
    entity_iter++;   // iterate to next entry

  } // end while loop over all entities

  fprintf(p_fout,"    } // end Waveform\n");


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
void STILWaveform::updateEntityList(void) {

  TRACEID("STILWaveform::updateEntityList(private)",SEV_4);

  list<STILEntity *>::iterator                e_begin(m_entityList.begin());
  list<STILEntity *>::iterator                e_end(m_entityList.end());

  list<STILTimingWaveformRef>::iterator       t_begin(m_inhWFTList.begin());
  list<STILTimingWaveformRef>::iterator       t_end  (m_inhWFTList.end());

  list<STILWaveformItem>::iterator            w_begin(m_WIList.begin());
  list<STILWaveformItem>::iterator            w_end  (m_WIList.end());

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
//        case SigRefExpr :
//          *e_begin = &(m_sigRefExpr);    // Point to SigRefExpr block
//          break;
         case TimingWaveformRef :
          //! Ensure we still have a valid block left
          if (t_begin == t_end) {
            MSG(SEV_T,("Internal error...too few InheritWaveform blocks available."));
          }
          *e_begin = &(*t_begin);   // Point to copied InhWFT block
          t_begin++;                 // Move to next InhWFT block
          break;
         case WaveformItem :
          //! Ensure we still have a valid block left
          if (w_begin == w_end) {
            MSG(SEV_T,("Internal error...too few WaveformItem blocks available."));
          }
          *e_begin = &(*w_begin);   // Point to copied WaveformItem block
          w_begin++;                 // Move to next WaveformItem block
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
//!\brief   Set the sigrefexpr for this block
//!
//!\param   s  The sigref to set
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILWaveform::setSigRefExpr(const STILSigRefExpr& s) {

  TRACEID("STILWaveform::updateEntityList(private)",SEV_4);

  if (m_sigRefExpr.getText().size() == 0) m_sigRefExpr = s;
  else MSG(SEV_E,("The SigRefExpr for the Waveform block has already been set. New declaration is ignored."));

}
