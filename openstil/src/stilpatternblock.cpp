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


#include "stilcom.h"               // Common macros, typedefs
#include "stilcomstr.h"

#include "stilpatternblock.h"  // STIL PatternBlock Interface

#include "stilvector.h"        // STIL Vector Interface
#include "stilloop.h"          // STIL Loop Block Interface
#include "stilshift.h"         // STIL Shift Block Interface
#include "stilcondition.h"     // STIL Condition Interface
#include "stilfixed.h"         // STIL Fixed Interface
#include "stilcall.h"          // STIL Call Interface
#include "stilmacro.h"         // STIL Macro Interface

#include <list>

using std::list;

//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILPatternBlock object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILPatternBlock::STILPatternBlock() :
               STILBlock(),
               m_vectorList(),
               m_conditionList(),
               m_fixedList(),
               m_callList(),
               m_macroList(),
               m_loopList(),
               m_shiftList(),
               m_hasShiftBlock(false)
             {

  TRACEID("STILPatternBlock::STILPatternBlock",SEV_4);

} // end STILPatternBlock::STILPatternBlock


//--------------------------------------------------------------------------
//!
//!\brief   Constructor from some given entity type
//!
//!\param   t STILType
//!
//!\return
//!
//--------------------------------------------------------------------------
STILPatternBlock::STILPatternBlock(Type t) :
                                   STILBlock(t),
                                   m_vectorList(),
                                   m_conditionList(),
                                   m_fixedList(),
                                   m_callList(),
                                   m_macroList(),
                                   m_loopList(),
                                   m_shiftList(),
                                   m_hasShiftBlock(false)
                                  {

  TRACEID("STILPatternBlock::STILPatternBlock(Type)",SEV_4);

} // end STILPatternBlock::STILPatternBlock


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILPatternBlock object from another STILPatternBlock
//!
//!\param   s STILPatternBlock object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILPatternBlock::STILPatternBlock(const STILPatternBlock & s) :
                                   STILBlock(s),
                                   m_vectorList(s.m_vectorList),
                                   m_conditionList(s.m_conditionList),
                                   m_fixedList(s.m_fixedList),
                                   m_callList(s.m_callList),
                                   m_macroList(s.m_macroList),
                                   m_loopList(s.m_loopList),
                                   m_shiftList(s.m_shiftList),
                                   m_hasShiftBlock(s.m_hasShiftBlock)
                                  {

  TRACEID("STILPatternBlock::STILPatternBlock",SEV_4);

  //! Update all complex entries in the entity list
  updateEntityList();

} // end STILPatternBlock::STILPatternBlock


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILPatternBlock object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILPatternBlock::~STILPatternBlock() {

  TRACEID("STILPatternBlock::~STILPatternBlock",SEV_4);

} // end STILPatternBlock::~STILPatternBlock


//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator.
//!
//!\param   s Source object to assign this object from
//!
//!\return  (STILPatternBlock &)
//!
//--------------------------------------------------------------------------
STILPatternBlock &  STILPatternBlock::operator=(const STILPatternBlock & s) {

  TRACEID("STILPatternBlock::operator=",SEV_4);

  //! Copy the base class
  STILBlock::operator=(s);

  //! Assign members
  m_vectorList         = s.m_vectorList;
  m_conditionList      = s.m_conditionList;
  m_fixedList          = s.m_fixedList;
  m_callList           = s.m_callList;
  m_macroList          = s.m_macroList;
  m_loopList           = s.m_loopList;
  m_shiftList          = s.m_shiftList;
  m_hasShiftBlock     = s.m_hasShiftBlock;

  //! Update all complex entries in the entity list
  updateEntityList();

  return *this;

} // end STILPatternBlock::operator=


//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILPatternBlock object
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILPatternBlock::init() {

  TRACEID("STILPatternBlock::init()",SEV_4);

  //! Init the base class
  STILBlock::init(m_type);

  //! Init the members
  m_vectorList.clear();
  m_conditionList.clear();
  m_fixedList.clear();
  m_callList.clear();
  m_macroList.clear();
  m_loopList.clear();
  m_shiftList.clear();
  m_hasShiftBlock = false;

} // end STILPatternBlock::init

