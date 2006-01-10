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
#include "stilheader.h"    // STIL Header Interface

#include "stilcomstr.h"
#include <list>

using std::list;


//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILHeader object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILHeader::STILHeader() :
               STILBlock(Header),
               m_title(""),
               m_date(""),
               m_source(""),
               m_history()
             {

  TRACEID("STILHeader::STILHeader",SEV_4);

} // end STILHeader::STILHeader


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILHeader object from another STILHeader
//!
//!\param   h  STILHeader object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILHeader::STILHeader(const STILHeader & h) :
                                   STILBlock(h),
                                   m_title(h.m_title),
                                   m_date(h.m_date),
                                   m_source(h.m_source),
                                   m_history(h.m_history)
                               {

  TRACEID("STILHeader::STILHeader",SEV_4);


  list<STILEntity *>::iterator     el_begin(m_entityList.begin());
  list<STILEntity *>::iterator     el_end(m_entityList.end());

  //! loop through all entities
  while (el_begin != el_end) {
    //! if this entity is complex entry
    if ((*el_begin)->getType() > __COMPLEX__STIL__ENTITIES) {
      //! Determine the entity type and process accordingly
      switch ((**el_begin).getType()) {
        case History       :
          *el_begin = &m_history;     // Point to copied history block
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type",(**el_begin).getType()));
          break;

      } // end switch
    } // end if
    el_begin++;
  }


} // end STILHeader::STILHeader


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILHeader object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILHeader::~STILHeader() {

  TRACEID("STILHeader::~STILHeader",SEV_4);

} // end STILHeader::~STILHeader


//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator.
//!
//!\param   h Source object to assign this object from
//!
//!\return  (STILHeader &)
//!
//--------------------------------------------------------------------------
STILHeader &  STILHeader::operator=(const STILHeader & h) {

  TRACEID("STILHeader::operator=",SEV_4);

  //! Copy the base class
  STILBlock::operator=(h);

  //! Copy data members
  m_title         = h.m_title;
  m_date          = h.m_date;
  m_source        = h.m_source;
  m_history       = h.m_history;

  list<STILEntity *>::iterator     el_begin(m_entityList.begin());
  list<STILEntity *>::iterator     el_end(m_entityList.end());

  //! loop through all entities
  while (el_begin != el_end) {
    //! if this entity is complex entry
    if ((*el_begin)->getType() > __COMPLEX__STIL__ENTITIES) {
      //! Determine the entity type and process accordingly
      switch ((**el_begin).getType()) {
        case History       :
          *el_begin = &m_history;     // Point to copied history block
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type",(**el_begin).getType()));
          break;

      } // end switch
    } // end if
    el_begin++;
  }

  return *this;

} // end STILHeader::operator=


//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILHeader object
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILHeader::init() {

  TRACEID("STILHeader::init()",SEV_4);

  // Init the base class
  STILBlock::init(m_type);

  m_title ="";
  m_date  ="";
  m_source="";
  m_history.init();

} // end STILHeader::init


//--------------------------------------------------------------------------
//!
//!\brief   Write the STILHeader object to a FILE
//!
//!\param   p_fout FILE * to write output
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILHeader::write(FILE * p_fout) const {

  TRACEID("STILHeader::write()",SEV_4);

  //! Write "Header" keyword and then Title, Date, & Source attributes
  fprintf(p_fout,"Header {\n");
  if (m_title.size() > 0) {
    fprintf(p_fout,"  Title  %s;\n",m_title.c_str());
  }
  if (m_date.size() > 0) {
    fprintf(p_fout,"  Date   %s;\n",m_date.c_str());
  }
  if (m_source.size() > 0) {
    fprintf(p_fout,"  Source %s;\n",m_source.c_str());
  }

  //! Write out the History block
  m_history.write(p_fout);

  //! Write closing brace for "Header" block
  fprintf(p_fout,"} // End Header\n");

} // end STILHeader::write


//--------------------------------------------------------------------------
//!
//!\brief   Set the History block for this object
//!
//!\param  history_arg The History block to use
//!
//!\return  (void)
//!
//------------------------------------------------------------------------
void STILHeader::setHistory(const STILHistory &history_arg) {

  TRACEID("STILHeader::setHistory()",SEV_4);

  //! Copy the history object
  m_history = history_arg;

  //! Add this History to the entity list
  addEntity(m_history);

}

