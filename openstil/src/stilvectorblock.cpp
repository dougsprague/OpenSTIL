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


#include "stilcom.h"           // Common macros, typedefs
#include "stilvectorblock.h"    // STIL VectorBlock Interface

#include "stilcomstr.h"
#include <list>

using std::list;


//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILVectorBlock object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILVectorBlock::STILVectorBlock() :
               STILBlock(),
               m_vectorItemList(),
               m_hasPoundSign(false),
               m_hasPercentSign(false)
             {

  TRACEID("STILVectorBlock::STILVectorBlock",SEV_4);

} // end STILVectorBlock::STILVectorBlock


//--------------------------------------------------------------------------
//!
//!\brief   Constructor from some given entity type
//!
//!\param   t STILType
//!
//!\return
//!
//--------------------------------------------------------------------------
STILVectorBlock::STILVectorBlock(Type t) :
               STILBlock(t),
               m_vectorItemList(),
               m_hasPoundSign(false),
               m_hasPercentSign(false)

             {

  TRACEID("STILVectorBlock::STILVectorBlock(Type)",SEV_4);

} // end STILVectorBlock::STILVectorBlock


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILVectorBlock object from another STILVectorBlock
//!
//!\param   s  STILVectorBlock object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILVectorBlock::STILVectorBlock(const STILVectorBlock & s) :
                            STILBlock(s),
                            m_vectorItemList(s.m_vectorItemList),
                            m_hasPoundSign(s.m_hasPoundSign),
                            m_hasPercentSign(s.m_hasPercentSign)
                        {

  TRACEID("STILVectorBlock::STILVectorBlock",SEV_4);

  //! Update all complex entries in the entity list
  m_updateEntityList();

} // end STILVectorBlock::STILVectorBlock


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILVectorBlock object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILVectorBlock::~STILVectorBlock() {

  TRACEID("STILVectorBlock::~STILVectorBlock",SEV_4);

} // end STILVectorBlock::~STILVectorBlock


//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator.
//!
//!\param   s  Source object to assign this object from
//!
//!\return  (STILVectorBlock &)
//!
//--------------------------------------------------------------------------
STILVectorBlock &  STILVectorBlock::operator=(const STILVectorBlock & s) {

  TRACEID("STILVectorBlock::operator=",SEV_4);

  //! Copy the base class
  STILBlock::operator=(s);

  m_vectorItemList = s.m_vectorItemList;
  m_hasPoundSign   = s.m_hasPoundSign;
  m_hasPercentSign = s.m_hasPercentSign;

  //! Update all complex entries in the entity list
  m_updateEntityList();

  return *this;

} // end STILVectorBlock::operator=


//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILVectorBlock object
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILVectorBlock::init() {

  TRACEID("STILVectorBlock::init()",SEV_4);

  //! Init the base class
  STILBlock::init(m_type);

  //! Clear out the vector item list
  m_vectorItemList.clear();

  //! Init #/% flags to false
  m_hasPoundSign   = false;
  m_hasPercentSign = false;

} // end STILVectorBlock::init

//--------------------------------------------------------------------------
//!
//!\brief   Write the STILVectorBlock object to a FILE
//!
//!\param   p_fout       FILE * of output file
//!\param   indentation  Current block indent in the output file
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILVectorBlock::write(FILE * p_fout, LONG indentation) const {

  TRACEID("STILVectorBlock::write()",SEV_4);

  STILVectorItem  * p_vectoritem;

  ConstIterator  entity_iter;

  entity_iter = constIterator();  // get an entity iterator for this block

  //! Write common "VectorBlock" contents
  fprintf(p_fout," { ");

  //! While vector items exist
  while (entity_iter.isValid()) {
    if ((*entity_iter).isSimple()) { (*entity_iter).write(p_fout,2); }
    else {

      //! Determine the entity type and process accordingly
      switch ((*entity_iter).getType()) {
        case VectorItem :
          p_vectoritem = (STILVectorItem *)(&(*entity_iter));
          p_vectoritem->write(p_fout, indentation+2);
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type",(*entity_iter).getType()));
          break;

      } // end switch

    } // end else

    entity_iter++;   // iterate to next entry

  } // end while loop over all entities

  fprintf(p_fout,"%*s}\n", indentation, " ");

} // end STILVectorBlock::write


//--------------------------------------------------------------------------
//!
//!\brief   Update all complex entries in the entity list
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILVectorBlock::m_updateEntityList() {

  TRACEID("STILVectorBlock::m_updateEntityList",SEV_4);

  list<STILEntity *>::iterator     el_begin(m_entityList.begin());
  list<STILEntity *>::iterator     el_end  (m_entityList.end());

  list<STILVectorItem>::iterator       vi_begin(m_vectorItemList.begin());
  list<STILVectorItem>::iterator       vi_end  (m_vectorItemList.end());

  //! Base class (STILBlock) has taken care of copying all simple entries
  //! in the entity list.  Now this class must take care of updating all
  //! non-simple entry pointers

  //! loop through all entities
  while (el_begin != el_end) {
    //! if this entity is complex entry allocate then adjust it's pointer
    //! to point to the correct copy of the entity.
    if ((*el_begin)->getType() > __COMPLEX__STIL__ENTITIES) {
      //! Determine the entity type and process accordingly
      switch ((**el_begin).getType()) {
        case VectorItem :
          //! Ensure we still have a valid vectoritem block left
          if (vi_begin == vi_end) {
            MSG(SEV_T,("Internal error...too few VectorItem block available."));
          }
          *el_begin = &(*vi_begin);   // Point to copied vectoritem block
          vi_begin++;                 // Move to next vectoritem block
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type",(**el_begin).getType()));
          break;

      } // end switch
    } // end if
    el_begin++;
  }

  //! Ensure there were not any extra vector blocks left over
  if (vi_begin != vi_end) {
    MSG(SEV_T,("Internal error...too many VectorBlock blocks available."));
  }

} // end STILVectorBlock::m_updateEntityList

//--------------------------------------------------------------------------
//!
//!\brief   Add a STILVectorItem to this object
//!
//!\param   ve  VectorItem to add
//!
//!\return  void
//!
//------------------------------------------------------------------------
void STILVectorBlock::addVectorItem(const STILVectorItem & vi) {

  TRACEID("STILVectorBlock::addVectorItem",SEV_4);

  //! Add the new STILVectorItem object to the end of the list
  m_vectorItemList.push_back(vi);

  //! Add a pointer to this new STILVectorItem object to the entity list
  addEntity(m_vectorItemList.back());

  //! If this vector item being added has a "#" then set flag indicating so
  if (vi.getWFCS()->getValue().find("#") != -1) { m_hasPoundSign = true; }

  //! If this vector item being added has a "%" then set flag indicating so
  if (vi.getWFCS()->getValue().find("%") != -1) { m_hasPercentSign = true; }


} // end STILVectorBlock::addVectorItem