//--------------------------------------------------------------------------
//!
//!\brief   Clear out any entities currently stored in this block
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILPatternBlock::clear() {

  TRACEID("STILPatternBlock::clear()",SEV_4);

  //! Init the base class and it's lists of entities
  STILBlock::clear();

  //! Clear the local lists
  m_vectorList.clear();
  m_conditionList.clear();
  m_fixedList.clear();
  m_callList.clear();
  m_macroList.clear();
  m_loopList.clear();
  m_shiftList.clear();
  m_hasShiftBlock = false;

} // end STILPatternBlock::clear

//--------------------------------------------------------------------------
//!
//!\brief   Write the STILPatternBlock object to a FILE
//!
//!\param   p_fout       FILE * of output file
//!\param   indentation  Current block indent in the output file
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILPatternBlock::write(FILE * p_fout, LONG indentation) const {

  TRACEID("STILPatternBlock::write()",SEV_4);

  static char         whitespace[] = "";
  sstring              btype("?????????");

  const STILVector    * p_vector;
  const STILCondition * p_condition;
  const STILFixed     * p_fixed;
  const STILCall      * p_call;
  const STILMacro     * p_macro;
  const STILLoop      * p_loop;
  const STILShift     * p_shift;

  ConstIterator      entity_iter;

  entity_iter = constIterator();  // get an entity iterator for this block

  //! Write opening block brace
  fprintf(p_fout," {\n");

  while (entity_iter.isValid()) {
    if ((*entity_iter).isSimple()) { (*entity_iter).write(p_fout,indentation); }
    else {
      //! Determine the entity type and process accordingly
      switch ((*entity_iter).getType()) {
        case Vector :
          p_vector = (STILVector *)(&(*entity_iter));
          p_vector->write(p_fout,indentation);
          break;
        case Condition :
          p_condition = (STILCondition *)(&(*entity_iter));
          p_condition->write(p_fout,indentation);
          break;
        case Fixed  :
          p_fixed = (STILFixed *)(&(*entity_iter));
          p_fixed->write(p_fout,indentation);
          break;
        case Call   :
          p_call = (STILCall *)(&(*entity_iter));
          p_call->write(p_fout,indentation);
          break;
        case Macro  :
          p_macro = (STILMacro *)(&(*entity_iter));
          p_macro->write(p_fout,indentation);
          break;
        case Loop :
          p_loop = (STILLoop *)(&(*entity_iter));
          p_loop->write(p_fout,indentation);
          break;
        case Shift :
          p_shift = (STILShift *)(&(*entity_iter));
          p_shift->write(p_fout,indentation);
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type",(*entity_iter).getType()));
          break;
      } // end switch
    } // end else

    entity_iter++;   // iterate to next entry

  } // end while loop over all entities

  //! Determint what block type to write in comment
  switch (getType()) {
    case Pattern   : btype = "Pattern"; break;
    case Loop      : btype = "Loop"; break;
    case Shift     : btype = "Shift"; break;
    case Procedure : btype = "Procedure"; break;
    case MacroDef  : btype = "MacroDef"; break;
  } // end switch

  //! Write the closing block brace and comment
  fprintf(p_fout,"%*s} // End %s %s\n",indentation-2,whitespace,
          btype.c_str(),m_name.c_str());

} // end STILPatternBlock::write

