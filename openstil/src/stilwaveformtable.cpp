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
#include "stilwaveformtable.h"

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
STILWaveformTable::STILWaveformTable() :
    STILBlock(WaveformTable),
    m_period(),
    m_inhWFTList(),
    m_swfs(),
    m_wfs(),
    m_periodResourceTag()
{
  TRACEID("STILWaveformTable::STILWaveformTable(default)",SEV_4);
}

//-----------------------------------------------------------------------------
//!
//!\brief  Construct a STILWaveformTable object from another WaveformTable
//!
//!\param  wft The source object to construct from
//!
//!\return
//!
//-----------------------------------------------------------------------------
STILWaveformTable::STILWaveformTable(const STILWaveformTable & wft) :
  STILBlock(wft),
  m_period(wft.m_period),
  m_inhWFTList(wft.m_inhWFTList),
  m_swfs(wft.m_swfs),
  m_wfs(wft.m_wfs),
  m_periodResourceTag(wft.m_periodResourceTag)
{
  TRACEID("STILWaveformTable::STILWaveformTable(copy ctor)",SEV_4);

  //! Update the Entity list pointers to the new link list nodes
  updateEntityList(); //when theres something to update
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
STILWaveformTable::~STILWaveformTable()
{
  TRACEID("STILWaveformTable::~STILWaveformTable",SEV_4);
}

//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator for a STILWaveformTable object.
//!
//!\param   arg Source object to assign into this target object
//!
//!\return  (STILWaveformTable &)
//!
//--------------------------------------------------------------------------
STILWaveformTable &  STILWaveformTable::operator=(const STILWaveformTable & arg) {

  TRACEID("STILWaveformTable::operator=",SEV_4);

  //! Copy the base class
  STILBlock::operator=(arg);

  //! Copy members
  m_period = arg.m_period;
  m_inhWFTList = arg.m_inhWFTList;
  m_swfs = arg.m_swfs;
  m_wfs = arg.m_wfs;
  m_periodResourceTag = arg.m_periodResourceTag;

  //! Update the Entity list pointers to the new link list nodes
  updateEntityList(); //when theres something to update

  return *this;

} // end STILWaveformTable::operator=


//--------------------------------------------------------------------------
//!
//!\brief   Update the list of ptrs after a copy
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILWaveformTable::updateEntityList(void)  {

  TRACEID("STILWaveformTable::updateEntityList()",SEV_4);

  list<STILEntity *>::iterator  e_begin(m_entityList.begin());
  list<STILEntity *>::iterator  e_end(m_entityList.end());

  list<STILTimingWaveformRef>::iterator       t_begin(m_inhWFTList.begin());
  list<STILTimingWaveformRef>::iterator       t_end  (m_inhWFTList.end());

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
        case SubWaveforms :
          *e_begin = &(m_swfs);    // Point to SubWaveforms block
          break;
        case Waveforms :
          *e_begin = &(m_wfs);    // Point to Waveforms block
          break;
         case TimingWaveformRef :
          //! Ensure we still have a valid block left
          if (t_begin == t_end) {
            MSG(SEV_T,("Internal error...too few InheritWaveformTable blocks available."));
          }
          *e_begin = &(*t_begin);   // Point to copied InhWFT block
          t_begin++;                 // Move to next InhWFT block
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
//!\brief   Write the STILWaveformTable object to a FILE
//!
//!\param   p_fout       FILE * of output file
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILWaveformTable::write(FILE * p_fout) const {

  TRACEID("STILWaveformTable::write()",SEV_4);

  STILWaveforms     * p_wfs;
  STILTimingWaveformRef * p_twfr;
  STILSubWaveforms  * p_swfs;

  ConstIterator   entity_iter = constIterator();  // get an entity iterator for this block

  fprintf(p_fout,"  WaveformTable %s {\n",getName().c_str() );

  while (entity_iter.isValid()) {

    // To print the ResourceTag, Period, and InheritWaveformTable blocks :
    if ((*entity_iter).isSimple()) { (*entity_iter).write(p_fout,3); }

    // To print the SubWaveforms, and Waveforms blocks :
    else {

      //! Determine the entity type and process accordingly
      switch ((*entity_iter).getType()) {
        case TimingWaveformRef :
          p_twfr = (STILTimingWaveformRef *)(&(*entity_iter));
          fprintf(p_fout, "    InheritWaveformTable %s;\n",p_twfr->getText().c_str() );
          break;
        case Waveforms :
          p_wfs = (STILWaveforms *)(&(*entity_iter));
          p_wfs->write(p_fout);
          break;
        case SubWaveforms :
          p_swfs = (STILSubWaveforms *)(&(*entity_iter));
          p_swfs->write(p_fout);
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type",(*entity_iter).getType()));
          break;
      } // end switch
    } // end else
    entity_iter++;   // iterate to next entry

  } // end while loop over all entities

  fprintf(p_fout,"  } // end WaveformTable\n");
}

//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILWaveformTable object
//!
//!\param   name  The name of the table
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILWaveformTable::init(const sstring& name) {

  TRACEID("STILWaveformTable::init",SEV_4);

  STILBlock::init(m_type); // Init base class

  // Store the Timing domain name in this entity block
  STILEntity::setName(name);

  m_period.init();
  m_inhWFTList.clear();
  m_periodResourceTag = "";

} // end STILWaveformTable::init

//--------------------------------------------------------------------------
//!
//!\brief   Set the period for this WaveformTable
//!
//!\param   per  The expression for the period
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILWaveformTable::setPeriod(const STILTimeExpr& per) {

  TRACEID("STILWaveformTable::setPeriod",SEV_4);

  // ! If undefined, set the period
    // This is 2 because getText returns '<text>' - 1 for each ' char
  if (m_period.getText().size() == 2) {
    m_period = per;

    addEntity(TimeUnit,"Period",m_period.getText() );

  } //! Otherwise ignore and issue an error
  else {
    MSG(SEV_E,("The period for WaveformTable has previously been set as %s,\n"
               "     New declaration of %s ignored.",
               m_period.getText().c_str(),
               per.getText().c_str() ));
  }
}

//--------------------------------------------------------------------------
//!
//!\brief   Set the period's resource tag for this WaveformTable
//!
//!\param   tag  The 1450.3 resource tag
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILWaveformTable::setPeriodResourceTag(const sstring& tag) {

  TRACEID("STILWaveformTable::setPeriodResourceTag",SEV_4);

  // ! If undefined, set the period's resource tag
  if (m_periodResourceTag != "") {
    MSG(SEV_E,("The Period ResourceTag for WaveformTable has previously been set as %s,\n"
               "     New declaration of %s ignored.",
               m_periodResourceTag.c_str(),
               tag.c_str() ));
  }
  else {
    m_periodResourceTag = tag;
    addEntity(ResourceTag,"", tag);
  }

}

//--------------------------------------------------------------------------
//!
//!\brief   Set the InheritWaveformTable attribute for this block
//!
//!\param   str  The sstring reference to the Inherited WaveformTable
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILWaveformTable::addInheritWaveformTable(const sstring str)
{
  TRACEID("STILWaveformTable::addInheritWaveformTable(string)",SEV_4);

  STILTimingWaveformRef inh_wft;

  // Check for only one '.'
  if (str.find(".") == str.rfind(".") )  {
    //No '.'
    if (str.find(".") == -1) {
      if (str.size()) inh_wft.setWFT(str);
      else  MSG(SEV_T,("Emtpy sstring specified for init"));
    }

    // If a '.', then break up
    else {
      SHORT dot = str.find(".");
      sstring tim = str.substr(0, dot);
      sstring wft = str.substr(dot+1);
      inh_wft.setTIM(tim);
      inh_wft.setWFT(wft);
    }
  }
  else MSG(SEV_T,("Invalid sstring expression %s for addInheritWaveformTable (too many .'s)",str.c_str() ));

  //! Add this into the list
  m_inhWFTList.push_back(inh_wft);

  //! Add a pointer to this in the entity list
  addEntity(m_inhWFTList.back());
}

//--------------------------------------------------------------------------
//!
//!\brief   Set the InheritWaveformTable attribute for this block
//!
//!\param   inh_wft  The sstring reference to the Inherited WaveformTable
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILWaveformTable::addInheritWaveformTable(const STILTimingWaveformRef & inh_wft)
{
  TRACEID("STILWaveformTable::addInheritWaveformTable(STILTimingWaveformRef)",SEV_4);

  //! Add this into the list
  m_inhWFTList.push_back(inh_wft);

  //! Add a pointer to this in the entity list
  addEntity(m_inhWFTList.back());
}

//--------------------------------------------------------------------------
//!
//!\brief   Set the SubWaveforms attribute for this block
//!
//!\param   swfs_arg  The sub waveforms block to add
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILWaveformTable::setSubWaveforms(const STILSubWaveforms & swfs_arg)
{
  TRACEID("STILWaveformTable::setSubWaveforms",SEV_4);

  m_swfs = swfs_arg;

  addEntity(m_swfs);
}

//--------------------------------------------------------------------------
//!
//!\brief   Set the Waveforms attribute for this block
//!
//!\param   wfs_arg  The waveforms block to add
//!
//!\return  (void)
//!
//------------------------------------------------------------------------
void STILWaveformTable::setWaveforms(const STILWaveforms & wfs_arg)
{
  TRACEID("STILWaveformTable::setWaveforms",SEV_4);

  m_wfs = wfs_arg;

  addEntity(m_wfs);
}
