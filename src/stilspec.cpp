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
#include "stilspec.h"    // STIL Spec Interface

#include "stilcomstr.h"
#include <list>

using std::list;


//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILSpec object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSpec::STILSpec() :
               STILBlock(Spec),
               m_category(),
               m_variable()
             {

  TRACEID("STILSpec::STILSpec",SEV_4);

} // end STILSpec::STILSpec


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILSpec object from another STILSpec
//!
//!\param   s  STILSpec object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSpec::STILSpec(const STILSpec & s) :
                                   STILBlock(s),
                                   m_category(s.m_category),
                                   m_variable(s.m_variable)
                               {

  TRACEID("STILSpec::STILSpec",SEV_4);


  list<STILEntity *>::iterator     el_begin(m_entityList.begin());
  list<STILEntity *>::iterator     el_end(m_entityList.end());

  //! loop through all entities
  while (el_begin != el_end) {
    //! if this entity is complex entry
    if ((*el_begin)->getType() > __COMPLEX__STIL__ENTITIES) {
      //! Determine the entity type and process accordingly
      switch ((**el_begin).getType()) {
        case Category       :
          *el_begin = &m_category;     // Point to copied category block
          break;
        case Variable       :
          *el_begin = &m_variable;     // Point to copied category block
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type",(**el_begin).getType()));
          break;

      } // end switch
    } // end if
    el_begin++;
  }


} // end STILSpec::STILSpec


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILSpec object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSpec::~STILSpec() {

  TRACEID("STILSpec::~STILSpec",SEV_4);

} // end STILSpec::~STILSpec


//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator.
//!
//!\param   s  Source object to assign this object from
//!
//!\return  (STILSpec &)
//!
//--------------------------------------------------------------------------
STILSpec &  STILSpec::operator=(const STILSpec & s) {

  TRACEID("STILSpec::operator=",SEV_4);

  //! Copy the base class
  STILBlock::operator=(s);

  //! Copy data members
  m_category       = s.m_category;
  m_variable       = s.m_variable;

  list<STILEntity *>::iterator     el_begin(m_entityList.begin());
  list<STILEntity *>::iterator     el_end(m_entityList.end());

  //! loop through all entities
  while (el_begin != el_end) {
    //! if this entity is complex entry
    if ((*el_begin)->getType() > __COMPLEX__STIL__ENTITIES) {
      //! Determine the entity type and process accordingly
      switch ((**el_begin).getType()) {
        case Category       :
          *el_begin = &m_category;     // Point to copied category block
          break;
        case Variable       :
          *el_begin = &m_variable;     // Point to copied variable block
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type",(**el_begin).getType()));
          break;

      } // end switch
    } // end if
    el_begin++;
  }

  return *this;

} // end STILSpec::operator=


//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILSpec object
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILSpec::init() {

  TRACEID("STILSpec::init()",SEV_4);

  // Init the base class
  STILBlock::init(m_type);

  m_category.init();
  m_variable.init();

} // end STILSpec::init


//--------------------------------------------------------------------------
//!
//!\brief   Write the STILSpec object to a FILE
//!
//!\param   pOutFile       FILE * of output file
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILSpec::write(FILE * pOutFile, LONG indentation) const {

  TRACEID("STILSpec::write()",SEV_4);

  //! Write "Spec" keyword
  // ***just added the getName() to output name- should be ok
  fprintf(pOutFile,"Spec %s{\n",STILEntity::getName().c_str() );

  // ***need to print out variables, too, and time expressions, etc
  // ***not sure if these will be stored in Category correctly- need to
  // ***check on after compile.

  //! Write out the Category block
  m_category.write(pOutFile, indentation+2);
  m_variable.write(pOutFile, indentation+2);

  //! Write closing brace for "Spec" block
  fprintf(pOutFile,"} // End Spec\n");

} // end STILSpec::write


//--------------------------------------------------------------------------
//!
//!\brief   Add a Category to this object
//!
//!\param   category_arg   The Category to add
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILSpec::addCategory(const STILCategory &category_arg) {

  TRACEID("STILSpec::addCategory()",SEV_4);

  MSG(SEV_E,("Must upgrade STILSpec::addCategory to handle more than 1 entry"));

  //! Copy the category object
  m_category = category_arg;

  //! Add this category to the entity list
  addEntity(m_category);

}

//--------------------------------------------------------------------------
//!
//!\brief   Add a Variable to this object
//!
//!\param   variable_arg  The Variable to add
//!
//!\return  (void)
//!
//------------------------------------------------------------------------
void STILSpec::addVariable(const STILVariable &variable_arg) {

  TRACEID("STILSpec::addVariable()",SEV_4);

  MSG(SEV_E,("Must upgrade STILSpec::addVariable to handle more than 1 entry"));

  //! Copy the variable object
  m_variable = variable_arg;

  //! Add this variable to the entity list
  addEntity(m_variable);

}