//--------------------------------------------------------------------------
//!
//!\brief   Update all complex entries in the entity list
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILPatternBlock::updateEntityList() {

  TRACEID("STILPatternBlock::updateEntityList",SEV_4);

  list<STILEntity *>::iterator      el_begin(m_entityList.begin());
  list<STILEntity *>::iterator      el_end  (m_entityList.end());

  list<STILVector>::iterator        v_begin(m_vectorList.begin());
  list<STILVector>::iterator        v_end  (m_vectorList.end());

  list<STILCondition>::iterator     c_begin(m_conditionList.begin());
  list<STILCondition>::iterator     c_end  (m_conditionList.end());

  list<STILFixed>::iterator         f_begin(m_fixedList.begin());
  list<STILFixed>::iterator         f_end  (m_fixedList.end());

  list<STILCall>::iterator          ca_begin(m_callList.begin());
  list<STILCall>::iterator          ca_end  (m_callList.end());

  list<STILMacro>::iterator         m_begin(m_macroList.begin());
  list<STILMacro>::iterator         m_end  (m_macroList.end());

  list<STILLoop*>::iterator         l_begin(m_loopList.begin());
  list<STILLoop*>::iterator         l_end  (m_loopList.end());

  list<STILShift*>::iterator        s_begin(m_shiftList.begin());
  list<STILShift*>::iterator        s_end  (m_shiftList.end());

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
        case Vector :
          //! Ensure we still have a valid vector block left
          if (v_begin == v_end) {
            MSG(SEV_T,("Internal error...too few Vector blocks available. %s",(**el_begin).getParseInfo().c_str()));
          }
          *el_begin = &(*v_begin);   // Point to copied vector block
          v_begin++;                 // Move to next vector block
          break;
        case Condition :
          //! Ensure we still have a valid condition block left
          if (c_begin == c_end) {
            MSG(SEV_T,("Internal error...too few Condition blocks available. %s",(**el_begin).getParseInfo().c_str()));
          }
          *el_begin = &(*c_begin);   // Point to copied condition block
          c_begin++;                 // Move to next condition block
          break;
        case Fixed :
          //! Ensure we still have a valid fixed block left
          if (f_begin == f_end) {
            MSG(SEV_T,("Internal error...too few Fixed blocks available. %s",(**el_begin).getParseInfo().c_str()));
          }
          *el_begin = &(*f_begin);   // Point to copied fixed block
          f_begin++;                 // Move to next fixed block
          break;
        case Call :
          //! Ensure we still have a valid call block left
          if (ca_begin == ca_end) {
            MSG(SEV_T,("Internal error...too few Call blocks available. %s",(**el_begin).getParseInfo().c_str()));
          }
          *el_begin = &(*ca_begin);  // Point to copied call block
          ca_begin++;                 // Move to next call block
          break;
        case Macro :
          //! Ensure we still have a valid vector block left
          if (m_begin == m_end) {
            MSG(SEV_T,("Internal error...too few Macro blocks available. %s",(**el_begin).getParseInfo().c_str()));
          }
          *el_begin = &(*m_begin);   // Point to copied macro block
          m_begin++;                 // Move to next macro block
          break;
        case Loop :
          // ! Ensure we still have a valid loop block left
          if (l_begin == l_end) {
            MSG(SEV_T,("Internal error...too few Loop blocks available. %s",(**el_begin).getParseInfo().c_str()));
          }
          *el_begin = *l_begin;      // Point to copied Loop ptr
          l_begin++;                 // Move to next Loop block
          break;
        case Shift :
          // ! Ensure we still have a valid shift block left
          if (s_begin == s_end) {
            MSG(SEV_T,("Internal error...too few Shift blocks available. %s",(**el_begin).getParseInfo().c_str()));
          }
          *el_begin = *s_begin;      // Point to copied Shift ptr
          s_begin++;                 // Move to next Shift block
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type. %s",
                    (**el_begin).getType(),
                    (**el_begin).getParseInfo().c_str()));
          break;

      } // end switch
    } // end if
    el_begin++;
  }

  //! Ensure there were not any extra blocks left over

  if (v_begin != v_end) {
    MSG(SEV_T,("Internal error...too many Vector blocks available."));
  }

  if (c_begin != c_end) {
    MSG(SEV_T,("Internal error...too many Condition blocks available."));
  }

  if (f_begin != f_end) {
    MSG(SEV_T,("Internal error...too many Fixed blocks available."));
  }

  if (ca_begin != ca_end) {
    MSG(SEV_T,("Internal error...too many Call blocks available."));
  }

  if (m_begin != m_end) {
    MSG(SEV_T,("Internal error...too many Macro blocks available."));
  }

  if (l_begin != l_end) {
    MSG(SEV_T,("Internal error...too many Loop blocks available."));
  }

  if (s_begin != s_end) {
    MSG(SEV_T,("Internal error...too many Shift blocks available."));
  }

} // end STILPatternBlock::updateEntityList

//--------------------------------------------------------------------------
//!
//!\brief   Add a new Vector to this pattern
//!
//!\param   v (const STILVector & v)
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILPatternBlock::addVector(const STILVector & v) {

  TRACEID("STILPatternBlock::addVector()",SEV_4);

  //! Add the STILVector object to the end of the vector list
  m_vectorList.push_back(v);

  //! Add a pointer to this new pattern object in the entity list
  addEntity(m_vectorList.back());

  //! If this vector uses scan data then increment pre or post shift scan count
//if (v.getHasPoundSign()) {
//  if (m_hasShiftBlock) { post_shift_scan_cnt++; }
//  else                 { pre_shift_scan_cnt++; }
//}
// commented out above code seeing that pre/post shift scan count needs to
// be calculated on a pin by pin basis.  This information will now be contained
// within the STILScanMatrix object in the evalengine.


  // MSG(SEV_I,("Vector Count: %d",m_vectorList.size()));

} // end STILPatternBlock::addVector

