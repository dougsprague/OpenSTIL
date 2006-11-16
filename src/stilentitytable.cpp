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
 *     Revision 1.1  2006/01/10 18:53:39  joel1234567
 *     Initial revision
 *
 *
 *****************************************************************************/


#include "stilcom.h"              // Common macros, typedefs
#include "stilcomstr.h"
#include "stilentitytable.h"  // STIL Entity Table Interface
#include "stilfactory.h"

using std::ostream;


//-------------------------------------------------------------------------
// Member functions for STILEntityTable class
//-------------------------------------------------------------------------

//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILEntityTable object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILEntityTable::STILEntityTable()
: m_symtbl(),
  m_orderedTbl(),
  m_tat(NO_ALLOC)
{

}

//--------------------------------------------------------------------------
//!
//!\brief   Construct a STILEntityTable object, initializing it with
//!              the necessary initial symbols
//!
//!\param   table_type Descriptor for the contents of the underlying table
//!
//!\return
//!
//--------------------------------------------------------------------------
STILEntityTable::STILEntityTable(STILEntityTableAllocType table_type)
:m_symtbl(),
 m_orderedTbl()
{
  init(table_type);
}


//--------------------------------------------------------------------------
//!
//!\brief   Copy constructor for a STILEntityTable object.
//!
//!\param   st   (const STILEntityTable&)
//!
//!\return
//!
//--------------------------------------------------------------------------
STILEntityTable::STILEntityTable(const STILEntityTable& st)
: m_tat (st.m_tat)
{

  TRACEID("STILEntityTable::copy ctor",SEV_4);

  operator=(st);

} // end STILEntityTable::STILEntityTable

//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILEntityTable object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILEntityTable::~STILEntityTable() {

  TRACEID("STILEntityTable::destructor",SEV_4);

  clearTable();

} // end STILEntityTable::~STILEntityTable

//--------------------------------------------------------------------------
//!
//!\brief   Reallocate a table's memory and clear it
//!
//!\param
//!
//!\return  (void)
//!
//!
//--------------------------------------------------------------------------
void STILEntityTable::clearTable() {

  TRACEID("STILEntityTable::clearTable",SEV_4);

  if (m_tat == ALLOC)  {
    STILEntityTable::Iterator sti;
    // Each i represents a pair-
    //  (*i).first is the  name (the key)
    //  (*i).second is the what the key references (in this case, the STILEntity)
    for (sti = m_symtbl.begin(); sti != m_symtbl.end(); sti++)  {
      delete (*sti).second;
    }
  }
  m_symtbl.clear();
  m_orderedTbl.clear();

} // end STILEntityTable::clearTable

//--------------------------------------------------------------------------
//!
//!\brief   Initializer for a STILEntityTable object.
//!
//!\param   table_type Can be one of the folowing:
//!                 ALLOC - this table will own the storage for the objects in
//!                         this table (will delete/new when needed)
//!                 NO_ALLOC - this table just points to entities whose storage
//!                          is owned elsewhere.
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILEntityTable::init(STILEntityTableAllocType table_type)  {

  TRACEID("STILEntityTable::init",SEV_4);

  //! Set the table_type
  m_tat = table_type;

  // Clear out any old entries in the symbol table
  clearTable();

} // end STILEntityTable::init

//--------------------------------------------------------------------------
//!
//!\brief   Equals operator for a STILEntityTable object.
//!
//!\param   st  STILEntityTable&
//!
//!\return  (STILEntityTable&) The new STILEntityTable reference
//!
//--------------------------------------------------------------------------
STILEntityTable &  STILEntityTable::operator=(const STILEntityTable &st)  {

  TRACEID("STILEntityTable::operator=",SEV_4);

  // Clear out any old entries in the symbol table
  clearTable();

  //! Copy the table type
  m_tat = st.m_tat;

  if (m_tat == STILEntityTable::NO_ALLOC) {
    m_symtbl = st.m_symtbl;
    m_orderedTbl = st.m_orderedTbl;
  }
  else {
    STILEntityTable::Iterator sti;
    //! For each of the SignalLists in the SymbolTable
    for (sti = st.m_symtbl.begin(); sti != st.m_symtbl.end(); sti++)  {
      addTableEntity(STILFactory::cloneEntity((*sti).second));
    }
  }

  return *this;

}

//--------------------------------------------------------------------------
//!
//!\brief   Add a new symbol entry to the table which maps to a STILEntity
//!
//!\param   sym_name  Symbol name to be added
//!\parm    p_val     Ptr to named STILEntity
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILEntityTable::addTableEntity(const STILEntity* pVal)
{
  TRACEID("STILEntityTable::addTableEntity",SEV_4);

  if (pVal->getName() == "") {
    MSG(SEV_E,("Internal error: Cannot add unnamed entity to entity table."));
  }

  //! See if the symbol is already on the table-
  else if (locateTableEntity(pVal->getName()))  {
    MSG(SEV_S,("Symbol %s is previously defined. Redefinition is ignored.",pVal->getName().c_str()));
  }
  else {
    if ((m_symtbl.size() + 1) >= m_symtbl.max_size())  {
      MSG(SEV_T,("Symbol Table Overflow!!."))
    }
    //! Add the new symbol
    m_symtbl[pVal->getName()] = pVal;
    m_orderedTbl.push_back(pVal);

  }

} // end STILEntityTable::addTableEntity

//--------------------------------------------------------------------------
//!
//!\brief   Locate an entity in the table
//!
//!\param   symbol_name Symbol name
//!
//!\return  (const Symbol *) Pointer to symbol entry found (NULL if not)
//!
//------------------------------------------------------------------------
const STILEntity* STILEntityTable::locateTableEntity(const sstring& symbol_name) const
{

  TRACEID("STILEntityTable::locateTableEntity",SEV_4);

  STILEntityTable::Iterator i;
  //! See if the key sym_name already exists.
  i = m_symtbl.find(symbol_name);
  //! If the key exists, return the reference
  if ( i != m_symtbl.end()) {
    return ((*i).second);
  }
  //! Otherwise return NULL
  else { return (NULL); }

} // end STILEntityTable::locateTableEntity

//--------------------------------------------------------------------------
//!
//!\brief   Index into the table
//!
//!\param   idx Table index
//!
//!\return  (const Symbol *) Pointer to symbol entry found (NULL if not)
//!
//------------------------------------------------------------------------
const STILEntity* STILEntityTable::operator[](const LONG& idx) const {

  TRACEID("STILEntityTable::operator[]",SEV_4);

  if (idx < m_symtbl.size()) { return m_orderedTbl[idx]; }
  else { return (NULL); }

} // end STILEntityTable::operator[]