//--------------------------------------------------------------------------
//!
//!\brief   Add a new WaveformTable to this pattern
//!
//!\param     wtRef  Name reference to a waveformtable block
//!\param     label  WFT pattern label
//!\param     ln     Linenumber (optional)
//!\param     fn     Filename (optional)
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILPatternBlock::addWaveformTable(const sstring & wtRef,
                                         const sstring & label,
                                               LONG ln,
                                         const sstring & fn)  {

  TRACEID("STILPatternBlock::addWaveformTable()",SEV_4);

  addEntity(WaveformTableRef,"W",wtRef,label,ln,fn);

} // end STILPatternBlock::addWaveformTable

//--------------------------------------------------------------------------
//!
//!\brief   Add a new Condition to this pattern
//!
//!\param   c (const STILCondition &)
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILPatternBlock::addCondition(const STILCondition & c)  {

  TRACEID("STILPatternBlock::addCondition()",SEV_4);

  //! Add the STILCondition object to the end of the condition list
  m_conditionList.push_back(c);

  //! Add a pointer to this new pattern object in the entity list
  addEntity(m_conditionList.back());

} // end STILPatternBlock::addCondition

//--------------------------------------------------------------------------
//!
//!\brief   Add a new Fixed to this pattern
//!
//!\param    f (const STILFixed &)
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILPatternBlock::addFixed(const STILFixed & f)  {

  TRACEID("STILPatternBlock::addFixed()",SEV_4);

  //! Add the STILFixed object to the end of the fixed list
  m_fixedList.push_back(f);

  //! Add a pointer to this new pattern object in the entity list
  addEntity(m_fixedList.back());

} // end STILPatternBlock::addFixed

//--------------------------------------------------------------------------
//!
//!\brief   Add a new Call to this pattern block
//!
//!\param   c (const STILCall & c)
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILPatternBlock::addCall(const STILCall & c)  {

  TRACEID("STILPatternBlock::addCall()",SEV_4);

  //! Add the STILCall object to the end of the call list
  m_callList.push_back(c);

  //! Add a pointer to this new pattern object in the entity list
  addEntity(m_callList.back());

} // end STILPatternBlock::addCall

//--------------------------------------------------------------------------
//!
//!\brief   Add a new Macro to this pattern
//!
//!\param   m (const STILMacro &)
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILPatternBlock::addMacro(const STILMacro & m)  {

  TRACEID("STILPatternBlock::addMacro()",SEV_4);

  //! Add the STILMacro object to the end of the macro list
  m_macroList.push_back(m);

  //! Add a pointer to this new pattern object in the entity list
  addEntity(m_macroList.back());

} // end STILPatternBlock::addMacro

//--------------------------------------------------------------------------
//!
//!\brief   Add a new Loop to this pattern
//!
//!\param   l (const STILLoop &)
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILPatternBlock::addLoop(const STILLoop & l)  {

  TRACEID("STILPatternBlock::addLoop()",SEV_4);

  // Allocate new loop block and copy original
  STILLoop* p_l = new STILLoop(l);

  //! Add the STILLoop object to the end of the loop list
  m_loopList.push_back(p_l);

  //! Add a pointer to this new pattern object in the entity list
  addEntity( *(m_loopList.back()) );

} // end STILPatternBlock::addLoop

//--------------------------------------------------------------------------
// **UNDOCUMENTED
//\brief   Add a new MatchLoop to this pattern
//
//\param     1. (const STILMatchLoop & ml)
//
//\return  (void)
//
//--------------------------------------------------------------------------
//void  STILPatternBlock::addMatchLoop(const STILMatchLoop ml)  {

//  TRACEID("STILPatternBlock::addMatchLoop()",SEV_4);



//} // end STILPatternBlock::addMatchLoop

//--------------------------------------------------------------------------
//!
//!\brief   Add a new Goto to this pattern
//!
//!\param    goto_label (const sstring & goto_label)
//!\param    label      (const sstring & label)
//!\param    ln         (LONG ln = 0)
//!\param    fn         (const sstring & fn = "")
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILPatternBlock::addGoto(const sstring & goto_label,
                                const sstring & label,
                                LONG ln,
                                const sstring & fn)
                                {

  TRACEID("STILPatternBlock::addGoto()",SEV_4);

  addEntity(Goto,"Goto",goto_label,label,ln,fn);
} // end STILPatternBlock::addGoto

//--------------------------------------------------------------------------
//!
//!\brief   Add a new "X" (diagnostic Xref statement) to this pattern
//!
//!\param   x_label   (const sstring & x_label)
//!\param   label     (const sstring & label)
//!\param   ln        (LONG ln = 0)
//!\param   fn        (const sstring & fn = "")
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILPatternBlock::addX(const sstring & x_label,
                                const sstring & label,
                                LONG ln,
                                const sstring & fn)
                                {

  TRACEID("STILPatternBlock::addX()",SEV_4);

  addEntity(X,"X",x_label,label,ln,fn);
} // end STILPatternBlock::addGoto

//--------------------------------------------------------------------------
//!
//!\brief   Add a new BreakPoint to this pattern
//!
//!\param   bp   (const sstring & bp)
//!\param   ln   (LONG ln = 0)
//!\param   fn   (const sstring & fn = "")
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILPatternBlock::addBreakPoint(const sstring & bp,
                                            LONG ln,
                                      const sstring & fn)  {

  TRACEID("STILPatternBlock::addBreakPoint()",SEV_4);

  addEntity(BreakPoint,"BreakPoint","",m_label,ln,fn);
} // end STILPatternBlock::addBreakPoint

//--------------------------------------------------------------------------
//!
//!\brief   Add a new IddqTestPoint to this pattern
//!
//!\param   label (const sstring & label)
//!\param   ln    (LONG ln = 0)
//!\param   fn    (const sstring & fn = "")
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILPatternBlock::addIddqTestPoint(const sstring & label,
                                               LONG ln,
                                         const sstring & fn)  {

  TRACEID("STILPatternBlock::addIddqTestPoint()",SEV_4);

  addEntity(IddqTestPoint,"IddqTestPoint","",label,ln,fn);
} // end STILPatternBlock::addIddqTestPoint

//--------------------------------------------------------------------------
//!
//!\brief   Add a new Stop to this pattern
//!
//!\param   label (const sstring & label)
//!\param   ln    (LONG ln = 0)
//!\param   fn    (const sstring & fn = "")
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILPatternBlock::addStop(const sstring & label,
                                      LONG ln,
                                const sstring & fn)  {

  TRACEID("STILPatternBlock::addStop()",SEV_4);

  addEntity(Stop,"Stop","",label,ln,fn);

} // end STILPatternBlock::addStop

//--------------------------------------------------------------------------
//!
//!\brief   Add a new ScanChain reference to this pattern
//!
//!\param   sc_name (const sstring & sc_name)
//!\param     : 2. (const sstring & label)
//!\param     : 3. (LONG ln = 0)
//!\param     : 4. (const sstring & fn="")
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILPatternBlock::addScanChain(const sstring & sc_name,
                                     const sstring & label,
                                           LONG ln,
                                     const sstring & fn)  {

  TRACEID("STILPatternBlock::addScanChain()",SEV_4);

  addEntity(ScanChainRef,"ScanChain",sc_name,label,ln,fn);

} // end STILPatternBlock::addScanChain

//--------------------------------------------------------------------------
//!
//!\brief   Add a new Shift to this pattern
//!
//!\param   s (const STILShift & s)
//!
//!\return  (void)
//!
//----------------------------------------------------------------------
void  STILPatternBlock::addShift(const STILShift & s)  {

  TRACEID("STILPatternBlock::addShift()",SEV_4);

  //! Ensure that we do not already have a Shift block stored
  if (m_hasShiftBlock) {
    MSG(SEV_T,("Multiple Shift blocks not allowed. %s",s.getParseInfo().c_str()));
  }

  // Allocate new shift block and copy original
  STILShift* p_s = new STILShift(s);

  //! Add the STILShift object to the end of the shift list
  m_shiftList.push_back(p_s);

  //! Add a pointer to this new pattern object in the entity list
  addEntity( *(m_shiftList.back()) );

  //! Indicate that this pattern block has a shift block within it.
  m_hasShiftBlock = true;

} // end STILPatternBlock::addShift

